#include <stdio.h>
#include <stdlib.h>


#define MAX 10
int n, symbols;
int e_transitions[MAX][MAX];
int transitions[MAX][MAX][MAX];
int new_transition[MAX][MAX][MAX];
int epsilon_closure[MAX][MAX];
int visited[MAX];


void dfs(int state, int closure[])
{
    visited[state] = 1;
    closure[state] = 1;
    for (int i=0; i< n; i++)
    {
        if(e_transitions[state][i] && !visited[i])
            dfs(i, closure);
        
    }

}


void epsilon_closure_compute()
{
    for (int i=0; i< n; i++)
    {
        for(int j=0; j< n; j++)
        {
            visited[j] = 0;
            epsilon_closure[i][j] = 0;
        }
        dfs(i, epsilon_closure[i]);
    }
}

void convert()
{
    for(int s=0 ; s<n; s++ )
    {
        for (int a = 0; a<symbols; a++)
        {

            for(int i=0; i< n; i++)
            new_transition[s][a][i] = 0;

            for (int i=0; i< n; i++)
            {
                if(epsilon_closure[s][i])
                {
                    for (int j=0; j<n; j++)
                    {
                        if (transitions[i][a][j])
                        {
                            for (int k=0; k<n; k++)
                            {
                                if (epsilon_closure[j][k])
                                {
                                    new_transition[s][a][k] = 1;
                                }
                            }
                        }
                    }
                }
            }

        }
    }
}


int main()
{
    printf("Enter the number of states :");
    scanf("%d",&n);
    printf("Enter the number of symbols :");
    scanf("%d",&symbols);

    for(int i = 0; i < n; i++)
        for(int a = 0; a < symbols; a++)
            for(int j = 0; j < n; j++)
                transitions[i][a][j] = 0;

    int t;
    printf("Enter number of normal transitions: ");
    scanf("%d", &t);
    printf("Enter transitions as (from state - input symbot - to state):\n");
    for(int i = 0; i < t; i++) {
        int from, sym, to;
        scanf("%d %d %d", &from, &sym, &to);
        transitions[from][sym][to] = 1;
    }

    printf("Enter number of epsilon transitions: ");
    scanf("%d", &t);
    printf("Enter each epsilon transition as (from state - to state):\n");

    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            e_transitions[i][j] = 0;
    for(int i = 0; i < t; i++) {
        int from, to;
        scanf("%d %d", &from, &to);
        e_transitions[from][to] = 1;
    }

    epsilon_closure_compute();

    printf("\nEpsilon Closure Table");
    for (int i=0; i< n; i++)
    {
        for (int j = 0; j< n; j++)
        {
            printf("%d\t",epsilon_closure[i][j]);
        }
        printf("\n");
    }

    convert();

    printf("\nNew transition table (after e-nfa to nfa transition):\n");
    for(int s = 0; s < n; s++) {
        for(int a = 0; a < symbols; a++) {
            printf("From state %d on input %d: { ", s, a);
            for(int j = 0; j < n; j++) {
                if(new_transition[s][a][j])
                    printf("%d ", j);
            }
            printf("}\n");
        }
    }

    return 0;
    
}