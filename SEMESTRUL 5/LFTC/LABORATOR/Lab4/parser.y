
%{
#include <stdio.h>
#include <iostream>

using namespace std;

extern int yylex(void);
extern int yyerror(const char *s);
extern int line;

%}

// Terminale

%token T_INT T_DOUBLE T_VOID T_STRUCT T_IF T_ELSE T_WHILE T_CIN T_COUT T_RETURN T_CATTIMP T_EXECUTA T_SFCATTIMP T_FLOAT

%token T_ID T_CONST
%token T_LE T_GE T_EQ T_NE T_SHL T_SHR
%nonassoc IF_WITHOUT_ELSE
%nonassoc T_ELSE
%left T_LE T_GE T_EQ T_NE
%left '<' '>'
%left '+' '-'
%left '*' '/'
%right '='

// Nonterminale

%%

program : function_definition
        ;

function_definition : T_INT T_ID '(' ')' block
                    | T_VOID T_ID '(' ')' block
                    ;
statement_list : statement statement_list
               | /* epsilon */
               ;

statement : declaration ';'
          | assignment ';'
          | if_statement
          | while_statement
          | io_statement ';'
          | return_statement ';'
          | block
          ;

block : '{' statement_list '}'
      ;

declaration : type T_ID
            | type T_ID '=' expression
            ;

type : T_INT
     | T_DOUBLE
     | T_VOID
     | T_STRUCT
     | T_FLOAT
     ;

assignment : T_ID '=' expression
           ;

if_statement : T_IF '(' expression ')' statement %prec IF_WITHOUT_ELSE
             | T_IF '(' expression ')' statement T_ELSE statement
             ;

while_statement : T_WHILE '(' expression ')' statement
                | T_CATTIMP expression T_EXECUTA assignment T_SFCATTIMP
                ;

io_statement : T_CIN T_SHR T_ID
             | T_COUT T_SHL expression
             ;

return_statement : T_RETURN expression
                 | T_RETURN
                 ;

expression : T_CONST
           | T_ID
           | '(' expression ')'
           | expression '+' expression
           | expression '-' expression
           | expression '*' expression
           | expression '/' expression
           | expression T_LE expression
           | expression T_GE expression
           | expression T_EQ expression
           | expression T_NE expression
           | expression '<' expression
           | expression '>' expression
           | T_ID '(' argument_list ')'
           | '-' expression %prec '*'
           ;

argument_list : expression argument_list_tail
              | /* epsilon */
              ;

argument_list_tail : ',' expression argument_list_tail
                   | /* epsilon */
                   ;

%%

int yyerror(const char *s) {
    cerr << "Eroare sintactica la linia " << line << ": " << s << "\n";
    return 0;
}

