#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
char stack[100];
int top = 0;

void push(char ch)
{
    stack[++top] = ch;
}

void printStatus(char *input, int i, char *action)
{
    for (int j = 0; j <= top; j++)
        printf("%c", stack[j]); 

    printf("\t\t");

    for (int j = i; input[j]; j++)
        printf("%c", input[j]);

    printf("$\t\t%s\n", action);
}



int reduce()
{
    if (top >= 1 && stack[top] == 'i')
    {
        stack[top] = 'E';
        return 1;
    }


    if (top >= 3 && stack[top] == 'E' && (stack[top - 1] == '+' || stack[top - 1] == '*') && stack[top - 2] == 'E')
    {
        stack[top - 2] = 'E';  
        top -= 2;              
        return 1;
    }

    if (top >=3 &&(stack[top]==')' &&(stack[top-1]== 'E')&& stack[top-2]=='('))
    {
        stack[top-2] = 'E';
        top -=2;
        return 1;
    }

    return 0;

}


int main()
{
    stack[0] = '$';
    char input[100];
    printf("STACK\t\tINPUT\t\tACTION\n");
    int i=0;
    printf("Enter the input string :");
    scanf("%s", input);
    while(1)
    {
        while(reduce())
        {
            printStatus(input, i, "REDUCE");
        }

        if (input[i] == '\0')
        break;

        push(input[i]);
        printStatus(input, i, "Shift");
        i++;
    }

    if (top == 1 && stack[top] == 'E')
        printf("\nString Accepted\n");
    else
        printf("\nString Rejected\n");

    return 0;
}
