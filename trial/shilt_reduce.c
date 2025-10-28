#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int findIndex(char ter[], int n_ter, char symbol)
{
    for (int i = 0; i < n_ter; i++)
    {
        if (ter[i] == symbol)
            return i;
    }
    return -1;
}

int main()
{
    char ter[10], opt[10][10];
    char stack[30], input[30];
    int n_ter = 0;

    printf("Enter the number of terminals: ");
    scanf("%d", &n_ter);

    printf("Enter the terminals: ");
    for (int i = 0; i < n_ter; i++)
        scanf(" %c", &ter[i]);

    printf("\nEnter the operator precedence table:\n");
    for (int i = 0; i < n_ter; i++)
    {
        for (int j = 0; j < n_ter; j++)
        {
            printf("Relation between %c and %c: ", ter[i], ter[j]);
            scanf(" %c", &opt[i][j]);
        }
    }

    printf("\nEntered Operator Precedence Table:\n\t");
    for (int i = 0; i < n_ter; i++)
        printf("%c\t", ter[i]);
    printf("\n");
    for (int i = 0; i < n_ter; i++)
    {
        printf("%c\t", ter[i]);
        for (int j = 0; j < n_ter; j++)
            printf("%c\t", opt[i][j]);
        printf("\n");
    }

    printf("\nEnter the input string: ");
    scanf("%s", input);

    // Append $
    int len = strlen(input);
    input[len] = '$';
    input[len + 1] = '\0';

    // Initialize stack
    int top = 0;
    stack[top] = '$';

    printf("\nSTACK\t\tINPUT\t\tACTION\n");

    int i = 0;
    while (1)
    {
        // Print current stack and input
        for (int k = 0; k <= top; k++)
            printf("%c", stack[k]);
        printf("\t\t");

        for (int k = i; k < strlen(input); k++)
            printf("%c", input[k]);
        printf("\t\t");

        // Acceptance check
        if (stack[top] == '$' && input[i] == '$')
        {
            printf("String is accepted\n");
            break;
        }

        char top_stack = stack[top];
        char current_inp = input[i];

        int row = findIndex(ter, n_ter, top_stack);
        int col = findIndex(ter, n_ter, current_inp);

        if (row == -1 || col == -1)
        {
            printf("Error: Invalid symbol\n");
            break;
        }

        char precedence = opt[row][col];

        // Shift
        if (precedence == '<' || precedence == '=')
        {
            stack[++top] = precedence;
            stack[++top] = current_inp;
            printf("Shift %c\n", current_inp);
            i++;
        }
        // Reduce
        else if (precedence == '>')
        {
            while (stack[top] != '<' && top >= 0)
                top--;
            if (top < 0)
            {
                printf("Error during reduce\n");
                break;
            }
            top--;
            printf("Reduce\n");
        }
        else
        {
            printf("String not accepted (invalid relation)\n");
            break;
        }
    }

    return 0;
}
