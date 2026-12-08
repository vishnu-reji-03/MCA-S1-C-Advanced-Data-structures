#include <stdio.h>
#include <stdlib.h>
struct ListNode {
    int data;
    struct ListNode *next;
};
struct ListNode *head = NULL;
void insertBeginning(int value)
{
    struct ListNode *p = malloc(sizeof(struct ListNode));
    if (p == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    p->data = value;
    p->next = head;
    head = p;
}
void insertEnd(int value)
{
    struct ListNode *p = malloc(sizeof(struct ListNode));
    struct ListNode *temp;
    if (p == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    p->data = value;
    p->next = NULL;
    if (head == NULL) {
        head = p;
        return;
    }
    temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = p;
}
void insertPosition(int value, int position)
{
    struct ListNode *p, *temp;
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
    p = malloc(sizeof(struct ListNode));
    if (p == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    p->data = value;
    p->next = temp->next;
    temp->next = p;
}
void deleteBeginning(void)
{
    struct ListNode *temp;
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    temp = head;
    head = head->next;
    printf("Deleted: %d\n", temp->data);
    free(temp);
}
void deleteEnd(void)
{
    struct ListNode *temp, *previous;
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    if (head->next == NULL) {
        deleteBeginning();
        return;
    }
    previous = NULL;
    temp = head;
    while (temp->next != NULL) {
        previous = temp;
        temp = temp->next;
    }
    previous->next = NULL;
    printf("Deleted: %d\n", temp->data);
    free(temp);
}
void deletePosition(int position)
{
    struct ListNode *temp, *target;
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
    for (i = 1; temp != NULL && i < position - 1; i++)
        temp = temp->next;
    if (temp == NULL || temp->next == NULL) {
        printf("Invalid position\n");
        return;
    }
    target = temp->next;
    temp->next = target->next;
    printf("Deleted: %d\n", target->data);
    free(target);
}
void searchList(int value)
{
    struct ListNode *temp = head;
    int pos = 1;
    while (temp != NULL) {
        if (temp->data == value) {
            printf("Element %d found at position %d\n", value, pos);
            return;
        }
        temp = temp->next;
        pos++;
    }
    printf("Element %d not found\n", value);
}
void displayList(void)
{
    struct ListNode *temp = head;
    if (temp == NULL) {
        printf("Linked list is empty\n");
        return;
    }
    printf("Linked list: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}
int main(void)
{
    int choice, value, position;
    do {
        printf("\n--- LINKED LIST MENU ---\n");
        printf("1. Insert at beginning\n");
        printf("2. Insert at end\n");
        printf("3. Insert at position\n");
        printf("4. Delete at beginning\n");
        printf("5. Delete at end\n");
        printf("6. Delete at position\n");
        printf("7. Search\n");
        printf("8. Display\n");
        printf("9. Exit\n");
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
            printf("Enter value to search: ");
            scanf("%d", &value);
            searchList(value);
            break;
        case 8:
            displayList();
            break;
        case 9:
            printf("Exiting linked list menu\n");
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice != 9);
    while (head != NULL) {
        struct ListNode *t = head;
        head = head->next;
        free(t);
    }
    return 0;
}