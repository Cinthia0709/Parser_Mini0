#include <iostream>
#include "tokens.h"
#include "parser.h"

using namespace std;

int lookahead;

extern int yylex();
extern int yylineno;
extern char* yytext;

void match(int expected);
void errorSintactico(const char* esperado);

void parseStmt();
void parseExpr();
void parseTerm();
void parseFactor();
void parseRelational();   // <--- nuevo para operadores relacionales

// ------------------------------------------------------------
// Manejo de errores
// ------------------------------------------------------------
void errorSintactico(const char* esperado) {
    cerr << "Error sintáctico: se esperaba " << esperado
         << " en la línea " << yylineno << endl;
    exit(1);
}

void match(int expected) {
    if (lookahead == expected) {
        lookahead = yylex();
    } else {
        errorSintactico(yytext);
    }
}

// ------------------------------------------------------------
//  PROGRAM ::= { STMT }
// ------------------------------------------------------------
int program() {
    while (lookahead != 0 && lookahead != '}') {
        parseStmt();
    }
    return 1;
}

// ------------------------------------------------------------
//  STMT
// ------------------------------------------------------------
void parseStmt() {

    // DECLARACIÓN: int x = ... ;
    if (lookahead == T_INT || lookahead == T_FLOAT || lookahead == T_STRING) {

        match(lookahead);  // tipo
        match(T_ID);
        match('=');
        parseExpr();
        match(';');
    }

    // IF ... ELSE ...
    else if (lookahead == T_IF) {
        match(T_IF);
        match('(');
        parseExpr();
        match(')');
        match('{');
        program();
        match('}');

        if (lookahead == T_ELSE) {
            match(T_ELSE);
            match('{');
            program();
            match('}');
        }
    }

    // PRINT(expr);
    else if (lookahead == T_PRINT) {
        match(T_PRINT);
        match('(');
        parseExpr();
        match(')');
        match(';');
    }

    else {
        errorSintactico("instrucción válida");
    }
}

// ------------------------------------------------------------
//  EXPR ::= REL { ( + | - | && | || ) REL }
// ------------------------------------------------------------
void parseExpr() {
    parseRelational();
    while (lookahead == '+' || lookahead == '-' ||
           lookahead == T_AND || lookahead == T_OR) {
        match(lookahead);
        parseRelational();
    }
}

// ------------------------------------------------------------
// REL ::= TERM { ( == != < <= > >= ) TERM }
// ------------------------------------------------------------
void parseRelational() {
    parseTerm();
    while (lookahead == T_EQ || lookahead == T_NE ||
           lookahead == '<' || lookahead == T_LE ||
           lookahead == '>' || lookahead == T_GE) {
        match(lookahead);
        parseTerm();
    }
}

// ------------------------------------------------------------
// TERM ::= FACTOR { ( * | / ) FACTOR }
// ------------------------------------------------------------
void parseTerm() {
    parseFactor();
    while (lookahead == '*' || lookahead == '/') {
        match(lookahead);
        parseFactor();
    }
}

// ------------------------------------------------------------
// FACTOR ::= NUMBER | STRING | ID | ( EXPR )
// ------------------------------------------------------------
void parseFactor() {

    if (lookahead == T_NUMBER || lookahead == T_STRLIT || lookahead == T_ID) {
        match(lookahead);
    }

    else if (lookahead == '(') {
        match('(');
        parseExpr();
        match(')');
    }

    else {
        errorSintactico("expresión");
    }
}

