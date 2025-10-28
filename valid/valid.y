%{
#include <stdio.h>
#include <stdlib.h>
int valid = 1;    
%}

%token DIGIT LETTER

%%
start:
    LETTER s
;

s: LETTER
    | DIGIT
    |
;


%%

void yyerror(char *s)
{
    printf("Error occurred %s", s);
    valid = 0;
}

int main()
{
    printf("Enter identifier : ");
    yyparse();
    if (valid)
    printf("Valid identifier");
    else
    printf("Invalid identifier");

    return 0;
}