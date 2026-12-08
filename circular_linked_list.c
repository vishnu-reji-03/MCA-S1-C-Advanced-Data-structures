#include <stdio.h>
#include <stdlib.h>
struct CNode {
    int data;
    struct CNode *next;
};
struct CNode *last = NULL;      /* points to the last node; last->next is the first */
int countNodes(void)
{
    struct CNode *p;
    int n = 0;
    if (last == NULL)
        return 0;
    p = last->next;
    do {
        n++;
        p = p->next;
    } while (p != last->next);
    return n;
}
struct CNode *newNode(int value)
{
    struct CNode *p = malloc(sizeof(struct CNode));
    if (p == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    p->data = value;
    p->next = p;
    return p;
}
void insertBeginning(int value)
{
    struct CNode *p = newNode(value);
    if (p == NULL)
        return;
    if (last == NULL) {
        last = p;
        return;
    }
    p->next = last->next;
    last->next = p;
}
void insertEnd(int value)
{
    struct CNode *p = newNode(value);
    if (p == NULL)
        return;
    if (last == NULL) {
        last = p;
        return;
    }
    p->next = last->next;
    last->next = p;
    last = p;
}
void insertPosition(int value, int position)
{
     struct CNode *temp, *p;
    int i, n = countNodes();
    if (position < 1 || position > n + 1) {
        printf("Invalid position\n");
        return;
    }
    if (position == 1) {
        insertBeginning(value);
        return;
    }
    if (position == n + 1) {
        insertEnd(value);
        return;
    }
    temp = last->next;
    for (i = 1; i < position - 1; i++)
        temp = temp->next;
    p = newNode(value);
    if (p == NULL)
        return;
    p->next = temp->next;
    temp->next = p;
}
void deleteBeginning(void)
{
    struct CNode *temp;
    if (last == NULL) {
        printf("List is empty\n");
        return;
    }
    temp = last->next;
    printf("Deleted: %d\n", temp->data);
    if (temp == last)
        last = NULL;
    else
        last->next = temp->next;
    free(temp);
}
void deleteEnd(void)
{
    struct CNode *temp;
    if (last == NULL) {
        printf("List is empty\n");
        return;
    }
    if (last->next == last) {
        deleteBeginning();
        return;
    }
    temp = last->next;
    while (temp->next != last)
        temp = temp->next;
    temp->next = last->next;
    printf("Deleted: %d\n", last->data);
    free(last);
    last = temp;
}
void deletePosition(int position)
{
    struct CNode *temp, *target;
    int i, n = countNodes();
    if (position < 1 || position > n) {
         printf("Invalid position or empty list\n");
        return;
    }
    if (position == 1) {
        deleteBeginning();
        return;
    }
    if (position == n) {
        deleteEnd();
        return;
    }
    temp = last->next;
    for (i = 1; i < position - 1; i++)
        temp = temp->next;
    target = temp->next;
    temp->next = target->next;
    printf("Deleted: %d\n", target->data);
    free(target);
}
void displayList(void)
{
    struct CNode *p;
    if (last == NULL) {
        printf("Circular list is empty\n");
        return;
    }
    p = last->next;
    printf("Circular list: ");
    do {
        printf("%d -> ", p->data);
        p = p->next;
    } while (p != last->next);
    printf("(back to %d)\n", last->next->data);
}
int main(void)
{
    int choice, value, position;
    do {
        printf("\n--- CIRCULAR LINKED LIST MENU ---\n");
        printf("1. Insert at beginning\n2. Insert at end\n");
        printf("3. Insert at position\n4. Delete at beginning\n");
        printf("5. Delete at end\n6. Delete at position\n");
        printf("7. Display\n8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            printf("Enter value: ");
            scanf("%d", &value);
            insertBeginning(value);
            displayList();
            break;
        case 2:
            printf("Enter value: ");
            scanf("%d", &value);
            insertEnd(value);
            displayList();
            break;
        case 3:
            printf("Enter value and position: ");
            scanf("%d %d", &value, &position);
            insertPosition(value, position);
            displayList();
            break;
        case 4:
            deleteBeginning();
            displayList();
            break;
        case 5:
            deleteEnd();
            displayList();
            break;
        case 6:
            printf("Enter position: ");
            scanf("%d", &position);
            deletePosition(position);
            displayList();
            break;
        case 7:
            displayList();
            break;
        case 8:
            printf("Exiting circular linked list menu\n");
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice != 8);
    while (last != NULL) {              /* free remaining nodes */
        struct CNode *t = last->next;
        if (t == last)
            last = NULL;
        else
            last->next = t->next;
        free(t);
    }
    return 0;
}