%{

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int valid = 1;
%}

%token DIGIT LETTER 

%%

start:
    LETTER 
;

s:
    LETTER s
    | DIGIT s
    |
;


%%

int yyerror(char *s)
{
    printf("Error occured : %s",s);
    valid = 0;
    return 1;
}


int main(void)
{
    printf("Enter name to be tested :");
    yyparse();
    if (valid)
    {
        printf("Valid identifier");
    }
    return 0;
}