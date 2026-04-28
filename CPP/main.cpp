#include <ilcplex/ilocplex.h>

ILOSTLBEGIN

int main() {
    IloEnv env;
    try {
        IloModel model(env);

        // --- DANE ---
        const int nDepts = 5;  // A, B, C, D, E
        const int nCities = 3; // 0: Bristol, 1: Brighton, 2: London

        // Korzyści z relokacji (Benefits) - wiersze: miasta, kolumny: departamenty
        // Dla Londynu (indeks 2) korzyści wynoszą 0
        double benefits[3][5] = {
            {10, 15, 10, 20, 5},  // Bristol
            {10, 20, 15, 15, 15}, // Brighton
            {0,  0,  0,  0,  0}   // London
        };

        // Ilość komunikacji C_ik (tysiące jednostek)
        double commQty[5][5] = {
            {0.0, 0.0, 1.0, 1.5, 0.0},
            {0.0, 0.0, 1.4, 1.2, 0.0},
            {0.0, 0.0, 0.0, 0.0, 2.0},
            {0.0, 0.0, 0.0, 0.0, 0.7},
            {0.0, 0.0, 0.0, 0.0, 0.0}
        };

        // Koszt jednostkowy komunikacji D_jl (funty)
        double commCost[3][3] = {
            {5, 14, 13}, // Bristol
            {14, 5, 9},  // Brighton
            {13, 9, 10}  // London
        };

        // --- ZMIENNE DECYZYJNE ---
        // x[i][j] = 1 jeśli departament i jest w mieście j
        typedef IloArray<IloBoolVarArray> BoolVar2D;
        BoolVar2D x(env, nDepts);
        for (int i = 0; i < nDepts; i++) {
            x[i] = IloBoolVarArray(env, nCities);
        }

        // --- FUNKCJA CELU ---
        IloExpr objExpr(env);

        // 1. Koszty komunikacji (część kwadratowa)
        for (int i = 0; i < nDepts; i++) {
            for (int k = 0; k < nDepts; k++) {
                if (commQty[i][k] > 0) {
                    for (int j = 0; j < nCities; j++) {
                        for (int l = 0; l < nCities; l++) {
                            // Koszt = C_ik * D_jl * x[i][j] * x[k][l]
                            objExpr += commQty[i][k] * commCost[j][l] * x[i][j] * x[k][l];
                        }
                    }
                }
            }
        }

        // 2. Korzyści (odejmujemy od kosztów, bo minimalizujemy)
        for (int i = 0; i < nDepts; i++) {
            for (int j = 0; j < nCities; j++) {
                objExpr -= benefits[j][i] * x[i][j];
            }
        }

        model.add(IloMinimize(env, objExpr));

        // --- OGRANICZENIA ---

        // 1. Każdy departament musi być w dokładnie jednym mieście
        for (int i = 0; i < nDepts; i++) {
            model.add(IloSum(x[i]) == 1);
        }

        // 2. Limit departamentów na miasto (maksymalnie 3)
        for (int j = 0; j < nCities; j++) {
            IloExpr cityCount(env);
            for (int i = 0; i < nDepts; i++) {
                cityCount += x[i][j];
            }
            model.add(cityCount <= 3);
            cityCount.end();
        }

        // --- ROZWIĄZANIE ---
        IloCplex cplex(model);
        if (cplex.solve()) {
            env.out() << "Status: " << cplex.getStatus() << endl;
            env.out() << "Minimalny koszt netto: " << cplex.getObjValue() << " tys. funtow" << endl;

            string cityNames[] = {"Bristol", "Brighton", "London"};
            string deptNames[] = {"A", "B", "C", "D", "E"};

            for (int i = 0; i < nDepts; i++) {
                for (int j = 0; j < nCities; j++) {
                    if (cplex.getValue(x[i][j]) > 0.5) {
                        env.out() << "Departament " << deptNames[i]
                                  << " -> Miasto: " << cityNames[j] << endl;
                    }
                }
            }
        } else {
            env.out() << "Nie znaleziono rozwiazania." << endl;
        }

        objExpr.end();
    } catch (IloException& e) {
        cerr << "Blad CPLEX: " << e << endl;
    } catch (...) {
        cerr << "Nieznany blad" << endl;
    }

    env.end();
    return 0;
}