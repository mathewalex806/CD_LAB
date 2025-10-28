%{
#include "y.tab.h"   // 👈 This line is missing in yours
#include <stdlib.h>
%}

%%
[0-9]+   { yylval = atoi(yytext); return NUMBER; }
\n        return '\n';
.         return yytext[0];
%%

int yywrap(void) { return 1; }
