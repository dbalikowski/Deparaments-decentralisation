// Definicje zbiorów
range Depts = 1..5; // A, B, C, D, E
range Cities = 1..3; // Bristol, Brighton, London

// Parametry wejściowe
float Benefit[Cities][Depts] = ...;
float CommQty[Depts][Depts] = ...;
float CommCost[Cities][Cities] = ...;

// Zmienna decyzyjna: x[i][j] = 1 jeśli departament i jest w mieście j
dvar boolean x[Depts][Cities];

// Funkcja Celu: Minimalizacja (Koszty Komunikacji - Korzyści z Relokacji)
minimize 
    (sum(i, k in Depts : i < k) 
        sum(j, l in Cities) 
            CommQty[i][k] * CommCost[j][l] * x[i][j] * x[k][l])
    - 
    (sum(i in Depts, j in Cities) 
        Benefit[j][i] * x[i][j]);

subject to {
    // 1. Każdy departament musi być w dokładnie jednym mieście
    forall(i in Depts)
        sum(j in Cities) x[i][j] == 1;
        
    // 2. Limit departamentów na miasto (maksymalnie 3)
    forall(j in Cities)
        sum(i in Depts) x[i][j] <= 3;
}

// Wyświetlenie wyników
execute {
    for(var i in Depts) {
        for(var j in Cities) {
            if(x[i][j] == 1) {
                writeln("Departament ", i, " zostal przypisany do miasta ", j);
            }
        }
    }
}