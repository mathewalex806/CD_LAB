%{

#include <stdio.h>
#include <stdlib.h>
int valid = 0;
int yylex(void);
%}

%token FOR OPERAND OPERATOR 

%%

program : program statement
        |
;

statement : FOR '{' OPERAND OPERATOR OPERAND ';' '}'
;



%%

void yyerror(char *s)
{
    printf("Error occured %s",s);
    valid = 0;
}

int main()
{
    printf("Enter string :\t\n");
    if (yyparse() == 0) {
        valid = 1;
    }
    if (valid)
    {
        printf("\nValid string\n");
    }
    else
    {
        printf("Invalid string\n");
    }
    return 0;
}