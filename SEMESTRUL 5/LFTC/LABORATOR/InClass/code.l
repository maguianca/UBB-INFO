
%{
#include "parser.tab.h"
#include <string.h>
#include <stdlib.h>
%}

%%
[a-z]+ {
    yylval.str = strdup(yytext);
    return WORD;
}
[ \t\n]+    {}
.           {}
%%

int yywrap() {
    return 1;
}
