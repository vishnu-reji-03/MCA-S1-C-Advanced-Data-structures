#include <stdio.h>
#include <stdlib.h>
struct DNode {
    int data;
    struct DNode *prev;
    struct DNode *next;
};
struct DNode *head = NULL;
struct DNode *newNode(int value)
{
    struct DNode *p = malloc(sizeof(struct DNode));
    if (p == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    p->data = value;
    p->prev = p->next = NULL;
    return p;
}
void insertBeginning(int value)
{
    struct DNode *p = newNode(value);
    if (p == NULL)
        return;
    p->next = head;
    if (head != NULL)
        head->prev = p;
    head = p;
}
void insertEnd(int value)
{
    struct DNode *p = newNode(value), *temp;
    if (p == NULL)
        return;
    if (head == NULL) {
        head = p;
        return;
    }
    temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = p;
    p->prev = temp;
}
void insertPosition(int value, int position)
{
    struct DNode *p, *temp;
    int i;
    if (position < 1) {
        printf("Invalid position\n");
        return;
    }
    if (position == 1) {
        insertBeginning(value);
        return;
    }
    temp = head;
    for (i = 1; temp != NULL && i < position - 1; i++)
    temp = temp->next;
    if (temp == NULL) {
        printf("Invalid position\n");
        return;
    }
    p = newNode(value);
    if (p == NULL)
        return;
    p->next = temp->next;
    p->prev = temp;
    if (temp->next != NULL)
        temp->next->prev = p;
    temp->next = p;
}
void deleteBeginning(void)
{
    struct DNode *temp;
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    temp = head;
    head = head->next;
    if (head != NULL)
        head->prev = NULL;
    printf("Deleted: %d\n", temp->data);
    free(temp);
}
void deleteEnd(void)
{
    struct DNode *temp;
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    if (temp->prev == NULL)
        head = NULL;
    else
        temp->prev->next = NULL;
    printf("Deleted: %d\n", temp->data);
    free(temp);
}
void deletePosition(int position)
{
    struct DNode *temp;
    int i;
    if (position < 1 || head == NULL) {
        printf("Invalid position or empty list\n");
        return;
    }
    if (position == 1) {
        deleteBeginning();
        return;
    }
    temp = head;
    for (i = 1; temp != NULL && i < position; i++)
        temp = temp->next;
    if (temp == NULL) {
        printf("Invalid position\n");
        return;
        }
    temp->prev->next = temp->next;
    if (temp->next != NULL)
        temp->next->prev = temp->prev;
    printf("Deleted: %d\n", temp->data);
    free(temp);
}
void displayForward(void)
{
    struct DNode *temp = head;
    if (temp == NULL) {
        printf("List is empty\n");
        return;
    }
    printf("Forward : NULL <-> ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}
void displayBackward(void)
{
    struct DNode *temp = head;
    if (temp == NULL) {
        printf("List is empty\n");
        return;
    }
    while (temp->next != NULL)
        temp = temp->next;
    printf("Backward: NULL <-> ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->prev;
    }
    printf("NULL\n");
}
int main(void)
{
    int choice, value, position;
    do {
        printf("\n--- DOUBLY LINKED LIST MENU ---\n");
        printf("1. Insert at beginning\n2. Insert at end\n");
        printf("3. Insert at position\n4. Delete at beginning\n");
        printf("5. Delete at end\n6. Delete at position\n");
        printf("7. Display forward\n8. Display backward\n9. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            printf("Enter value: ");
            scanf("%d", &value);
            insertBeginning(value);
            displayForward();
            break;
        case 2:
            printf("Enter value: ");
            scanf("%d", &value);
            insertEnd(value);
            displayForward();
            break;
        case 3:
         printf("Enter value and position: ");
            scanf("%d %d", &value, &position);
            insertPosition(value, position);
            displayForward();
            break;
        case 4:
            deleteBeginning();
            displayForward();
            break;
        case 5:
            deleteEnd();
            displayForward();
            break;
        case 6:
            printf("Enter position: ");
            scanf("%d", &position);
            deletePosition(position);
            displayForward();
            break;
        case 7:
            displayForward();
            break;
        case 8:
            displayBackward();
            break;
        case 9:
            printf("Exiting doubly linked list menu\n");
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice != 9);
    while (head != NULL) {
        struct DNode *t = head;
        head = head->next;
        free(t);
    }
    return 0;
}