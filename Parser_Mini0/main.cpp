#include <iostream>
#include <cstdio>
#include "parser.h"

extern int lookahead;
extern FILE* yyin;  // Para leer archivo
int yylex();        // Scanner

int main(int argc, char* argv[]) {

    if (argc < 2) {
        std::cerr << "Uso: ./parser <archivo.m0>" << std::endl;
        return 1;
    }

    yyin = fopen(argv[1], "r");
    if (!yyin) {
        std::cerr << "No se pudo abrir el archivo" << std::endl;
        return 1;
    }

    lookahead = yylex();   // Primer token

    if (program()) {
        std::cout << "Análisis sintáctico exitoso" << std::endl;
        return 0;
    } else {
        std::cerr << "Error sintáctico" << std::endl;
        return 1;
    }
}
