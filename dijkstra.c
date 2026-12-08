#include <stdio.h>
#define MAXV 20
#define INF  9999
void printPath(int parent[], int v)
{
    if (parent[v] == -1) {
        printf("%d", v);
        return;
    }
    printPath(parent, parent[v]);
    printf(" -> %d", v);
}
int main(void)
{
    int cost[MAXV][MAXV], dist[MAXV], parent[MAXV], visited[MAXV];
    int n, src, i, j, u, min;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter cost adjacency matrix (0 = no edge):\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++) {
            scanf("%d", &cost[i][j]);
            if (cost[i][j] == 0 && i != j)
                cost[i][j] = INF;
        }
    printf("Enter source vertex: ");
    scanf("%d", &src);
    for (i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }
    dist[src] = 0;
    for (i = 0; i < n - 1; i++) {
        min = INF + 1;
        u = -1;
        for (j = 0; j < n; j++)
            if (!visited[j] && dist[j] < min) {
                min = dist[j];
                u = j;
            }
        if (u == -1)
            break;
        visited[u] = 1;
        for (j = 0; j < n; j++)
            if (!visited[j] && cost[u][j] != INF && dist[u] + cost[u][j] < dist[j]) {
                dist[j] = dist[u] + cost[u][j];
                parent[j] = u;
            }
    }
    printf("\nShortest paths from vertex %d\n", src);
    printf("Vertex\tDistance\tPath\n");
    for (i = 0; i < n; i++) {
        printf("%d\t", i);
        if (dist[i] == INF) {
            printf("INF\t\tunreachable\n");
        } else {
            printf("%d\t\t", dist[i]);
            printPath(parent, i);
                     printf("\n");
        }
    }
    return 0;
}