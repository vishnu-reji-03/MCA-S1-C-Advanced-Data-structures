#include <stdio.h>
#define MAX 100
int main(void)
{
    int data[MAX], n = 0;
    int choice, value, position, i, found;
    do {
        printf("\n--- ARRAY MENU ---\n");
        printf("1. Insert\n2. Delete\n3. Display\n4. Search\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            if (n == MAX) {
                printf("Array is full\n");
                break;
            }
            printf("Enter value: ");
            scanf("%d", &value);
            printf("Enter position: ");
            scanf("%d", &position);
            if (position < 1 || position > n + 1) {
                printf("Invalid position\n");
                break;
            }
            for (i = n; i >= position; i--)
                data[i] = data[i - 1];
            data[position - 1] = value;
            n++;
            printf("Insertion completed\n");
            break;
        case 2:
            if (n == 0) {
                printf("Array is empty\n");
                break;
            }
            printf("Enter position to delete: ");
            scanf("%d", &position);
            if (position < 1 || position > n) {
                printf("Invalid position\n");
                break;
            }
            value = data[position - 1];
            for (i = position - 1; i < n - 1; i++)
                data[i] = data[i + 1];
            n--;
            printf("Deleted value: %d\n", value);
            break;
        case 3:
            if (n == 0) {
                printf("Array is empty\n");
                break;
            }
            printf("Array elements: ");
            for (i = 0; i < n; i++)
                printf("%d ", data[i]);
            printf("\n");
            break;
        case 4:
            printf("Enter value to search: ");
                scanf("%d", &value);
                found = 0;
                for (i = 0; i < n; i++) {
                    if (data[i] == value) {
                        printf("Element found at position %d\n", i + 1);
                        found = 1;
                        break;
                    }
                }
                if (!found)
                    printf("Element not found\n");
                break;
            case 5:
                printf("Exiting array menu\n");
                break;
            default:
                printf("Invalid choice\n");
            }
        } while (choice != 5);
        return 0;
    }