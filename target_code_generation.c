#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char icode[10][30], temp[30], opr[10];
    int i = 0, j;

    printf("Enter the intermediate code terminated by 'exit':\n");
    do {
        scanf("%s", icode[i]);
    } while (strcmp("exit", icode[i++]) != 0);

    i--; // step back to ignore 'exit'
    printf("\nTarget Code Generation");
    printf("\n************************\n");

    for (j = 0; j < i; j++) {
        strcpy(temp, icode[j]);

        switch (temp[3]) {
            case '+': strcpy(opr, "ADD"); break;
            case '-': strcpy(opr, "SUB"); break;
            case '*': strcpy(opr, "MUL"); break;
            case '/': strcpy(opr, "DIV"); break;
            default: strcpy(opr, "INV"); break;
        }

        // Expected input format: t=x+y
        printf("\n\tMOV %c, R%d", temp[2], j);    // move first operand
        printf("\n\t%s %c, R%d", opr, temp[4], j); // perform operation
        printf("\n\tMOV R%d, %c", j, temp[0]);     // move result back
        printf("\n");
    }

    return 0;
}
