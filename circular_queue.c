#include <stdio.h>
#define MAX 5
int queue[MAX];
int front = -1, rear = -1;
void insertQueue(int item)
{
    if ((rear + 1) % MAX == front) {
        printf("Circular queue is full\n");
        return;
    }
    if (front == -1)
        front = 0;
    rear = (rear + 1) % MAX;
    queue[rear] = item;
    printf("Inserted: %d\n", item);
}
void removeQueue(void)
{
    if (front == -1) {
        printf("Circular queue is empty\n");
        return;
    }
    printf("Deleted: %d\n", queue[front]);
    if (front == rear)
        front = rear = -1;
    else
        front = (front + 1) % MAX;
}
void printQueue(void)
{
    int i;
    if (front == -1) {
        printf("Circular queue is empty\n");
        return;
    }
    printf("Queue elements: ");
    i = front;
    while (1) {
        printf("%d ", queue[i]);
        if (i == rear)
            break;
        i = (i + 1) % MAX;
    }
    printf("\n");
}
int main(void)
{
    int choice, item;
    do {
        printf("\n--- CIRCULAR QUEUE MENU ---\n");
        printf("1. Enqueue\n2. Dequeue\n3. Display\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            printf("Enter value: ");
            scanf("%d", &item);
            insertQueue(item);
            break;
        case 2:
            removeQueue();
            break;
        case 3:
            printQueue();
            break;
        case 4:
            printf("Exiting circular queue menu\n");
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice != 4);
    return 0;
}