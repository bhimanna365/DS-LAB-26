#include <stdio.h>
#include <stdlib.h>

#define MAX 5

struct Queue
{
    int a[MAX];       // Static array
    int *arr;         // Points to selected queue storage
    int front, rear;
    int size;
    int choice;
};

// Create Circular Queue
void create(struct Queue *q)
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
        printf("\nQueue created using Static Allocation.");
    }
    else if (q->choice == 2)
    {
        printf("\nEnter the size of Queue: ");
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

        printf("\nQueue created using Dynamic Allocation.");
    }
    else
    {
        printf("\nInvalid choice!");
    }
}

// Enqueue Operation
void enqueue(struct Queue *q)
{
    int item;

    if ((q->front == 0 && q->rear == q->size - 1) ||
        (q->front == q->rear + 1))
    {
        printf("\nCircular Queue Overflow!");
        return;
    }

    printf("\nEnter the element: ");
    if (scanf("%d", &item) != 1)
    {
        printf("\nInvalid element input.");
        exit(EXIT_FAILURE);
    }

    if (q->front == -1)
    {
        q->front = 0;
        q->rear = 0;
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
    printf("\nElement inserted successfully.");
}

// Dequeue Operation
void dequeue(struct Queue *q)
{
    if (q->front == -1)
    {
        printf("\nCircular Queue Underflow!");
        return;
    }

    printf("\nDeleted element = %d", q->arr[q->front]);

    if (q->front == q->rear)
    {
        q->front = -1;
        q->rear = -1;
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

// Display Operation
void display(struct Queue *q)
{
    int i;

    if (q->front == -1)
    {
        printf("\nCircular Queue is Empty!");
        return;
    }

    printf("\nQueue elements are:\n");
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
    struct Queue q;
    int ch;

    create(&q);

    if (q.choice != 1 && q.choice != 2)
    {
        if (q.choice == 2 && q.arr != NULL)
            free(q.arr);
        return 0;
    }

    do
    {
        printf("\n\n--- CIRCULAR QUEUE OPERATIONS ---");
        printf("\n1. Enqueue");
        printf("\n2. Dequeue");
        printf("\n3. Display");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");

        if (scanf("%d", &ch) != 1)
        {
            printf("\nInvalid menu input.");
            break;
        }

        switch (ch)
        {
            case 1:
                enqueue(&q);
                break;

            case 2:
                dequeue(&q);
                break;

            case 3:
                display(&q);
                break;

            case 4:
                printf("\nExiting...");
                break;

            default:
                printf("\nInvalid Choice!");
        }
    } while (ch != 4);

    if (q.choice == 2)
        free(q.arr);

    return 0;
}
