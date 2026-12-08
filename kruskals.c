#include <stdio.h>
#define MAXE 50
#define MAXV 20
struct Edge {
    int u, v, w;
};
int parent[MAXV];
int find(int x)
{
    while (parent[x] != x)
        x = parent[x];
    return x;
}
int main(void)
{
    struct Edge e[MAXE], tmp;
    int n, m, i, j, count = 0, total = 0, ru, rv;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter number of edges: ");
    scanf("%d", &m);
    printf("Enter edges (u v weight):\n");
    for (i = 0; i < m; i++)
        scanf("%d %d %d", &e[i].u, &e[i].v, &e[i].w);
    /* sort edges by weight (bubble sort) */
    for (i = 0; i < m - 1; i++)
        for (j = 0; j < m - i - 1; j++)
            if (e[j].w > e[j + 1].w) {
                tmp = e[j];
                e[j] = e[j + 1];
                e[j + 1] = tmp;
            }
    for (i = 0; i < n; i++)
        parent[i] = i;
    printf("\nEdges of the Minimum Spanning Tree\n");
    printf("Edge\t\tCost\n");
    for (i = 0; i < m && count < n - 1; i++) {
        ru = find(e[i].u);
        rv = find(e[i].v);
        if (ru != rv) {
            parent[ru] = rv;
            printf("%d - %d\t\t%d\n", e[i].u, e[i].v, e[i].w);
            total += e[i].w;
            count++;
        }
    }
    if (count != n - 1)
        printf("Graph is not connected; spanning forest cost = %d\n", total);
    else
        printf("Total cost of MST = %d\n", total);
    return 0;
}