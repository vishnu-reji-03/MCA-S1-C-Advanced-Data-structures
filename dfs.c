#include<stdio.h>

int adj[6][6] = {
    {0, 1, 1, 0, 0, 0},
    {1, 0, 0, 1, 1, 0},
    {1, 0, 0, 0, 0, 1},
    {0, 1, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 1},
    {0, 0, 1, 0, 1, 0}
};

int n = 6;
// int visited[6] = {0,0,0,0,0,0};
int visited[6]; // since the visited array  is global there is no need to initialize the array with zero since it is automatically initialized as 0

void dfs(int v){
    visited[v] = 1;
    printf("%d", v);
    for (int i=0; i<n; i++) {
        if (visited[i] == 0 && adj[v][i] == 1 ){
            dfs(i);
        }
    }
}

void main () {
    printf("The dfs traversal of the graph is:\n");
    dfs(0);
}