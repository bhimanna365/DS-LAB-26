# Program 5 – Singly Linked List Operations

## Original question

**Program 5 – Singly Linked List:** The uploaded program implements a menu-driven singly linked list with these operations:

1. Insert Front
2. Insert Rear
3. Delete Front
4. Delete Rear
5. Insert at Specified Position
6. Delete at Specified Position
7. Delete by Key
8. Search by Key
9. Create / Insert into Ordered List (ascending)
10. Reverse List
11. Create a Copy of the List and Display It
12. Display Primary List
13. Exit

## Source program

The complete executable C program is also available separately as `5_singly_linked_list_operations.c`.

## What the program does

A singly linked list is a collection of nodes. Each node stores:
- `data` – the integer value.
- `next` – the address of the next node.

The `head` pointer stores the address of the first node. The last node points to `NULL`.

Nodes are created dynamically using `malloc()` and released using `free()` when deleted or when the program exits.

## Complete C code

```c
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

/* Create a new node */
struct Node *createNode(int data)
{
    struct Node *newNode = malloc(sizeof(struct Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

/* Display the linked list */
void displayList(const struct Node *head)
{
    if (head == NULL)
    {
        printf("List is empty.\n");
        return;
    }

    printf("List elements: ");
    while (head != NULL)
    {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

/* Insert at front */
struct Node *insertFront(struct Node *head, int data)
{
    struct Node *newNode = createNode(data);

    if (newNode == NULL)
        return head;

    newNode->next = head;
    return newNode;
}

/* Insert at rear */
struct Node *insertRear(struct Node *head, int data)
{
    struct Node *newNode = createNode(data);
    struct Node *temp;

    if (newNode == NULL)
        return head;

    if (head == NULL)
        return newNode;

    temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
    return head;
}

/* Delete at front */
struct Node *deleteFront(struct Node *head)
{
    struct Node *temp;

    if (head == NULL)
    {
        printf("List is empty. Deletion not possible.\n");
        return NULL;
    }

    temp = head;
    head = head->next;
    printf("Deleted element: %d\n", temp->data);
    free(temp);
    return head;
}

/* Delete at rear */
struct Node *deleteRear(struct Node *head)
{
    struct Node *temp;

    if (head == NULL)
    {
        printf("List is empty. Deletion not possible.\n");
        return NULL;
    }

    if (head->next == NULL)
    {
        printf("Deleted element: %d\n", head->data);
        free(head);
        return NULL;
    }

    temp = head;
    while (temp->next->next != NULL)
        temp = temp->next;

    printf("Deleted element: %d\n", temp->next->data);
    free(temp->next);
    temp->next = NULL;
    return head;
}

/* Insert at a specified 1-based position */
struct Node *insertAtPosition(struct Node *head, int data, int pos)
{
    struct Node *temp;
    struct Node *newNode;
    int i;

    if (pos < 1)
    {
        printf("Invalid position!\n");
        return head;
    }

    if (pos == 1)
        return insertFront(head, data);

    temp = head;
    for (i = 1; temp != NULL && i < pos - 1; i++)
        temp = temp->next;

    if (temp == NULL)
    {
        printf("Position out of bounds!\n");
        return head;
    }

    newNode = createNode(data);
    if (newNode == NULL)
        return head;

    newNode->next = temp->next;
    temp->next = newNode;
    return head;
}

/* Delete at a specified 1-based position */
struct Node *deleteAtPosition(struct Node *head, int pos)
{
    struct Node *temp;
    struct Node *toDelete;
    int i;

    if (head == NULL)
    {
        printf("List is empty. Deletion not possible.\n");
        return NULL;
    }

    if (pos < 1)
    {
        printf("Invalid position!\n");
        return head;
    }

    if (pos == 1)
        return deleteFront(head);

    temp = head;
    for (i = 1; temp != NULL && i < pos - 1; i++)
        temp = temp->next;

    if (temp == NULL || temp->next == NULL)
    {
        printf("Position out of bounds!\n");
        return head;
    }

    toDelete = temp->next;
    temp->next = toDelete->next;
    printf("Deleted element: %d\n", toDelete->data);
    free(toDelete);
    return head;
}

/* Delete the first node containing the key */
struct Node *deleteByKey(struct Node *head, int key)
{
    struct Node *temp;
    struct Node *toDelete;

    if (head == NULL)
    {
        printf("List is empty.\n");
        return NULL;
    }

    if (head->data == key)
        return deleteFront(head);

    temp = head;
    while (temp->next != NULL && temp->next->data != key)
        temp = temp->next;

    if (temp->next == NULL)
    {
        printf("Key %d not found in the list.\n", key);
        return head;
    }

    toDelete = temp->next;
    temp->next = toDelete->next;
    printf("Deleted element with key: %d\n", toDelete->data);
    free(toDelete);
    return head;
}

/* Search for a key */
void searchByKey(const struct Node *head, int key)
{
    int pos = 1;

    while (head != NULL)
    {
        if (head->data == key)
        {
            printf("Key %d found at position %d.\n", key, pos);
            return;
        }

        head = head->next;
        pos++;
    }

    printf("Key %d not found in the list.\n", key);
}

/* Insert in ascending order */
struct Node *insertOrdered(struct Node *head, int data)
{
    struct Node *newNode = createNode(data);
    struct Node *temp;

    if (newNode == NULL)
        return head;

    if (head == NULL || head->data >= data)
    {
        newNode->next = head;
        return newNode;
    }

    temp = head;
    while (temp->next != NULL && temp->next->data < data)
        temp = temp->next;

    newNode->next = temp->next;
    temp->next = newNode;
    return head;
}

/* Reverse the linked list */
struct Node *reverseList(struct Node *head)
{
    struct Node *prev = NULL;
    struct Node *current = head;
    struct Node *next = NULL;

    while (current != NULL)
    {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    printf("List reversed successfully.\n");
    return prev;
}

/* Free all nodes in a list */
void freeList(struct Node *head)
{
    while (head != NULL)
    {
        struct Node *temp = head;
        head = head->next;
        free(temp);
    }
}

/* Create an independent copy of the list */
struct Node *copyList(const struct Node *head)
{
    struct Node *newHead = NULL;
    struct Node *tail = NULL;

    while (head != NULL)
    {
        struct Node *newNode = createNode(head->data);

        if (newNode == NULL)
        {
            freeList(newHead);
            return NULL;
        }

        if (newHead == NULL)
            newHead = newNode;
        else
            tail->next = newNode;

        tail = newNode;
        head = head->next;
    }

    printf("Copy of the list created successfully.\n");
    return newHead;
}

int main(void)
{
    struct Node *head = NULL;
    struct Node *copiedHead = NULL;
    int choice, data, pos, key;

    while (1)
    {
        printf("\n================= MENU =================\n");
        printf("1. Insert Front\n");
        printf("2. Insert Rear\n");
        printf("3. Delete Front\n");
        printf("4. Delete Rear\n");
        printf("5. Insert at Specified Position\n");
        printf("6. Delete at Specified Position\n");
        printf("7. Delete by Key\n");
        printf("8. Search by Key\n");
        printf("9. Create / Insert into Ordered List\n");
        printf("10. Reverse List\n");
        printf("11. Create a Copy of the List and Display It\n");
        printf("12. Display Primary List\n");
        printf("13. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid menu input!\n");
            break;
        }

        switch (choice)
        {
            case 1:
                printf("Enter data to insert at front: ");
                if (scanf("%d", &data) != 1) goto input_error;
                head = insertFront(head, data);
                displayList(head);
                break;

            case 2:
                printf("Enter data to insert at rear: ");
                if (scanf("%d", &data) != 1) goto input_error;
                head = insertRear(head, data);
                displayList(head);
                break;

            case 3:
                head = deleteFront(head);
                displayList(head);
                break;

            case 4:
                head = deleteRear(head);
                displayList(head);
                break;

            case 5:
                printf("Enter data: ");
                if (scanf("%d", &data) != 1) goto input_error;
                printf("Enter position (1-indexed): ");
                if (scanf("%d", &pos) != 1) goto input_error;
                head = insertAtPosition(head, data, pos);
                displayList(head);
                break;

            case 6:
                printf("Enter position to delete (1-indexed): ");
                if (scanf("%d", &pos) != 1) goto input_error;
                head = deleteAtPosition(head, pos);
                displayList(head);
                break;

            case 7:
                printf("Enter key to delete: ");
                if (scanf("%d", &key) != 1) goto input_error;
                head = deleteByKey(head, key);
                displayList(head);
                break;

            case 8:
                printf("Enter key to search: ");
                if (scanf("%d", &key) != 1) goto input_error;
                searchByKey(head, key);
                break;

            case 9:
                printf("Enter data to insert in sorted order: ");
                if (scanf("%d", &data) != 1) goto input_error;
                head = insertOrdered(head, data);
                displayList(head);
                break;

            case 10:
                head = reverseList(head);
                displayList(head);
                break;

            case 11:
                freeList(copiedHead);
                copiedHead = copyList(head);
                printf("Copied ");
                displayList(copiedHead);
                break;

            case 12:
                displayList(head);
                break;

            case 13:
                printf("Exiting program.\n");
                freeList(head);
                freeList(copiedHead);
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

input_error:
    printf("Invalid input!\n");
    freeList(head);
    freeList(copiedHead);
    return EXIT_FAILURE;
}
```

## Important concepts

| Term | Meaning |
|---|---|
| Node | One element of a linked list, containing data and a link. |
| `head` | Pointer to the first node. |
| `next` | Pointer to the next node. |
| `NULL` | Indicates that there is no next node. |
| Dynamic allocation | Allocating each node at runtime using `malloc()`. |
| `free()` | Releases memory occupied by a node. |
| Traversal | Visiting nodes one by one by following `next` pointers. |
| Ordered list | A list whose values are maintained in ascending order by ordered insertion. |
| Copy | A separate list containing the same values but using newly allocated nodes. |

## Algorithms

### 1. Insert at front
1. Create a new node.
2. Set its `next` pointer to the current `head`.
3. Make the new node the `head`.

### 2. Insert at rear
1. Create a new node.
2. If the list is empty, make it the `head`.
3. Otherwise, traverse to the last node.
4. Set the last node's `next` to the new node.

### 3. Delete at front
1. Check whether the list is empty.
2. Store the current head in a temporary pointer.
3. Move `head` to `head->next`.
4. Free the old first node.

### 4. Delete at rear
1. Check whether the list is empty.
2. If there is only one node, free it and set `head = NULL`.
3. Otherwise, traverse to the second-last node.
4. Free the last node and set the second-last node's `next` to `NULL`.

### 5. Insert at a specified position
1. Positions start from 1.
2. If position is 1, use front insertion.
3. Otherwise, move to the node immediately before the required position.
4. Create a new node.
5. Link the new node to the next node.
6. Link the previous node to the new node.

### 6. Delete at a specified position
1. Check whether the list is empty and whether the position is valid.
2. If position is 1, use front deletion.
3. Otherwise, move to the node before the target.
4. Link the previous node to the target's next node.
5. Free the target node.

### 7. Delete by key
1. Check whether the list is empty.
2. If the head contains the key, delete the head.
3. Otherwise, find the node whose next node contains the key.
4. Bypass that node by changing the link.
5. Free the deleted node.
6. If no matching key exists, display a not-found message.

### 8. Search by key
1. Start from the head and set position to 1.
2. Compare each node's data with the key.
3. If equal, display its position and stop.
4. Otherwise, move to the next node and increment the position.
5. If the end is reached, display not found.

### 9. Insert in ascending order
1. Create a new node.
2. If the list is empty or the new value is smaller than or equal to the head value, insert at the front.
3. Otherwise, find the correct insertion point.
4. Link the new node between the previous and next nodes.

This operation creates or maintains ascending order when used on a list that is already sorted. It does not sort an arbitrary unsorted list automatically.

### 10. Reverse the list
Use three pointers:
- `prev` – previous node.
- `current` – node currently being processed.
- `next` – saves the next node before changing the link.

For each node:
1. Save `current->next` in `next`.
2. Point `current->next` to `prev`.
3. Move `prev` to `current`.
4. Move `current` to `next`.

When traversal finishes, `prev` is the new head.

### 11. Copy the list
1. Start with an empty new list.
2. Traverse the original list.
3. Create a newly allocated node for each original value.
4. Link each new node to the tail of the copied list.
5. Return the new head.

The copied list has independent nodes; changing or freeing one list does not change the other.

## Dry run 1 – Insert at front and rear

Start with an empty list.

| Operation | Pointer/link change | List |
|---|---|---|
| Insert front 20 | New node points to `NULL`; head points to it | `20 -> NULL` |
| Insert front 10 | New node points to old head (20) | `10 -> 20 -> NULL` |
| Insert rear 30 | Last node (20) points to new node (30) | `10 -> 20 -> 30 -> NULL` |

## Dry run 2 – Insert at position

Current list:

`10 -> 20 -> 30 -> NULL`

Insert `25` at position `3`.

1. Move to position 2 (node containing 20).
2. Set new node's `next` to the node after 20 (30).
3. Set node 20's `next` to the new node (25).

Result:

`10 -> 20 -> 25 -> 30 -> NULL`

## Dry run 3 – Reverse a linked list

Before:

`10 -> 20 -> 30 -> NULL`

| Iteration | `prev` | `current` | Link changed |
|---:|---|---|---|
| 1 | 10 | 20 | 10 points to `NULL` |
| 2 | 20 | 30 | 20 points to 10 |
| 3 | 30 | `NULL` | 30 points to 20 |

After traversal, `prev` becomes the new head.

Result:

`30 -> 20 -> 10 -> NULL`

## Dry run 4 – Copy a list

Original:

`10 -> 20 -> 30 -> NULL`

The copy operation creates three new nodes containing the same values.

Original list:

`10 -> 20 -> 30 -> NULL`

Copied list:

`10 -> 20 -> 30 -> NULL`

The values are equal, but the nodes occupy different memory locations.

## Sample output

```text
================= MENU =================
1. Insert Front
2. Insert Rear
3. Delete Front
4. Delete Rear
5. Insert at Specified Position
6. Delete at Specified Position
7. Delete by Key
8. Search by Key
9. Create / Insert into Ordered List
10. Reverse List
11. Create a Copy of the List and Display It
12. Display Primary List
13. Exit
Enter your choice: 1
Enter data to insert at front: 20
List elements: 20 -> NULL

Enter your choice: 2
Enter data to insert at rear: 30
List elements: 20 -> 30 -> NULL

Enter your choice: 5
Enter data: 25
Enter position (1-indexed): 2
List elements: 20 -> 25 -> 30 -> NULL

Enter your choice: 10
List reversed successfully.
List elements: 30 -> 25 -> 20 -> NULL

Enter your choice: 13
Exiting program.
```

## Compile and run

### GCC (Linux / macOS / Windows with MinGW)

```bash
gcc 5_singly_linked_list_operations.c -o singly_linked_list
./singly_linked_list
```

On Windows Command Prompt:

```bat
gcc 5_singly_linked_list_operations.c -o singly_linked_list.exe
singly_linked_list.exe
```

## Five viva questions with answers

**1. What is a singly linked list?**  
A singly linked list is a dynamic linear data structure in which each node contains data and a pointer to the next node. The last node points to `NULL`.

**2. What is the role of the head pointer?**  
The head pointer stores the address of the first node. If `head == NULL`, the list is empty.

**3. Why is dynamic memory allocation used in a linked list?**  
The number of nodes is not fixed in advance. `malloc()` allocates memory whenever a new node is inserted, and `free()` releases memory when a node is deleted.

**4. How does the reverse operation work?**  
It uses `prev`, `current` and `next` pointers to reverse each node's link one at a time. At the end, `prev` becomes the new head.

**5. What is the difference between copying a list and assigning its head pointer?**  
A proper copy creates new nodes containing the same data. Assigning one head pointer to another only creates a second pointer to the same nodes, not an independent copy.

## Notes and limitations

- Positions are 1-based.
- Delete-by-key removes the first matching node.
- Search-by-key reports the first matching position.
- Ordered insertion assumes the existing list is already in ascending order. If the list has been modified into an unsorted order, this operation does not first sort it.
- The copied list is independent of the primary list.
- The program frees both lists before normal exit.
- Input validation and safe cleanup on invalid input have been added while preserving the uploaded program's menu and linked-list operations.
