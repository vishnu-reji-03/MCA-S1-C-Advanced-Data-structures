#include <stdio.h>

int adj[6][6] = {
    {0, 1, 1, 0, 0, 0},
    {1, 0, 0, 1, 1, 0},
    {1, 0, 0, 0, 0, 1},
    {0, 1, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 1},
    {0, 0, 1, 0, 1, 0}
};

int visited[6];
int n = 6, rear = -1, front = -1;
int queue[6];

void enque(int v) {
    if (rear == n-1) {
        printf("Cannot enter this vertex in the queue");
        return;
    } else {
        if (rear == -1) {
            front++;
            rear++;
        } else {
            rear++;
        }
    }
    queue[rear] = v;
}

int deque() {
    if(front == -1){
        printf("There is no elements in the queue:\n");
        return -1;
    } else {
        int element = queue[front];
        front ++;
        return element;
    }
}

void bfs(int v){

    visited[v] = 1;
    enque(v);
    
    while (front <= rear) {
        int current = deque();
        printf("%d", current);
        for(int i = 0; i<n; i++) {
            if(visited[i] == 0 && adj[current][i] == 1) {
                visited[i] = 1;
                enque(i);
            }
        }
    }

}

void main() {
    printf("The bfs traversal of the graph is:\n");
    bfs(0);
}