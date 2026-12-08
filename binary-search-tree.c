#include <stdio.h>
#include <stdlib.h>
struct TreeNode {
    int key;
    struct TreeNode *left, *right;
};
struct TreeNode *newNode(int key)
{
    struct TreeNode *p = malloc(sizeof(struct TreeNode));
    if (p == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    p->key = key;
    p->left = p->right = NULL;
    return p;
}
struct TreeNode *insert(struct TreeNode *root, int key)
{
    if (root == NULL)
        return newNode(key);
    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);
    else
        printf("Duplicate key %d ignored\n", key);
    return root;
}
struct TreeNode *minNode(struct TreeNode *root)
{
    while (root != NULL && root->left != NULL)
        root = root->left;
    return root;
}
struct TreeNode *maxNode(struct TreeNode *root)
{
    while (root != NULL && root->right != NULL)
        root = root->right;
    return root;
}
struct TreeNode *deleteKey(struct TreeNode *root, int key)
{
    struct TreeNode *temp;
    if (root == NULL) {
        printf("Key %d not found\n", key);
        return NULL;
    }
    if (key < root->key) {
        root->left = deleteKey(root->left, key);
    } else if (key > root->key) {
        root->right = deleteKey(root->right, key);
    } else if (root->left == NULL) {
        temp = root->right;
        free(root);
        return temp;
    } else if (root->right == NULL) {
        temp = root->left;
        free(root);
        return temp;
    } else {
        temp = minNode(root->right);       /* inorder successor */
        root->key = temp->key;
        root->right = deleteKey(root->right, temp->key);
    }
    return root;
}
int search(struct TreeNode *root, int key)
{
    while (root != NULL) {
        if (key == root->key)
            return 1;
        root = (key < root->key) ? root->left : root->right;
    }
    return 0;
}
void inorder(struct TreeNode *root)
{
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->key);
        inorder(root->right);
    }
}
void preorder(struct TreeNode *root)
{
    if (root != NULL) {
        printf("%d ", root->key);
        preorder(root->left);
        preorder(root->right);
    }
}
void postorder(struct TreeNode *root)
{
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->key);
    }
}
void freeTree(struct TreeNode *root)
{
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}
int main(void)
{
    struct TreeNode *root = NULL, *t;
    int choice, key;
    do {
        printf("\n--- BINARY SEARCH TREE MENU ---\n");
        printf("1. Insert\n2. Delete\n3. Search\n4. Inorder\n");
        printf("5. Preorder\n6. Postorder\n7. Minimum\n8. Maximum\n9. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
         switch (choice) {
        case 1:
            printf("Enter key: ");
            scanf("%d", &key);
            root = insert(root, key);
            break;
        case 2:
            printf("Enter key to delete: ");
            scanf("%d", &key);
            root = deleteKey(root, key);
            break;
        case 3:
            printf("Enter key to search: ");
            scanf("%d", &key);
            printf(search(root, key) ? "Key %d found\n" : "Key %d not found\n", key);
            break;
        case 4:
            printf("Inorder  : ");
            inorder(root);
            printf("\n");
            break;
        case 5:
            printf("Preorder : ");
            preorder(root);
            printf("\n");
            break;
        case 6:
            printf("Postorder: ");
            postorder(root);
            printf("\n");
            break;
        case 7:
            t = minNode(root);
            if (t) printf("Minimum: %d\n", t->key);
            else   printf("Tree is empty\n");
            break;
        case 8:
            t = maxNode(root);
            if (t) printf("Maximum: %d\n", t->key);
            else   printf("Tree is empty\n");
            break;
        case 9:
            printf("Exiting BST menu\n");
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice != 9);
    freeTree(root);
    return 0;
}