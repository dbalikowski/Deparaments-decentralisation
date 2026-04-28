cmake_minimum_required(VERSION 3.10)
project(CplexExample)

set(CMAKE_CXX_STANDARD 17)

# --- ŚCIEŻKI Z DRZEWA KATALOGÓW ---
set(CPLEX_STUDIO_DIR "C:/Program Files/IBM/ILOG/CPLEX_Studio_Community2212")
set(CPLEX_ARCH "x64_windows_msvc14")
set(CPLEX_VERSION "2212")

# Ścieżki do bibliotek .lib
set(CPLEX_LIB_DIR "${CPLEX_STUDIO_DIR}/cplex/lib/${CPLEX_ARCH}/stat_mda")
set(CONCERT_LIB_DIR "${CPLEX_STUDIO_DIR}/concert/lib/${CPLEX_ARCH}/stat_mda")

# --- NAGŁÓWKI (Include) ---
include_directories(
        "${CPLEX_STUDIO_DIR}/cplex/include"
        "${CPLEX_STUDIO_DIR}/concert/include"
)

# --- BIBLIOTEKI ---
# Szukamy konkretnych nazw plików, które są w Twoim drzewie
find_library(CPLEX_LIB NAMES cplex${CPLEX_VERSION} PATHS ${CPLEX_LIB_DIR})
find_library(ILO_LIB NAMES ilocplex PATHS ${CPLEX_LIB_DIR})
find_library(CONCERT_LIB NAMES concert PATHS ${CONCERT_LIB_DIR})

add_executable(CplexExample main.cpp)

# --- FLAGI KOMPILACJI ---
# CPLEX wymaga definicji IL_STD dla C++
target_compile_definitions(CplexExample PUBLIC IL_STD)

# --- LINKOWANIE ---
target_link_libraries(CplexExample
        ${ILO_LIB}
        ${CPLEX_LIB}
        ${CONCERT_LIB}
)

# Kopiowanie DLL do folderu z plikiem .exe 
add_custom_command(TARGET CplexExample POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        "${CPLEX_STUDIO_DIR}/cplex/bin/x64_win64/cplex${CPLEX_VERSION}.dll"
        $<TARGET_FILE_DIR:CplexExample>
)