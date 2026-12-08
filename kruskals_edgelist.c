#include <stdio.h>

int parent[10];
int rank[10];
int find(int x);

struct EdgeList {
    int u, v, weight;
};


void unionSet(int x, int y) {
    int a = find(x);
    int b = find(y);
    if (rank[a] < rank[b]) {
        parent[a] = b;
    } else if (rank[a] > rank[b]) {
        parent[b] = a;
    } else {
        parent[b] = a;
        rank[a] ++;
    }
}

int find(int x) {
    if (parent[x] == x){
        return x;
    }
    return find(parent[x]);
}

void sortEdges(struct EdgeList edges[], int e) {
    struct EdgeList temp;
    for (int i=0; i<e-1; i++) {   // since the edge starts from 0 e-1 edges
        for (int j=0; j<e-i-1; j++) {
            if (edges[j].weight > edges[j+1].weight) {
                temp = edges[j];
                edges[j] = edges[j+1];
                edges[j+1] = temp;
            }
        }
    }
}

void main () {
    int n = 5;

    struct EdgeList edges[] = {
        {0, 1, 2},
        {0, 2, 3},
        {1, 2, 1},
        {1, 3, 4},
        {2, 3, 5},
        {2, 4, 6},
        {3, 4, 2}
    };
    int e = sizeof(edges)/sizeof(edges[0]);

    for(int i=0; i<n; i++) {
        parent[i] = i;
        rank[i] = 0;
    }

    sortEdges(edges, e);

    for(int i=0; i<n; i++) {
        printf("%d\t", parent[i]);
    }

    // printf("The sorted edges are:\n");
    // for (int i=0; i<e; i++) {
    //     printf("%d - %d : %d\t", edges[i].u, edges[i].v, edges[i].weight);
    // }

    int total_weight = 0, count = 0;
    for (int i=0; i<e; i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].weight;

        if (find(u) != find(v)) {
            printf("%d -- %d : %d\n", u, v, w);
            total_weight += w;
            count ++;
            unionSet(u, v);
        }

        if (count == n-1){
            break;
        }
    }

    printf("The total MST weight is %d", total_weight);

}