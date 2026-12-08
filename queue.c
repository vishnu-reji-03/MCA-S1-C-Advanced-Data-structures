#include <stdio.h>
#include <stdlib.h>
struct QueueNode {
    int value;
    struct QueueNode *next;
};
struct QueueNode *frontNode = NULL;
struct QueueNode *rearNode = NULL;
void enqueue(int item)
{
    struct QueueNode *p = malloc(sizeof(struct QueueNode));
    if (p == NULL) {
        printf("Queue overflow: memory unavailable\n");
        return;
    }
    p->value = item;
    p->next = NULL;
    if (frontNode == NULL) {
        frontNode = rearNode = p;
    } else {
        rearNode->next = p;
        rearNode = p;
    }
    printf("Inserted: %d\n", item);
}
void dequeue(void)
{
    struct QueueNode *p;
    if (frontNode == NULL) {
        printf("Queue underflow\n");
        return;
    }
    p = frontNode;
    printf("Deleted: %d\n", p->value);
    frontNode = frontNode->next;
    if (frontNode == NULL)
        rearNode = NULL;
    free(p);
}
void peekQueue(void)
{
    if (frontNode == NULL)
        printf("Queue is empty\n");
    else
        printf("Front element: %d\n", frontNode->value);
}
void displayQueue(void)
{
    struct QueueNode *p = frontNode;
    if (p == NULL) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue: ");
    while (p != NULL) {
        printf("%d", p->value);
        if (p->next != NULL)
            printf(" -> ");
        p = p->next;
        }
    printf("\n");
}
int main(void)
{
    int choice, item;
    do {
        printf("\n--- QUEUE MENU ---\n");
        printf("1. Enqueue\n2. Dequeue\n3. Peek\n4. Display\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            printf("Enter value: ");
            scanf("%d", &item);
            enqueue(item);
            break;
        case 2:
            dequeue();
            break;
        case 3:
            peekQueue();
            break;
        case 4:
            displayQueue();
            break;
        case 5:
            printf("Exiting queue menu\n");
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice != 5);
    while (frontNode != NULL) {
        struct QueueNode *p = frontNode;
        frontNode = frontNode->next;
        free(p);
    }
    return 0;
}