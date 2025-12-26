
%{
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

extern int yylex();
extern FILE *yyin;
int yyerror(const char *s);

int total_words = 0;
int ceremonie_count = 0;
%}

%union {
    char *str;
}

%token <str> WORD

%%
input:| input WORD {
        total_words++;
        if (strncmp($2, "ceremon", 7) == 0) ceremonie_count++;
        free($2);
    }
    ;
%%

int main(int argc, char **argv) {
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            perror("Nu pot deschide fisierul");
            return 1;
        }
    }
    yyparse();
    printf("Total cuvinte: %d\n", total_words);
    printf("Cuvinte derivate din 'ceremonie': %d\n", ceremonie_count);
    return 0;
}

int yyerror(const char *s) {
    fprintf(stderr, "Eroare: %s\n", s);
    return 0;
}
