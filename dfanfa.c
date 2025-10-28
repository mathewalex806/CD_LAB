#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define MAX 10

int nfa_trans[MAX][MAX][MAX];
int dfa_state[MAX][MAX];
int dfa_trans[MAX][MAX];      
int dfa_state_count = 0;
int n, symbols;


void printset(int set[])
{
    printf('{');
    for (int i=0; i< n; i++)
    {
        if (set[i])
        printf("%d\t",i);
    }
    printf("}");
}

bool sameset(int seta[], int setb[])
{
    for(int i=0; i< n ; i++)
    {
        if (seta[i]!=setb[i])
        return false;
    }
    return true;
}


int main() {
    printf("Enter number of NFA states: ");
    scanf("%d", &n);

    printf("Enter number of input symbols: ");
    scanf("%d", &symbols);

  
    for (int i = 0; i < n; i++)
        for (int s = 0; s < symbols; s++)
            for (int j = 0; j < n; j++)
                nfa_trans[i][s][j] = 0;


    for (int i = 0; i < MAX; i++)
        for (int s = 0; s < MAX; s++)
            dfa_trans[i][s] = -1;

    int t;
    printf("Enter number of transitions: ");
    scanf("%d", &t);
    printf("Enter transitions as: from symbol to\n");
    for (int i = 0; i < t; i++) {
        int from, sym, to;
        scanf("%d %d %d", &from, &sym, &to);
        if(from < 0 || from >= n || sym < 0 || sym >= symbols || to < 0 || to >= n) {
            printf("Invalid transition ignored: %d %d %d\n", from, sym, to);
            continue;
        }
        nfa_trans[from][sym][to] = 1;
    }



    
    return 0;
}
