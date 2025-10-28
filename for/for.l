%{
#include "y.tab.h"
%}

%%

for          { return FOR; }
[0-9]+       { return DIGIT; }
[a-zA-Z_][a-zA-Z0-9_]*  { return OPERAND; }
[+\-*/=><]   { return OPERATOR; }
[ \t\n]+     { /* skip whitespace */ }
.            { return yytext[0]; }

%%

int yywrap(void) { return 1; }
