%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int yylineno;
void yyerror(const char *s);
int yylex();


void asm_header();
void asm_declare_var(char* name);
void asm_assign_var(char* name);
void asm_read_int(char* name);
void asm_print_int();
void asm_print_newline();
%}

%union {
    int num;
    char *str;
}

%token TOK_INT TOK_CIN TOK_COUT TOK_ENDL
%token TOK_PLUS TOK_MINUS TOK_MUL TOK_ASSIGN TOK_SEMI
%token TOK_LPAREN TOK_RPAREN TOK_LSHIFT TOK_RSHIFT
%token <str> TOK_ID
%token <num> TOK_NUMBER


%%

program:
    { asm_header(); }
    stmt_list
    {
        printf("\n\t; Program valid sintactic.\n");
        printf("\tpush 0\n");
        printf("\tcall _exit\n");
    }
    ;

stmt_list:
    stmt_list stmt
    | /* empty */
    ;

stmt:
    TOK_INT TOK_ID TOK_SEMI {
        asm_declare_var($2);
        free($2);
    }
    | TOK_INT TOK_ID TOK_ASSIGN exp TOK_SEMI {
        asm_declare_var($2);
        asm_assign_var($2);
        free($2);
    }
    | TOK_ID TOK_ASSIGN exp TOK_SEMI {
        asm_assign_var($1);
        free($1);
    }
    | TOK_CIN cin_chain TOK_SEMI
    | TOK_COUT cout_chain TOK_SEMI
    ;

cin_chain:
    TOK_RSHIFT TOK_ID {
        asm_read_int($2);
        free($2);
    }
    | cin_chain TOK_RSHIFT TOK_ID {
        asm_read_int($3);
        free($3);
    }
    ;

cout_chain:
    TOK_LSHIFT exp { asm_print_int(); }
    | TOK_LSHIFT TOK_ENDL { asm_print_newline(); }
    | cout_chain TOK_LSHIFT exp { asm_print_int(); }
    | cout_chain TOK_LSHIFT TOK_ENDL { asm_print_newline(); }
    ;


exp:
    term
    | exp TOK_PLUS term {
        printf("\tpop ebx\n\tpop eax\n\tadd eax, ebx\n\tpush eax\n");
    }
    | exp TOK_MINUS term {
        printf("\tpop ebx\n\tpop eax\n\tsub eax, ebx\n\tpush eax\n");
    }
    ;

term:
    factor
    | term TOK_MUL factor {
        printf("\tpop ebx\n\tpop eax\n\timul eax, ebx\n\tpush eax\n");
    }
    ;


factor:
    TOK_NUMBER {
        printf("\tpush %d\n", $1);
    }
    | TOK_ID {
        printf("\tpush dword [%s]\n", $1);
        free($1);
    }
    | TOK_LPAREN exp TOK_RPAREN {

    }
    ;

%%


void yyerror(const char *s) {
    fprintf(stderr, "Eroare sintactica la linia %d: %s\n", yylineno, s);
    exit(1);
}

void asm_header() {
    printf("extern _printf\nextern _scanf\nextern _exit\n");
    printf("\nsection .data\nfmt_in: db \"%%d\", 0\nfmt_out: db \"%%d\", 0\nfmt_nl: db 10, 0\n");
    printf("\nsection .text\nglobal _main\n_main:\n");
}

void asm_declare_var(char* name) {
    printf("\nsection .data\n%s: dd 0\nsection .text\n", name);
}

void asm_assign_var(char* name) {
    printf("\tpop eax\n\tmov [%s], eax\n", name);
}

void asm_read_int(char* name) {
    printf("\tpush %s\n\tpush fmt_in\n\tcall _scanf\n\tadd esp, 8\n", name);
}

void asm_print_int() {
    printf("\tpush fmt_out\n\tcall _printf\n\tadd esp, 8\n");
}

void asm_print_newline() {
    printf("\tpush fmt_nl\n\tcall _printf\n\tadd esp, 4\n");
}

int main() {
    yyparse();
    return 0;
}