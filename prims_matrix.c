#include<stdio.h>

int graph[5][5] =  {
        {0, 2, 3, 9999, 9999},
        {2, 0, 1, 4, 9999},
        {3, 1, 0, 5, 6},
        {9999, 4, 5, 0, 2},
        {9999, 9999, 6, 2, 0}
    };

void prims_spanning(int n) {
    int visited[n], min = 9999, i, j, edge = 0, u, v, total=0;
    for (i=0; i<n; i++) {
        visited[i] = 0;
    }
    visited[0] = 1;
    while (edge < n-1) {
        min = 9999;
        for (i=0; i<n; i++) {
            if (visited[i]) {
                for (j=0; j<n; j++) {
                    if (!visited[j] && graph[i][j] != 0 && graph[i][j] < min) {
                        min = graph[i][j];
                        u = i;
                        v = j;
                    }
                }
            }
        }
        printf("%d : %d -> %d \n", u, v, min);
        total += min;
        edge++;
        visited[v] = 1;
    }
    printf("The minimum cost of the spanning tree is: %d", total);
}




void main () {
    int n = 5;
    // printf("Enter the size of the graph matrix:\n");
    // scanf("%d", &n);

    // printf("Enter the weight of the graph in a matrix format:\n");
    // for (int i=0; i<n; i++){
    //     for (int j=0; j<n; j++) {
    //         scanf("%d", &graph[i][j]);
    //     }
    // }

    // printf("The matrix is:\n");
    // for (int i=0; i<n; i++){
    //     for (int j=0; j<n; j++) {
    //         printf("%d\t", graph[i][j]);
    //     }
    //     printf("\n");
    // }

    prims_spanning(n);
}