%{
    
#include <stdio.h>
#include <string.h>
#include "y.tab.h"
    
%}

%%
for                                                 {return FOR;}
[a-zA-Z_][a-zA-Z0-9_]*                              {return OPERAND;}
"="|"<"|">"|">="|"<="|"=="|"!="|"++"|"--"           {return OPERATOR;}
"("                                                 {return '(';}
")"                                                 {return ')';}
"{"                                                 {return '{';}
"}"                                                 {return '}';}
";"                                                 {return ';';}
[\n\t ]                                            ; /* Skip whitespace */
.                                                  {return yytext[0];}
%%

int yywrap(void)
{
    return 1;
}