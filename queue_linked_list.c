#include<stdio.h>
#include<conio.h>
#include<stdlib.h>

struct Node{
    int data;
    struct Node *next;
};

struct Node *newNode;
struct Node *front = NULL;
struct Node *rear = NULL;

void enqueue(){
    newNode = malloc(sizeof(struct Node));
    printf("Enter the data:\n");
    scanf("%d", &newNode->data);
    newNode->next = NULL;

    if(front == NULL){
        front = newNode;
        rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }

    printf("Element added to rear:\n");

}

void dequeue(){
    struct Node *temp;
    if(front == NULL){
        printf("There is no elements to delete:\n");
        return;
    }

    temp = front;

    if(front == rear){
        front = NULL;
        rear = NULL;
    } else {
        front = front->next;
    }

    printf("The element deleted is %d:\n", temp->data);
    free(temp);
}

void display(){
    struct Node *temp;
    if(front == NULL){
        printf("No elements to display:\n");
        return;
    }

    printf("The elements are:\n");

    temp = front;
    while (temp) {
        printf("%d\t", temp->data);
        temp = temp->next;
    }
}

void main(){
    int choice;
    while(1){
        printf("Enter the queue operation to preform:\n");
        printf("1. Insert:\n");
        printf("2. Delete:\n");
        printf("3. Display:\n");
        printf("4. Exit:\n");
        printf("\n");
        printf("Enter your choice:\n");
        scanf("%d", &choice);
        printf("\n");

        switch(choice){
            case 1:
                enqueue();
                break;
            
            case 2:
                dequeue();
                break;

            case 3:
                display();
                break;

            case 4:
                return;

            default:
                printf("Invalid option selected:\n");
        }
    }
}