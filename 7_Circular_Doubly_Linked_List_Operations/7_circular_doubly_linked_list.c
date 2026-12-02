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
