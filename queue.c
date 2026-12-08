#include<stdio.h>
#include<conio.h>

#define SIZE 6 

int queue[SIZE];
int front = -1;
int rear = -1;


void enqueue() {

    int item;
    if (rear == SIZE-1){
        printf("The queue is full:\n");
        return;
    }

    if(front == -1){
        front++;
        rear++;
    } else {
        rear++;
    }

    printf("Enter the element:\n");
    scanf("%d", &item);

    queue[rear] = item;
    printf("Element entered to the rear of the queue:\n");

}


void dequeue(){

    int item;
    if(front==-1){
        printf("There is no element to delete from the queue:\n");
        return;
    }

    if(front>rear){
        printf("There is no elements to delete:\n");
        return;
    }

    item = queue[front];
    front++;
    printf("The element deleted is: %d\n",item);
}


void display(){
    if(front == -1) {
        printf("No elements to display:\n");
        return;
    }
    if (front>rear) {
        printf("There is no elements to display:\n");
        return;
    }

    printf("The queue elements are:\n");
    for(int i=front; i<=rear; i++){
        printf("%d\t", queue[i]);
    }
    printf("\n");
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