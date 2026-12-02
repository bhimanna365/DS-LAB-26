#include <stdio.h>
#include <stdlib.h>

#define MAX 5

struct Deque
{
    int a[MAX];       // Static array
    int *arr;         // Points to selected deque storage
    int front, rear;
    int size;
    int choice;
};

// Check whether Deque is Full
int isFull(struct Deque *q)
{
    return ((q->front == 0 && q->rear == q->size - 1) ||
            (q->front == q->rear + 1));
}

// Check whether Deque is Empty
int isEmpty(struct Deque *q)
{
    return (q->front == -1);
}

// Create Deque
void create(struct Deque *q)
{
    printf("\n1. Static Memory Allocation");
    printf("\n2. Dynamic Memory Allocation");
    printf("\nEnter your choice: ");

    if (scanf("%d", &q->choice) != 1)
    {
        printf("\nInvalid input.");
        exit(EXIT_FAILURE);
    }

    q->front = -1;
    q->rear = -1;
    q->arr = NULL;

    if (q->choice == 1)
    {
        q->size = MAX;
        q->arr = q->a;
        printf("\nDeque created using Static Allocation.");
    }
    else if (q->choice == 2)
    {
        printf("\nEnter the size of Deque: ");
        if (scanf("%d", &q->size) != 1 || q->size <= 0)
        {
            printf("\nInvalid size!");
            q->choice = 0;
            return;
        }

        q->arr = malloc((size_t)q->size * sizeof(int));
        if (q->arr == NULL)
        {
            printf("\nMemory allocation failed!");
            q->choice = 0;
            return;
        }

        printf("\nDeque created using Dynamic Allocation.");
    }
    else
    {
        printf("\nInvalid choice!");
    }
}

// Insert at Front
void insertFront(struct Deque *q)
{
    int item;

    if (isFull(q))
    {
        printf("\nDeque Overflow!");
        return;
    }

    printf("\nEnter element: ");
    if (scanf("%d", &item) != 1)
    {
        printf("\nInvalid element input.");
        exit(EXIT_FAILURE);
    }

    if (isEmpty(q))
    {
        q->front = q->rear = 0;
    }
    else if (q->front == 0)
    {
        q->front = q->size - 1;
    }
    else
    {
        q->front--;
    }

    q->arr[q->front] = item;
    printf("\nElement inserted at Front.");
}

// Insert at Rear
void insertRear(struct Deque *q)
{
    int item;

    if (isFull(q))
    {
        printf("\nDeque Overflow!");
        return;
    }

    printf("\nEnter element: ");
    if (scanf("%d", &item) != 1)
    {
        printf("\nInvalid element input.");
        exit(EXIT_FAILURE);
    }

    if (isEmpty(q))
    {
        q->front = q->rear = 0;
    }
    else if (q->rear == q->size - 1)
    {
        q->rear = 0;
    }
    else
    {
        q->rear++;
    }

    q->arr[q->rear] = item;
    printf("\nElement inserted at Rear.");
}

// Delete from Front
void deleteFront(struct Deque *q)
{
    if (isEmpty(q))
    {
        printf("\nDeque Underflow!");
        return;
    }

    printf("\nDeleted element = %d", q->arr[q->front]);

    if (q->front == q->rear)
    {
        q->front = q->rear = -1;
    }
    else if (q->front == q->size - 1)
    {
        q->front = 0;
    }
    else
    {
        q->front++;
    }
}

// Delete from Rear
void deleteRear(struct Deque *q)
{
    if (isEmpty(q))
    {
        printf("\nDeque Underflow!");
        return;
    }

    printf("\nDeleted element = %d", q->arr[q->rear]);

    if (q->front == q->rear)
    {
        q->front = q->rear = -1;
    }
    else if (q->rear == 0)
    {
        q->rear = q->size - 1;
    }
    else
    {
        q->rear--;
    }
}

// Display Deque
void display(struct Deque *q)
{
    int i;

    if (isEmpty(q))
    {
        printf("\nDeque is Empty!");
        return;
    }

    printf("\nDeque elements are:\n");
    i = q->front;

    while (1)
    {
        printf("%d\t", q->arr[i]);

        if (i == q->rear)
            break;

        i = (i + 1) % q->size;
    }
}

// Main Function
int main(void)
{
    struct Deque q;
    int ch;

    create(&q);

    if (q.choice != 1 && q.choice != 2)
        return 0;

    do
    {
        printf("\n\n----- DEQUE OPERATIONS -----");
        printf("\n1. Insert at Front");
        printf("\n2. Insert at Rear");
        printf("\n3. Delete from Front");
        printf("\n4. Delete from Rear");
        printf("\n5. Display");
        printf("\n6. Exit");
        printf("\nEnter your choice: ");

        if (scanf("%d", &ch) != 1)
        {
            printf("\nInvalid menu input.");
            break;
        }

        switch (ch)
        {
            case 1:
                insertFront(&q);
                break;

            case 2:
                insertRear(&q);
                break;

            case 3:
                deleteFront(&q);
                break;

            case 4:
                deleteRear(&q);
                break;

            case 5:
                display(&q);
                break;

            case 6:
                printf("\nExiting...");
                break;

            default:
                printf("\nInvalid Choice!");
        }
    } while (ch != 6);

    if (q.choice == 2)
        free(q.arr);

    return 0;
}
