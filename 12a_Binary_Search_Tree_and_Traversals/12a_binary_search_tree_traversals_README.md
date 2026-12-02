# 12a – Binary Search Tree and Traversal Techniques

## Original question

**12(a):** Develop a menu-driven program to implement Binary Search Tree and traversal techniques.

## Source program

The complete executable C program is also available separately as `12a_binary_search_tree_traversals.c`.

## What the program does

This program creates a **Binary Search Tree (BST)** using dynamically allocated nodes. It provides a menu to:

1. Insert an element.
2. Display Inorder Traversal.
3. Display Preorder Traversal.
4. Display Postorder Traversal.
5. Exit.

Each node stores an integer and two pointers: `left` and `right`. Values smaller than a node are inserted into its left subtree; values greater than a node are inserted into its right subtree. Duplicate values are not inserted.

## Complete C code

```c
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
```

## Important concepts

| Term | Meaning |
|---|---|
| Binary Tree | A tree in which each node can have at most two children. |
| Binary Search Tree | A binary tree where left-subtree values are smaller and right-subtree values are greater than the node value. |
| Root | The first or topmost node of the tree. |
| Parent | A node that has one or more child nodes. |
| Leaf | A node with no children. |
| Left child | The node pointed to by `left`. |
| Right child | The node pointed to by `right`. |
| `NULL` | Indicates that a child pointer does not point to a node. |
| Traversal | Visiting every node of the tree in a specified order. |

## Algorithm

### 1. Create a new node
1. Allocate memory for one `struct node` using `malloc()`.
2. If allocation fails, display an error and stop.
3. Store the given value in `data`.
4. Set `left` and `right` to `NULL`.
5. Return the new node's address.

### 2. Insert an element
1. If the current root is `NULL`, create and return a new node.
2. If the new item is smaller than the current node's data, recursively insert it into the left subtree.
3. If the new item is greater, recursively insert it into the right subtree.
4. If equal, display the duplicate warning.
5. Return the current root pointer.

### 3. Inorder traversal
1. Traverse the left subtree.
2. Visit (print) the root node.
3. Traverse the right subtree.

**Order: Left → Root → Right**

### 4. Preorder traversal
1. Visit (print) the root node.
2. Traverse the left subtree.
3. Traverse the right subtree.

**Order: Root → Left → Right**

### 5. Postorder traversal
1. Traverse the left subtree.
2. Traverse the right subtree.
3. Visit (print) the root node.

**Order: Left → Right → Root**

## Example BST construction

Insert these values in order:

`50, 30, 70, 20, 40, 60, 80`

The resulting tree is:

```text
              50
            /    \
          30      70
         /  \    /  \
        20  40  60  80
```

### How insertion works

| Value | Comparison | Position |
|---:|---|---|
| 50 | Tree is empty | Becomes root |
| 30 | 30 < 50 | Left of 50 |
| 70 | 70 > 50 | Right of 50 |
| 20 | 20 < 50, then 20 < 30 | Left of 30 |
| 40 | 40 < 50, then 40 > 30 | Right of 30 |
| 60 | 60 > 50, then 60 < 70 | Left of 70 |
| 80 | 80 > 50, then 80 > 70 | Right of 70 |

## Traversal results

For the tree above:

| Traversal | Visiting order | Output |
|---|---|---|
| Inorder | Left, Root, Right | `20 30 40 50 60 70 80` |
| Preorder | Root, Left, Right | `50 30 20 40 70 60 80` |
| Postorder | Left, Right, Root | `20 40 30 60 80 70 50` |

**Important:** Inorder traversal of a BST prints the values in ascending order (when the BST follows the ordering rule used in this program).

## Sample output

```text
----- BINARY SEARCH TREE -----
1. Insert
2. Inorder Traversal
3. Preorder Traversal
4. Postorder Traversal
5. Exit
Enter your choice: 1
Enter the element: 50

----- BINARY SEARCH TREE -----
1. Insert
2. Inorder Traversal
3. Preorder Traversal
4. Postorder Traversal
5. Exit
Enter your choice: 1
Enter the element: 30

----- BINARY SEARCH TREE -----
1. Insert
2. Inorder Traversal
3. Preorder Traversal
4. Postorder Traversal
5. Exit
Enter your choice: 1
Enter the element: 70

----- BINARY SEARCH TREE -----
1. Insert
2. Inorder Traversal
3. Preorder Traversal
4. Postorder Traversal
5. Exit
Enter your choice: 2
Inorder Traversal: 30    50    70

----- BINARY SEARCH TREE -----
1. Insert
2. Inorder Traversal
3. Preorder Traversal
4. Postorder Traversal
5. Exit
Enter your choice: 5
Exiting...
```

## Compile and run

### GCC (Linux / macOS / Windows with MinGW)

```bash
gcc 12a_binary_search_tree_traversals.c -o bst
./bst
```

On Windows Command Prompt:

```bat
gcc 12a_binary_search_tree_traversals.c -o bst.exe
bst.exe
```

## Five viva questions with answers

**1. What is a Binary Search Tree?**  
A Binary Search Tree is a binary tree in which values smaller than a node are stored in its left subtree and values greater than the node are stored in its right subtree.

**2. What is the root node?**  
The root is the topmost node of a tree. In this program, `root` points to the first inserted node.

**3. What are the three tree traversal techniques used here?**  
Inorder (Left–Root–Right), Preorder (Root–Left–Right) and Postorder (Left–Right–Root).

**4. What is the special property of inorder traversal in a BST?**  
It visits the values in ascending sorted order, provided the BST follows the ordering rule used by the program.

**5. Why are pointers used in a Binary Search Tree?**  
Each node uses `left` and `right` pointers to connect to its child nodes. This allows the tree to grow dynamically as nodes are inserted.

## Notes and limitations

- The program stores integer values.
- Duplicate values are rejected with a message.
- Nodes are allocated dynamically using `malloc()`.
- The tree is not balanced automatically; its shape depends on insertion order.
- The program includes a `freeTree()` function to release all allocated nodes before normal exit.
- Input validation and cleanup on invalid input have been added while preserving the original menu, insertion rule and traversal techniques.
