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
