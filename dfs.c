#include <stdio.h>
#define MAXV 20
int adj[MAXV][MAXV], visited[MAXV], n;
void dfs(int v)
{
    int i;
    visited[v] = 1;
    printf("%d ", v);
    for (i = 0; i < n; i++)
        if (adj[v][i] && !visited[i])
            dfs(i);
}
int main(void)
{
    int i, j, start, components = 0;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter adjacency matrix:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &adj[i][j]);
    printf("Enter starting vertex: ");
    scanf("%d", &start);
    printf("\nDFS traversal: ");
    dfs(start);
    components = 1;
    for (i = 0; i < n; i++)         /* cover disconnected parts */
        if (!visited[i]) {
            dfs(i);
            components++;
        }
    printf("\nNumber of connected components = %d\n", components);
    return 0;
}