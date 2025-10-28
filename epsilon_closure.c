#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
int e_trans[MAX][MAX];
int visited[MAX];
int n, n_et;

void dfs(int state)
{
    visited[state] = 1;
    for (int i=0; i< n; i++)
    {
        if (e_trans[state][i] && !visited[i])
        {
            dfs(i);
        } 
    }
}

void epsilon_closure()
{
    for (int i=0; i< n; i++)
    {
        for (int j=0; j< n; j++)
        {
            visited[j] = 0;
        }

        dfs(i);

        printf("\n Epsilon Closure of state %d is :",i);
        for(int k=0; k<n; k++)
        {
            if (visited[k])
            printf("%d\t",k);
        }
        printf("\n");
    }
}


int main()
{
    

    printf("Enter the number of states : \t");
    scanf("%d",&n);
    for (int i=0; i<n; i++)
    {
        for (int j =0; j< n; j++)
        {
            e_trans[i][j] = 0;
        }
    }

    printf("Enter no of e transitions :\t");
    scanf("%d",&n_et);

    for (int i=0; i<n_et; i++)
    {
        int from, to;
        scanf("%d %d", &from, &to);
        e_trans[from][to] = 1;
    }

    epsilon_closure();
    return 0;
}