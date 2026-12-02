#include <stdio.h>
#include <stdlib.h>

// Structure declaration
struct node
{
    int data;
    struct node *left, *right;
};

// Create a new node
struct node *createNode(int item)
{
    struct node *newnode;

    newnode = malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("\nMemory allocation failed!");
        exit(EXIT_FAILURE);
    }

    newnode->data = item;
    newnode->left = NULL;
    newnode->right = NULL;

    return newnode;
}

// Insert a node into BST
struct node *insert(struct node *root, int item)
{
    if (root == NULL)
    {
        return createNode(item);
    }

    if (item < root->data)
    {
        root->left = insert(root->left, item);
    }
    else if (item > root->data)
    {
        root->right = insert(root->right, item);
    }
    else
    {
        printf("\nDuplicate elements are not allowed!");
    }

    return root;
}

// Inorder Traversal: Left, Root, Right
void inorder(struct node *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%d\t", root->data);
        inorder(root->right);
    }
}

// Preorder Traversal: Root, Left, Right
void preorder(struct node *root)
{
    if (root != NULL)
    {
        printf("%d\t", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

// Postorder Traversal: Left, Right, Root
void postorder(struct node *root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%d\t", root->data);
    }
}

// Release all dynamically allocated tree nodes
void freeTree(struct node *root)
{
    if (root != NULL)
    {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

// Main Function
int main(void)
{
    struct node *root = NULL;
    int ch, item;

    do
    {
        printf("\n\n----- BINARY SEARCH TREE -----");
        printf("\n1. Insert");
        printf("\n2. Inorder Traversal");
        printf("\n3. Preorder Traversal");
        printf("\n4. Postorder Traversal");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");

        if (scanf("%d", &ch) != 1)
        {
            printf("\nInvalid menu input.");
            freeTree(root);
            return EXIT_FAILURE;
        }

        switch (ch)
        {
            case 1:
                printf("\nEnter the element: ");
                if (scanf("%d", &item) != 1)
                {
                    printf("\nInvalid element input.");
                    freeTree(root);
                    return EXIT_FAILURE;
                }
                root = insert(root, item);
                break;

            case 2:
                if (root == NULL)
                {
                    printf("\nTree is Empty!");
                }
                else
                {
                    printf("\nInorder Traversal: ");
                    inorder(root);
                }
                break;

            case 3:
                if (root == NULL)
                {
                    printf("\nTree is Empty!");
                }
                else
                {
                    printf("\nPreorder Traversal: ");
                    preorder(root);
                }
                break;

            case 4:
                if (root == NULL)
                {
                    printf("\nTree is Empty!");
                }
                else
                {
                    printf("\nPostorder Traversal: ");
                    postorder(root);
                }
                break;

            case 5:
                printf("\nExiting...");
                break;

            default:
                printf("\nInvalid Choice!");
        }
    } while (ch != 5);

    freeTree(root);
    return 0;
}
