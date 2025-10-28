%{
#include <stdio.h>
#include <stdlib.h>
void yyerror(const char *s);
int yylex(void);

%}

%token NUMBER

%%

start:
    expression '\n'         {printf("Result is %d",$1);}
;

expression:
    expression '+' term     {$$ = $1+$3;}
    | expression '-' term   {$$ = $1-$3;}
    | term                  {$$ = $1;}
    |
;

term:
    NUMBER                  {$$ = $1;}
;

%%

void yyerror(char *s)
{
    printf("Error occurred : %s",s);
}

int main()
{
    printf("Enter your expression ");
    yyparse();
    return 0;
}