%{
#include <stdio.h>
#include <string.h>
#include "main.tab.h"
%}

/* Optiunea yylineno spune Flex sa numere automat liniile */
%option noyywrap
%option yylineno

%%

[ \t]                   ; /* Ignoram spatii si tab-uri, dar NU newline (il lasam pt yylineno) */
[\n]                    ; /* Flex incrementeaza yylineno automat aici */

"int"                   { return TOK_INT; }
"cin"                   { return TOK_CIN; }
"cout"                  { return TOK_COUT; }
"endl"                  { return TOK_ENDL; }

"+"                     { return TOK_PLUS; }
"-"                     { return TOK_MINUS; }
"*"                     { return TOK_MUL; }
"="                     { return TOK_ASSIGN; }
";"                     { return TOK_SEMI; }
"("                     { return TOK_LPAREN; }
")"                     { return TOK_RPAREN; }
"<<"                    { return TOK_LSHIFT; }
">>"                    { return TOK_RSHIFT; }

[a-zA-Z_][a-zA-Z0-9_]* {
                            yylval.str = strdup(yytext);
                            return TOK_ID;
                        }

[0-9]+                  {
                            yylval.num = atoi(yytext);
                            return TOK_NUMBER;
                        }

.                       {
                            /* Raportam eroare lexicala cu numarul liniei */
                            printf("Eroare lexicala la linia %d: caracter necunoscut %s\n", yylineno, yytext);
                            exit(1);
                        }

%%