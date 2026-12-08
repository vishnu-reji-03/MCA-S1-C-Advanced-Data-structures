#include <stdio.h>
#define MAXV 20
#define INF  9999
int main(void)
{
    int cost[MAXV][MAXV], key[MAXV], parent[MAXV], inTree[MAXV];
    int n, i, j, u, v, min, total = 0;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter cost adjacency matrix (0 = no edge):\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++) {
            scanf("%d", &cost[i][j]);
            if (cost[i][j] == 0 && i != j)
                cost[i][j] = INF;
        }
    for (i = 0; i < n; i++) {
        key[i] = INF;
        inTree[i] = 0;
    }
    key[0] = 0;
    parent[0] = -1;
    for (i = 0; i < n; i++) {
        min = INF + 1;
        u = -1;
        for (v = 0; v < n; v++)
            if (!inTree[v] && key[v] < min) {
                min = key[v];
                u = v;
            }
        if (u == -1 || key[u] == INF) {
            printf("Graph is not connected\n");
            return 0;
        }
        inTree[u] = 1;
        for (v = 0; v < n; v++)
            if (!inTree[v] && cost[u][v] < key[v]) {
                key[v] = cost[u][v];
                parent[v] = u;
            }
    }
    printf("\nEdges of the Minimum Spanning Tree\n");
    printf("Edge\t\tCost\n");
    for (i = 1; i < n; i++) {
        printf("%d - %d\t\t%d\n", parent[i], i, cost[parent[i]][i]);
        total += cost[parent[i]][i];
    }
    printf("Total cost of MST = %d\n", total);
    return 0;
}