%{
#include <stdio.h>
#include <stdlib.h>
int valid = 1;    
%}

%token DIGIT  FOR OPERAND OPERATOR


%%
program: program statement
        |
;

statement:  FOR '('partA ';' partA ';' partA ')' '{' program '}'
;

partA:  OPERAND OPERATOR OPERAND
;

%%

void yyerror(char *s )
{
    printf("%s",s);
    valid = 0;
}

int main()
{
    printf("Enter string : \n");
    yyparse();
    if(valid)
    {
        printf("\nValid string\n");
    }
   
    else
    {
        printf("Invalid string\n");
    }
    

    return 0;
}




