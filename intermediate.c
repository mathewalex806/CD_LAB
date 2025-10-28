#include <stdio.h>
#include <stdlib.h>
#include<string.h>

#define MAX 100


void generate_code_op(char *expression, char op, char *reg)
{

    char temp[MAX];
    int i=0, j=0;
    while(expression[i] != '\0')
    {
        if (expression[i] == op)
        {
            printf("%c\t%c\t%c\t%c\n", op, *reg, expression[i-1], expression[i+1]);
            temp[j-1] = *reg;
            i+=2;
            (*reg) --;
            continue;
        }
        temp[j] = expression[i];
        i++;
        j++;
    }
    temp[++j] = '\0';
    strcpy(expression, temp);
}

void generate_code(char *expression)
{
    char reg = 'Z';
    generate_code_op(expression, '/', &reg);
    generate_code_op(expression, '*', &reg);
    generate_code_op(expression, '-', &reg);
    generate_code_op(expression, '+', &reg);
    generate_code_op(expression, '=', &reg);
}


int main()
{
    char expression[MAX];
    printf("Enter your expression :");
    scanf("%s",expression);
    generate_code(expression);

}