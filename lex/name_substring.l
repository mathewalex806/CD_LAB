%{
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char name[20];
%}

%%
[a-zA-Z]+   {     
            if (strstr(yytext, name)!= NULL)
                {
                printf("Substring found in %s\n",yytext);
                }
            else
            {
                printf("Substring not found in %s\n",yytext);
            }
            }   

\n
.
%%


int yywrap(void)
{
    return 1;
}

int main()
{
    printf("Enter your name :");
    scanf("%s\n",name);
    printf("Enter the string : ");
    yylex();
    return 0;
}