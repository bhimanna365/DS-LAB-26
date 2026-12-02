# Program 7 – Circular Doubly Linked List (CDLL) with Header Node

## Original question

Develop a menu-driven C program to implement a **Circular Doubly Linked List (CDLL) with a header node** and perform these operations:

1. Insertion at the front and rear.
2. Deletion at the front and rear.
3. Insertion at a specified position.
4. Deletion at a specified position.
5. Deletion by key.
6. Searching by key.
7. Creating an ordered list (ascending order).
8. Reversing the list.
9. Creating a copy of the list.
10. Displaying the list.

## 1. Understand the data structure

A doubly linked-list node stores three things:

- `data`: the value.
- `prev`: address of the previous node.
- `next`: address of the next node.

A **circular doubly linked list** connects the last node back to the header and the first node back to the header.

Empty list:

`HEAD <-> HEAD`

List containing 10, 20, 30:

`HEAD <-> 10 <-> 20 <-> 30 <-> HEAD`

The header is a special node. It does not represent a user data value. It makes the list structure consistent, including when the list is empty.

## 2. Important pointer relationships

For every data node:
- `node->next->prev == node`
- `node->prev->next == node`

For the complete list:
- `head->next` points to the first data node, or to `head` if empty.
- `head->prev` points to the last data node, or to `head` if empty.
- The first data node's `prev` points to `head`.
- The last data node's `next` points to `head`.

## 3. Operation algorithms

### A. Insert at front
1. Create a new node.
2. Set `newnode->next` to the current first node.
3. Set `newnode->prev` to the header.
4. Update the old first node's `prev`.
5. Update `head->next`.

### B. Insert at rear
1. Create a new node.
2. Set its `prev` to the current last node.
3. Set its `next` to the header.
4. Update the old last node's `next`.
5. Update `head->prev`.

### C. Delete from front
1. If `head->next == head`, the list is empty.
2. Store the first node in a temporary pointer.
3. Make the header point to the second node.
4. Set the second node's `prev` to the header.
5. Free the removed node.

### D. Delete from rear
1. If `head->prev == head`, the list is empty.
2. Store the last node in a temporary pointer.
3. Move `head->prev` to the previous node.
4. Set the new last node's `next` to the header.
5. Free the removed node.

### E. Insert at a specified position
1. Positions are 1-based.
2. Traverse from the first data node to the requested position.
3. If the position is outside the valid range, report it.
4. Insert the new node before the node currently at that position.
5. Update both `prev` and `next` links of the surrounding nodes.

Insertion at position `length + 1` appends the node at the rear.

### F. Delete at a specified position
1. Reject an empty list or a position less than 1.
2. Traverse to the requested node.
3. If the header is reached first, the position is invalid.
4. Connect the target node's previous and next nodes to each other.
5. Free the target node.

### G. Delete by key
1. Traverse from the first data node.
2. Stop at the first node whose data equals the key.
3. If the header is reached, the key is not present.
4. Otherwise, connect its previous and next nodes.
5. Free the matching node.

### H. Search by key
1. Start at the first data node with position 1.
2. Compare each node's data with the key.
3. If matched, print the position.
4. If traversal reaches the header, report not found.

### I. Create an ordered list
1. Delete the current data nodes.
2. Read the number of new values.
3. For each value, traverse until the first node with a value greater than or equal to it.
4. Insert the new node before that node.
5. The resulting list is in ascending order.

### J. Reverse the list
The program visits every node, including the header, and swaps its `next` and `prev` pointers. It saves the original `next` pointer before swapping so it can move to the next node in the original traversal direction.

### K. Create a copy
1. Allocate a new header node.
2. Traverse the original list.
3. Create a new node for each original data value.
4. Link each new node into the copied circular doubly linked list.
5. Display the copy.
6. Free the copied list after displaying it.

The copied nodes are independent allocations. Modifying the original list does not modify the copied nodes.

## 4. Dry runs

### Example 1: Insert at front and rear

Start with an empty list:

`HEAD <-> HEAD`

Insert 20 at front:

`HEAD <-> 20 <-> HEAD`

Insert 30 at rear:

`HEAD <-> 20 <-> 30 <-> HEAD`

Insert 10 at front:

`HEAD <-> 10 <-> 20 <-> 30 <-> HEAD`

### Example 2: Insert 15 at position 2

Before:

`HEAD <-> 10 <-> 20 <-> 30 <-> HEAD`

The node currently at position 2 is 20. The new node 15 is linked before it.

After:

`HEAD <-> 10 <-> 15 <-> 20 <-> 30 <-> HEAD`

Both directions are updated:
- `10.next = 15` and `15.prev = 10`
- `15.next = 20` and `20.prev = 15`

### Example 3: Delete the key 20

Before:

`HEAD <-> 10 <-> 15 <-> 20 <-> 30 <-> HEAD`

The previous node (15) is linked directly to the next node (30), in both directions.

After:

`HEAD <-> 10 <-> 15 <-> 30 <-> HEAD`

### Example 4: Reverse the list

Before:

`HEAD <-> 10 <-> 20 <-> 30 <-> HEAD`

After:

`HEAD <-> 30 <-> 20 <-> 10 <-> HEAD`

## 5. Sample interaction

```text
----- CIRCULAR DOUBLY LINKED LIST -----
1. Insert at Front
2. Insert at Rear
3. Delete from Front
4. Delete from Rear
5. Insert at Specified Position
6. Delete at Specified Position
7. Delete by Key
8. Search by Key
9. Create an Ordered List
10. Reverse the List
11. Create a Copy of the List
12. Display the List
13. Exit

Enter your choice: 1
Enter value: 20
Node inserted at front

Enter your choice: 2
Enter value: 30
Node inserted at rear

Enter your choice: 1
Enter value: 10
Node inserted at front

Enter your choice: 12
HEAD <-> 10 <-> 20 <-> 30 <-> HEAD

Enter your choice: 8
Enter key to search: 20
Key found at position 2

Enter your choice: 10
List reversed successfully

Enter your choice: 12
HEAD <-> 30 <-> 20 <-> 10 <-> HEAD

Enter your choice: 11
Copied List:
HEAD <-> 30 <-> 20 <-> 10 <-> HEAD

Enter your choice: 13
Exiting program...
```

## 6. Compile and run

Compile using GCC with C11 and warning checks:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic 7_circular_doubly_linked_list.c -o cdll
```

Run on Linux/macOS:

```bash
./cdll
```

Run on Windows:

```bash
cdll.exe
```

## 7. Time complexity

Let `n` be the number of data nodes.

| Operation | Time complexity |
|---|---:|
| Insert at front | O(1) |
| Insert at rear | O(1) |
| Delete at front | O(1) |
| Delete at rear | O(1) |
| Insert at position | O(n) |
| Delete at position | O(n) |
| Delete by key | O(n) |
| Search by key | O(n) |
| Ordered insertion | O(n) per value |
| Reverse | O(n) |
| Copy | O(n) |
| Display | O(n) |

## 8. Five viva questions with answers

**1. What is a circular doubly linked list?**  
It is a linked list in which each node has `prev` and `next` links, and the first and last nodes connect back to the header, forming a circle in both directions.

**2. What is the purpose of a header node?**  
It is a special node that provides a fixed starting reference and simplifies insertion, deletion, and empty-list handling.

**3. What is the difference between a singly and doubly linked list?**  
A singly linked list has only a `next` pointer. A doubly linked list has both `next` and `prev`, so traversal can move in both directions.

**4. How is a circular doubly linked list reversed?**  
Swap the `next` and `prev` pointers of every node, including the header node.

**5. Why is dynamic memory allocation used?**  
It allows nodes to be created and released as required while the program runs, so the list can grow or shrink dynamically.

## 9. Notes and implementation details

- The implementation uses a circular doubly linked list with a header node, as requested.
- The header node is not counted as a data element.
- Positions are 1-based.
- Delete by key and search by key use the first matching occurrence.
- Creating an ordered list clears the previous list and builds a new ascending list.
- Duplicate values are allowed in the ordered list.
- The copy operation creates a separate list, displays it, and frees it.
- Memory allocation is checked before newly allocated nodes are used.
- Integer input is expected. A non-integer input is reported as invalid.
- The supplied program's operation set and menu numbering are preserved. Input and allocation checks have been added for safer execution.

## 10. Complete source code

The following code is identical to `7_circular_doubly_linked_list.c`.

```c
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *prev;
    struct node *next;
};

struct node *head;

/* Create the circular doubly linked list's header node. */
int createHeader(void) {
    head = malloc(sizeof *head);
    if (head == NULL) {
        printf("Memory allocation failed\n");
        return 0;
    }
    head->next = head;
    head->prev = head;
    return 1;
}

/* Allocate and initialize one data node. */
struct node *createNode(int value) {
    struct node *newnode = malloc(sizeof *newnode);
    if (newnode == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    newnode->data = value;
    newnode->next = NULL;
    newnode->prev = NULL;
    return newnode;
}

/* Insert a node immediately after the header. */
void insertFront(int value) {
    struct node *newnode = createNode(value);
    if (newnode == NULL)
        return;

    newnode->next = head->next;
    newnode->prev = head;
    head->next->prev = newnode;
    head->next = newnode;
    printf("Node inserted at front\n");
}

/* Insert a node immediately before the header. */
void insertRear(int value) {
    struct node *newnode = createNode(value);
    if (newnode == NULL)
        return;

    newnode->prev = head->prev;
    newnode->next = head;
    head->prev->next = newnode;
    head->prev = newnode;
    printf("Node inserted at rear\n");
}

/* Delete the first data node. */
void deleteFront(void) {
    struct node *temp;

    if (head->next == head) {
        printf("List is empty\n");
        return;
    }

    temp = head->next;
    head->next = temp->next;
    temp->next->prev = head;
    printf("First node deleted: %d\n", temp->data);
    free(temp);
}

/* Delete the last data node. */
void deleteRear(void) {
    struct node *temp;

    if (head->prev == head) {
        printf("List is empty\n");
        return;
    }

    temp = head->prev;
    head->prev = temp->prev;
    temp->prev->next = head;
    printf("Last node deleted: %d\n", temp->data);
    free(temp);
}

/* Insert at a 1-based position. Position 1 is the first data node. */
void insertPosition(int value, int pos) {
    struct node *temp = head->next;
    struct node *newnode;
    int i;

    if (pos < 1) {
        printf("Invalid position\n");
        return;
    }

    for (i = 1; i < pos && temp != head; i++)
        temp = temp->next;

    if (i != pos) {
        printf("Invalid position\n");
        return;
    }

    newnode = createNode(value);
    if (newnode == NULL)
        return;

    newnode->next = temp;
    newnode->prev = temp->prev;
    temp->prev->next = newnode;
    temp->prev = newnode;
    printf("Node inserted at position %d\n", pos);
}

/* Delete the node at a 1-based position. */
void deletePosition(int pos) {
    struct node *temp;
    int i;

    if (pos < 1 || head->next == head) {
        printf("Invalid position or empty list\n");
        return;
    }

    temp = head->next;
    for (i = 1; i < pos && temp != head; i++)
        temp = temp->next;

    if (temp == head) {
        printf("Invalid position\n");
        return;
    }

    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;
    printf("Node deleted from position %d: %d\n", pos, temp->data);
    free(temp);
}

/* Delete the first node containing the requested key. */
void deleteKey(int key) {
    struct node *temp = head->next;

    while (temp != head && temp->data != key)
        temp = temp->next;

    if (temp == head) {
        printf("Key not found\n");
        return;
    }

    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;
    free(temp);
    printf("Node with key %d deleted\n", key);
}

/* Search for the first occurrence of a key. */
void searchKey(int key) {
    struct node *temp = head->next;
    int pos = 1;

    while (temp != head) {
        if (temp->data == key) {
            printf("Key found at position %d\n", pos);
            return;
        }
        temp = temp->next;
        pos++;
    }

    printf("Key not found\n");
}

/* Insert a value at its ascending-order position. */
void orderedInsert(int value) {
    struct node *temp = head->next;
    struct node *newnode = createNode(value);

    if (newnode == NULL)
        return;

    while (temp != head && temp->data < value)
        temp = temp->next;

    newnode->next = temp;
    newnode->prev = temp->prev;
    temp->prev->next = newnode;
    temp->prev = newnode;
}

/* Remove all existing data nodes, then build a new ascending list. */
void createOrderedList(void) {
    int n, value, i;
    struct node *temp;

    while (head->next != head) {
        temp = head->next;
        head->next = temp->next;
        temp->next->prev = head;
        free(temp);
    }

    printf("Enter number of nodes: ");
    if (scanf("%d", &n) != 1) {
        printf("Invalid input\n");
        return;
    }
    if (n < 0) {
        printf("Number of nodes cannot be negative\n");
        return;
    }

    printf("Enter the elements:\n");
    for (i = 0; i < n; i++) {
        if (scanf("%d", &value) != 1) {
            printf("Invalid input\n");
            return;
        }
        orderedInsert(value);
    }
    printf("Ordered list created successfully\n");
}

/* Reverse the list by swapping next and prev for every node, including head. */
void reverseList(void) {
    struct node *current = head;

    do {
        struct node *temp = current->next;
        current->next = current->prev;
        current->prev = temp;
        current = temp;
    } while (current != head);

    printf("List reversed successfully\n");
}

/* Display a list using the supplied header pointer. */
void display(struct node *h) {
    struct node *temp;

    if (h == NULL || h->next == h) {
        printf("List is empty\n");
        return;
    }

    temp = h->next;
    printf("HEAD <-> ");
    while (temp != h) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("HEAD\n");
}

/* Create and return a fully independent copy of the list. */
struct node *copyList(void) {
    struct node *copyHead = malloc(sizeof *copyHead);
    struct node *temp;
    struct node *newnode;

    if (copyHead == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }

    copyHead->next = copyHead;
    copyHead->prev = copyHead;
    temp = head->next;

    while (temp != head) {
        newnode = createNode(temp->data);
        if (newnode == NULL) {
            while (copyHead->next != copyHead) {
                struct node *toDelete = copyHead->next;
                copyHead->next = toDelete->next;
                free(toDelete);
            }
            free(copyHead);
            return NULL;
        }

        newnode->prev = copyHead->prev;
        newnode->next = copyHead;
        copyHead->prev->next = newnode;
        copyHead->prev = newnode;
        temp = temp->next;
    }

    return copyHead;
}

/* Free every data node and its header. */
void freeList(struct node *h) {
    struct node *temp = h->next;

    while (temp != h) {
        struct node *nextnode = temp->next;
        free(temp);
        temp = nextnode;
    }
    free(h);
}

/* Read an integer safely. */
int readInt(int *value) {
    if (scanf("%d", value) != 1) {
        printf("Invalid input. Please enter an integer.\n");
        return 0;
    }
    return 1;
}

int main(void) {
    int choice, value, pos, key;

    if (!createHeader())
        return EXIT_FAILURE;

    while (1) {
        printf("\n----- CIRCULAR DOUBLY LINKED LIST -----\n");
        printf("1. Insert at Front\n");
        printf("2. Insert at Rear\n");
        printf("3. Delete from Front\n");
        printf("4. Delete from Rear\n");
        printf("5. Insert at Specified Position\n");
        printf("6. Delete at Specified Position\n");
        printf("7. Delete by Key\n");
        printf("8. Search by Key\n");
        printf("9. Create an Ordered List\n");
        printf("10. Reverse the List\n");
        printf("11. Create a Copy of the List\n");
        printf("12. Display the List\n");
        printf("13. Exit\n");
        printf("\nEnter your choice: ");

        if (!readInt(&choice))
            break;

        switch (choice) {
            case 1:
                printf("Enter value: ");
                if (readInt(&value))
                    insertFront(value);
                break;
            case 2:
                printf("Enter value: ");
                if (readInt(&value))
                    insertRear(value);
                break;
            case 3:
                deleteFront();
                break;
            case 4:
                deleteRear();
                break;
            case 5:
                printf("Enter value and position: ");
                if (readInt(&value) && readInt(&pos))
                    insertPosition(value, pos);
                break;
            case 6:
                printf("Enter position: ");
                if (readInt(&pos))
                    deletePosition(pos);
                break;
            case 7:
                printf("Enter key to delete: ");
                if (readInt(&key))
                    deleteKey(key);
                break;
            case 8:
                printf("Enter key to search: ");
                if (readInt(&key))
                    searchKey(key);
                break;
            case 9:
                createOrderedList();
                break;
            case 10:
                reverseList();
                break;
            case 11: {
                struct node *copyHead = copyList();
                if (copyHead != NULL) {
                    printf("Copied List:\n");
                    display(copyHead);
                    freeList(copyHead);
                }
                break;
            }
            case 12:
                display(head);
                break;
            case 13:
                freeList(head);
                printf("Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }

    freeList(head);
    return 0;
}
```
