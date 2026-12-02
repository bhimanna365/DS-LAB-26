# Program 6 – Circular Singly Linked List Using a Header Node

## Original question

Develop a menu-driven program to implement a **Circular Singly Linked List** with various operations. Use a **header node** to simplify complex operations.

Required operations:
1. Insertion and deletion at front/rear
2. Insertion and deletion at a specified position
3. Delete by key
4. Search by key
5. Create an ordered list
6. Reverse a list
7. Create a copy of the list

The menu also provides display and exit options.

## 1. What is a circular singly linked list?

A singly linked list stores data in nodes. Each node contains:
- `data`: the value.
- `next`: the address of the next node.

In a normal singly linked list, the last node points to `NULL`. In a **circular** singly linked list, the last node points back to the header node.

### Header node

The header is a special node that does not store a list element. It acts as the starting reference.

For an empty list:

`HEADER -> HEADER`

For a list containing `10, 20, 30`:

`HEADER -> 10 -> 20 -> 30 -> HEADER`

This circular connection makes it possible to identify the end by checking `p->next == header`, rather than checking for `NULL`.

## 2. Important concepts used

| Concept | Meaning in this program |
|---|---|
| `struct node` | Defines one linked-list node |
| `malloc()` | Dynamically creates a node |
| `free()` | Releases a deleted node |
| `header` | Special node marking the start/end of the circular list |
| `header->next` | Points to the first data node, or to header if empty |
| `p->next == header` | Detects the end of the data nodes |
| 1-based position | First data node is at position 1 |

## 3. Operation logic and algorithms

### A. Insert at front
1. Allocate a new node.
2. Store the value in its `data`.
3. Make its `next` point to the current first node.
4. Make `header->next` point to the new node.

### B. Insert at rear
1. Allocate a new node.
2. Start at the header and move until `p->next == header`.
3. Link the last node to the new node.
4. Link the new node back to the header.

### C. Delete at front
1. If `header->next == header`, the list is empty.
2. Otherwise, store the first node in a temporary pointer.
3. Make the header point to the second node.
4. Print and free the removed node.

### D. Delete at rear
1. If the list is empty, display a message.
2. Traverse while keeping both the current node and its previous node.
3. Make the previous node point to the header.
4. Free the last node.

### E. Insert at a specified position
1. Positions start from 1.
2. Start traversal at the header.
3. Move to the node immediately before the required position.
4. If the position is invalid, stop.
5. Allocate a node and adjust the two links.

### F. Delete at a specified position
1. Reject positions less than 1 and an empty list.
2. Traverse to the node immediately before the requested position.
3. If no node exists at that position, report an invalid position.
4. Bypass the target node and free it.

### G. Delete by key
1. Start at the header.
2. Search for a node whose data matches the key.
3. Keep the previous node.
4. Bypass and free the first matching node.
5. If no match exists, print `Key not found`.

### H. Search by key
1. Start from the first data node.
2. Compare each node's data with the key.
3. If matched, print its 1-based position.
4. Stop at the header if the key is not found.

### I. Create an ordered list
1. For each entered value, start from the header.
2. Move while the next node's value is smaller than the new value.
3. Insert the new node at that location.
4. The resulting list is in ascending order.

This operation inserts each entered value in sorted position; it does not require the values to be entered in sorted order.

### J. Reverse the list
The program uses three references:
- `prev`: previous node
- `curr`: current node
- `nextNode`: saves the next node before changing the link

For each node, reverse its `next` link. The first data node is finally linked back to the header, and the header points to the old last node.

### K. Copy the list
1. Allocate a separate copy header.
2. Traverse the original list.
3. Allocate and append a new node for every original node.
4. Display the copied list.
5. Free the copied nodes and copy header.

The copy is independent: its nodes are separately allocated. The original list is not changed.

## 4. Dry run examples

### Example 1: Front and rear insertion

Start:

`HEADER -> HEADER`

Insert 20 at front:

`HEADER -> 20 -> HEADER`

Insert 10 at front:

`HEADER -> 10 -> 20 -> HEADER`

Insert 30 at rear:

`HEADER -> 10 -> 20 -> 30 -> HEADER`

### Example 2: Insert at position 2

Current list:

`HEADER -> 10 -> 20 -> 30 -> HEADER`

Insert 15 at position 2. The program stops at the node before position 2 (node 10), then changes links:

Before:
`10 -> 20`

After:
`10 -> 15 -> 20`

Result:

`HEADER -> 10 -> 15 -> 20 -> 30 -> HEADER`

### Example 3: Delete by key

Current list:

`HEADER -> 10 -> 15 -> 20 -> 30 -> HEADER`

Delete key 20:
- Find node 20.
- Make node 15 point to node 30.
- Free node 20.

Result:

`HEADER -> 10 -> 15 -> 30 -> HEADER`

### Example 4: Reverse

Before:

`HEADER -> 10 -> 20 -> 30 -> HEADER`

After reversing links:

`HEADER -> 30 -> 20 -> 10 -> HEADER`

## 5. Sample interaction

```text
--- CIRCULAR SINGLY LINKED LIST ---
1. Insert at front
2. Insert at rear
3. Delete at front
4. Delete at rear
5. Insert at position
6. Delete at position
7. Delete by key
8. Search by key
9. Create ordered list
10. Reverse list
11. Copy list
12. Display list
0. Exit
Enter choice: 1
Enter data: 20

Enter choice: 2
Enter data: 30

Enter choice: 1
Enter data: 10

Enter choice: 12
List: 10 -> 20 -> 30 -> HEADER

Enter choice: 8
Enter key: 20
Key found at position 2

Enter choice: 10
List reversed

Enter choice: 12
List: 30 -> 20 -> 10 -> HEADER

Enter choice: 11
Copied list: 30 -> 20 -> 10 -> HEADER

Enter choice: 0
Exiting...
```

## 6. Compile and run

Save the source file as `6_circular_singly_linked_list.c`.

### GCC (C11)

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic 6_circular_singly_linked_list.c -o circular_list
```

Run on Linux/macOS:

```bash
./circular_list
```

Run on Windows:

```bash
circular_list.exe
```

## 7. Time complexity

Let `n` be the number of data nodes.

| Operation | Time complexity |
|---|---:|
| Insert at front | O(1) |
| Insert at rear | O(n) |
| Delete at front | O(1) |
| Delete at rear | O(n) |
| Insert at position | O(n) |
| Delete at position | O(n) |
| Search by key | O(n) |
| Delete by key | O(n) |
| Ordered insertion | O(n) per inserted value |
| Reverse | O(n) |
| Copy | O(n) |
| Display | O(n) |

## 8. Five viva questions with answers

**1. What is a circular singly linked list?**  
It is a linked list in which the last node points back to the first reference node instead of pointing to `NULL`.

**2. What is the purpose of the header node?**  
The header is a special starting node. It simplifies insertion, deletion, and empty-list checks because the list always has a header.

**3. How do you identify the end of this circular list?**  
By checking whether the next pointer is equal to the header: `p->next == header`.

**4. What is the advantage of dynamic memory allocation in a linked list?**  
Nodes are created when required, so the list can grow or shrink during program execution without a fixed array capacity.

**5. What is the time complexity of reversing this list?**  
`O(n)`, because the program visits each data node once and reverses its link.

## 9. Notes and implementation details

- The list uses a circular header node. The header is not counted as a data element.
- Positions are 1-based.
- Search reports the first matching position.
- Delete by key removes the first occurrence of the key.
- Ordered insertion maintains ascending order, including when duplicate values are inserted.
- Reverse also works for an empty list and a one-node list.
- The copy operation creates separate nodes, displays them, and then frees the temporary copy.
- Allocation failures are checked before a newly allocated node is used.
- Input is expected to be integer-based. If a non-integer is entered, the program reports invalid input and exits the menu loop.
- The program was kept faithful to the question and supplied implementation, with added allocation/input checks and a simplified, verified circular reverse operation.

## 10. Complete source code

The following source is identical to `6_circular_singly_linked_list.c`.

```c
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *header;

/* Create the header node and make the list circular. */
int initialize(void) {
    header = malloc(sizeof *header);
    if (header == NULL) {
        printf("Memory allocation failed\n");
        return 0;
    }
    header->next = header;
    return 1;
}

/* Insert at the rear. */
void insertRear(int x) {
    struct node *p = header;
    struct node *n = malloc(sizeof *n);

    if (n == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    n->data = x;
    while (p->next != header)
        p = p->next;

    p->next = n;
    n->next = header;
}

/* Insert at the front. */
void insertFront(int x) {
    struct node *n = malloc(sizeof *n);

    if (n == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    n->data = x;
    n->next = header->next;
    header->next = n;
}

/* Delete the first data node. */
void deleteFront(void) {
    struct node *p;

    if (header->next == header) {
        printf("List is empty\n");
        return;
    }

    p = header->next;
    header->next = p->next;
    printf("Deleted: %d\n", p->data);
    free(p);
}

/* Delete the last data node. */
void deleteRear(void) {
    struct node *p = header;
    struct node *q = NULL;

    if (header->next == header) {
        printf("List is empty\n");
        return;
    }

    while (p->next != header) {
        q = p;
        p = p->next;
    }

    q->next = header;
    printf("Deleted: %d\n", p->data);
    free(p);
}

/* Insert at a 1-based position. Position 1 means the first data node. */
void insertPosition(int x, int pos) {
    struct node *p = header;
    struct node *n;
    int i;

    if (pos < 1) {
        printf("Invalid position\n");
        return;
    }

    for (i = 1; i < pos && p->next != header; i++)
        p = p->next;

    if (i != pos) {
        printf("Invalid position\n");
        return;
    }

    n = malloc(sizeof *n);
    if (n == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    n->data = x;
    n->next = p->next;
    p->next = n;
}

/* Delete the node at a 1-based position. */
void deletePosition(int pos) {
    struct node *p = header;
    struct node *q;
    int i;

    if (pos < 1 || header->next == header) {
        printf("Invalid position or empty list\n");
        return;
    }

    for (i = 1; i < pos && p->next != header; i++)
        p = p->next;

    if (p->next == header) {
        printf("Invalid position\n");
        return;
    }

    q = p->next;
    p->next = q->next;
    printf("Deleted: %d\n", q->data);
    free(q);
}

/* Search for the first occurrence of a key. */
void search(int key) {
    struct node *p = header->next;
    int pos = 1;

    while (p != header) {
        if (p->data == key) {
            printf("Key found at position %d\n", pos);
            return;
        }
        p = p->next;
        pos++;
    }

    printf("Key not found\n");
}

/* Delete the first occurrence of a key. */
void deleteKey(int key) {
    struct node *p = header;
    struct node *q;

    while (p->next != header && p->next->data != key)
        p = p->next;

    if (p->next == header) {
        printf("Key not found\n");
        return;
    }

    q = p->next;
    p->next = q->next;
    free(q);
    printf("Key deleted successfully\n");
}

/* Insert while maintaining ascending order. */
void orderedInsert(int x) {
    struct node *p = header;
    struct node *n = malloc(sizeof *n);

    if (n == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    n->data = x;
    while (p->next != header && p->next->data < x)
        p = p->next;

    n->next = p->next;
    p->next = n;
}

/* Reverse the links while preserving the circular header link. */
void reverseList(void) {
    struct node *prev = header;
    struct node *curr = header->next;

    while (curr != header) {
        struct node *nextNode = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nextNode;
    }

    header->next = prev;
    printf("List reversed\n");
}

/* Display all data nodes, followed by the header marker. */
void display(void) {
    struct node *p = header->next;

    if (p == header) {
        printf("List is empty\n");
        return;
    }

    printf("List: ");
    while (p != header) {
        printf("%d -> ", p->data);
        p = p->next;
    }
    printf("HEADER\n");
}

/* Create, display, and then free an independent copy of the list. */
void copyList(void) {
    struct node *p = header->next;
    struct node *copyHeader = malloc(sizeof *copyHeader);
    struct node *tail;
    struct node *n;

    if (copyHeader == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    copyHeader->next = copyHeader;
    tail = copyHeader;

    while (p != header) {
        n = malloc(sizeof *n);
        if (n == NULL) {
            printf("Memory allocation failed while copying\n");
            while (copyHeader->next != copyHeader) {
                struct node *temp = copyHeader->next;
                copyHeader->next = temp->next;
                free(temp);
            }
            free(copyHeader);
            return;
        }

        n->data = p->data;
        n->next = copyHeader;
        tail->next = n;
        tail = n;
        p = p->next;
    }

    printf("Copied list: ");
    p = copyHeader->next;
    if (p == copyHeader) {
        printf("HEADER\n");
    } else {
        while (p != copyHeader) {
            printf("%d -> ", p->data);
            p = p->next;
        }
        printf("HEADER\n");
    }

    while (copyHeader->next != copyHeader) {
        p = copyHeader->next;
        copyHeader->next = p->next;
        free(p);
    }
    free(copyHeader);
}

/* Read one integer and report invalid input. */
int readInt(int *value) {
    if (scanf("%d", value) != 1) {
        printf("Invalid input. Please enter an integer.\n");
        return 0;
    }
    return 1;
}

/* Release every data node and the header node. */
void destroyList(void) {
    while (header->next != header) {
        struct node *p = header->next;
        header->next = p->next;
        free(p);
    }
    free(header);
}

int main(void) {
    int choice, x, pos, key;

    if (!initialize())
        return EXIT_FAILURE;

    do {
        printf("\n--- CIRCULAR SINGLY LINKED LIST ---\n");
        printf("1. Insert at front\n");
        printf("2. Insert at rear\n");
        printf("3. Delete at front\n");
        printf("4. Delete at rear\n");
        printf("5. Insert at position\n");
        printf("6. Delete at position\n");
        printf("7. Delete by key\n");
        printf("8. Search by key\n");
        printf("9. Create ordered list\n");
        printf("10. Reverse list\n");
        printf("11. Copy list\n");
        printf("12. Display list\n");
        printf("0. Exit\n");
        printf("Enter choice: ");

        if (!readInt(&choice))
            break;

        switch (choice) {
            case 1:
                printf("Enter data: ");
                if (readInt(&x))
                    insertFront(x);
                break;

            case 2:
                printf("Enter data: ");
                if (readInt(&x))
                    insertRear(x);
                break;

            case 3:
                deleteFront();
                break;

            case 4:
                deleteRear();
                break;

            case 5:
                printf("Enter data and position: ");
                if (readInt(&x) && readInt(&pos))
                    insertPosition(x, pos);
                break;

            case 6:
                printf("Enter position: ");
                if (readInt(&pos))
                    deletePosition(pos);
                break;

            case 7:
                printf("Enter key: ");
                if (readInt(&key))
                    deleteKey(key);
                break;

            case 8:
                printf("Enter key: ");
                if (readInt(&key))
                    search(key);
                break;

            case 9: {
                int n, i;
                printf("Number of elements: ");
                if (!readInt(&n))
                    break;
                if (n < 0) {
                    printf("Number of elements cannot be negative\n");
                    break;
                }

                for (i = 0; i < n; i++) {
                    printf("Enter element: ");
                    if (!readInt(&x))
                        break;
                    orderedInsert(x);
                }
                break;
            }

            case 10:
                reverseList();
                break;

            case 11:
                copyList();
                break;

            case 12:
                display();
                break;

            case 0:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice\n");
        }
    } while (choice != 0);

    destroyList();
    return 0;
}
```
