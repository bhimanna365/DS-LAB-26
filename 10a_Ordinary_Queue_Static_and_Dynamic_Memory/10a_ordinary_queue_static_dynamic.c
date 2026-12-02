#include <stdio.h>
#include <stdlib.h>

#define MAX 5

struct Queue
{
    int a[MAX];       // Static array
    int *arr;         // Points to the selected queue storage
    int front, rear;
    int size;
    int choice;
};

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
        printf("\nQueue created using Static Memory Allocation.");
    }
    else if (q->choice == 2)
    {
        printf("\nEnter the size of Queue: ");
        if (scanf("%d", &q->size) != 1 || q->size <= 0)
        {
            printf("\nQueue size must be a positive integer.");
            exit(EXIT_FAILURE);
        }

        q->arr = malloc((size_t)q->size * sizeof(int));
        if (q->arr == NULL)
        {
            printf("\nMemory allocation failed!");
            exit(EXIT_FAILURE);
        }

        printf("\nQueue created using Dynamic Memory Allocation.");
    }
    else
    {
        printf("\nInvalid choice!");
    }
}

void enqueue(struct Queue *q)
{
    int item;

    if (q->rear == q->size - 1)
    {
        printf("\nQueue Overflow!");
        return;
    }

    printf("\nEnter the element: ");
    if (scanf("%d", &item) != 1)
    {
        printf("\nInvalid element input.");
        exit(EXIT_FAILURE);
    }

    if (q->front == -1)
        q->front = 0;

    q->rear++;
    q->arr[q->rear] = item;

    printf("\nElement inserted successfully.");
}

void dequeue(struct Queue *q)
{
    if (q->front == -1)
    {
        printf("\nQueue Underflow!");
        return;
    }

    printf("\nDeleted element = %d", q->arr[q->front]);

    if (q->front == q->rear)
    {
        q->front = -1;
        q->rear = -1;
    }
    else
    {
        q->front++;
    }
}

void display(struct Queue *q)
{
    int i;

    if (q->front == -1)
    {
        printf("\nQueue is Empty!");
        return;
    }

    printf("\nQueue elements are:\n");
    for (i = q->front; i <= q->rear; i++)
    {
        printf("%d\t", q->arr[i]);
    }
}

int main(void)
{
    struct Queue q;
    int ch;

    create(&q);

    if (q.choice != 1 && q.choice != 2)
        return 0;

    do
    {
        printf("\n\n----- QUEUE OPERATIONS -----");
        printf("\n1. Enqueue");
        printf("\n2. Dequeue");
        printf("\n3. Display");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");

        if (scanf("%d", &ch) != 1)
        {
            printf("\nInvalid menu input.");
            if (q.choice == 2)
                free(q.arr);
            return EXIT_FAILURE;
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
