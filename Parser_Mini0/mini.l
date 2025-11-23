%{
#include <cstdio>
#include <cstring>
#include "tokens.h"

// yylval ya está declarado en tokens.h
%}

%%

[0-9]+ {
        // El parser espera T_NUMBER
        yylval.str = strdup(yytext);
        return T_NUMBER;
}

[a-zA-Z_][a-zA-Z0-9_]* {
        // Palabras reservadas
        if (strcmp(yytext, "if") == 0) return T_IF;
        if (strcmp(yytext, "else") == 0) return T_ELSE;
        if (strcmp(yytext, "print") == 0) return T_PRINT;
        if (strcmp(yytext, "int") == 0) return T_INT;
        if (strcmp(yytext, "float") == 0) return T_FLOAT;
        if (strcmp(yytext, "string") == 0) return T_STRING;

        // Si no es reservada → identificador
        yylval.str = strdup(yytext);
        return T_ID;
}

\"[^\"]*\" {
        // String literal
        yylval.str = strdup(yytext);
        return T_STRLIT;
}

"=="    { return T_EQ; }
"!="    { return T_NE; }
"<="    { return T_LE; }
">="    { return T_GE; }
"&&"    { return T_AND; }
"\|\|"  { return T_OR; }

[ \t\r\n]+   ;   // ignorar espacios

.      { return yytext[0]; }

%%

int yywrap() {
    return 1;
}

