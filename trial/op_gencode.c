#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void gen_code_op(char *input, char op, char *reg)
{
    int i=0, j=0;
    char temp[100];
    while (input[i]!= '\0')
    {
        if (input[i] == op)
        {
            printf("\n%c\t%c\t%c\t%c\n", op, *reg, input[i-1], input[i+1]);
            input[j-1] = *reg;
            i+=2;
            (*reg) --;
            continue;
        }
        temp[j] = temp[i];
        i++;
        j++;
    }
}


void gen_code(char *input)
{
    char reg = 'Z';
    gen_code_op(input, '/', &reg);
    gen_code_op(input, '*', &reg);
    gen_code_op(input, '-', &reg);
    gen_code_op(input, '+', &reg);
    gen_code_op(input, '=', &reg);

}



int main()
{
    char inp[100];
    printf("Enter expression:\n\n");
    scanf("%s", inp);
    printf("Oprtr\tDestn\tOp1\tOp2\n");
    gen_code(inp);
}