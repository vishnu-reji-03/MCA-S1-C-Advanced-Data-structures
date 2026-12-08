#include <stdio.h>
#define MAXV 20
int main(void)
{
    int adj[MAXV][MAXV] = {0}, indeg[MAXV] = {0}, queue[MAXV], order[MAXV];
    int n, m, i, u, v, front = 0, rear = 0, count = 0;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter number of edges: ");
    scanf("%d", &m);
    printf("Enter directed edges (from to):\n");
    for (i = 0; i < m; i++) {
        scanf("%d %d", &u, &v);
        if (!adj[u][v]) {
            adj[u][v] = 1;
            indeg[v]++;
        }
    }
    for (i = 0; i < n; i++)
        if (indeg[i] == 0)
            queue[rear++] = i;
    while (front < rear) {
        u = queue[front++];
        order[count++] = u;
        for (v = 0; v < n; v++)
            if (adj[u][v] && --indeg[v] == 0)
                queue[rear++] = v;
    }
    if (count != n) {
        printf("\nThe graph has a cycle; topological ordering is not possible\n");
        return 0;
    }
    printf("\nTopological order: ");
    for (i = 0; i < n; i++)
        printf("%d%s", order[i], i < n - 1 ? " -> " : "\n");
    return 0;
}