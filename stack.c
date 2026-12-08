#include <stdio.h>
#include <stdlib.h>
struct StackNode {
    int value;
    struct StackNode *link;
};
struct StackNode *topNode = NULL;
void push(int item)
{
    struct StackNode *p = malloc(sizeof(struct StackNode));
    if (p == NULL) {
        printf("Stack overflow: memory unavailable\n");
        return;
    }
    p->value = item;
    p->link = topNode;
    topNode = p;
    printf("Pushed: %d\n", item);
}
void pop(void)
{
    struct StackNode *p;
    if (topNode == NULL) {
        printf("Stack underflow\n");
        return;
    }
    p = topNode;
    printf("Popped: %d\n", p->value);
    topNode = topNode->link;
    free(p);
}
void peek(void)
{
    if (topNode == NULL)
        printf("Stack is empty\n");
    else
        printf("Top element: %d\n", topNode->value);
}
void showStack(void)
{
    struct StackNode *p = topNode;
    if (p == NULL) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack: ");
    while (p != NULL) {
        printf("%d", p->value);
        if (p->link != NULL)
            printf(" -> ");
        p = p->link;
    }
    printf("\n");
}
int main(void)
{
    int choice, item;
    do {
         printf("\n--- STACK MENU ---\n");
        printf("1. Push\n2. Pop\n3. Peek\n4. Display\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            printf("Enter value: ");
            scanf("%d", &item);
            push(item);
            break;
        case 2:
            pop();
            break;
        case 3:
            peek();
            break;
        case 4:
            showStack();
            break;
        case 5:
            printf("Exiting stack menu\n");
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice != 5);
    while (topNode != NULL) {
        struct StackNode *p = topNode;
        topNode = topNode->link;
        free(p);
    }
    return 0;
}