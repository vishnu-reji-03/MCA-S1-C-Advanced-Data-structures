#include <stdio.h>
#define MAXV 20
int adj[MAXV][MAXV], visited[MAXV], queue[MAXV], n;
void bfs(int start)
{
    int front = 0, rear = 0, u, v;
    visited[start] = 1;
    queue[rear++] = start;
    while (front < rear) {
        u = queue[front++];
        printf("%d ", u);
        for (v = 0; v < n; v++)
            if (adj[u][v] && !visited[v]) {
                visited[v] = 1;
                queue[rear++] = v;
            }
    }
}
int main(void)
{
    int i, j, start, components = 1;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter adjacency matrix:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &adj[i][j]);
    printf("Enter starting vertex: ");
    scanf("%d", &start);
    printf("\nBFS traversal: ");
    bfs(start);
    for (i = 0; i < n; i++)
        if (!visited[i]) {
            bfs(i);
            components++;
        }
    printf("\nNumber of connected components = %d\n", components);
    return 0;
}