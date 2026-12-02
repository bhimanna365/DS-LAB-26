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
