#include <stdio.h>
#include <stdlib.h>

#define MAX 5

struct Element
{
    int data;
    int priority;
};

struct Queue
{
    struct Element a[MAX];   // Static array
    struct Element *arr;     // Dynamic array
    int size;
    int rear;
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

    q->rear = -1;
    q->arr = NULL;

    if (q->choice == 1)
    {
        q->size = MAX;
        q->arr = q->a;
        printf("\nPriority Queue created using Static Allocation.");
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

        q->arr = malloc((size_t)q->size * sizeof(struct Element));
        if (q->arr == NULL)
        {
            printf("\nMemory allocation failed!");
            q->choice = 0;
            return;
        }

        printf("\nPriority Queue created using Dynamic Allocation.");
    }
    else
    {
        printf("\nInvalid choice!");
    }
}

void enqueue(struct Queue *q)
{
    int i;
    struct Element item;

    if (q->rear == q->size - 1)
    {
        printf("\nPriority Queue Overflow!");
        return;
    }

    printf("\nEnter data: ");
    if (scanf("%d", &item.data) != 1)
    {
        printf("\nInvalid data input.");
        exit(EXIT_FAILURE);
    }

    printf("Enter priority (1 = Highest): ");
    if (scanf("%d", &item.priority) != 1 || item.priority <= 0)
    {
        printf("\nPriority must be a positive integer.");
        return;
    }

    i = q->rear;

    // Insert in ascending priority-number order.
    // Equal-priority elements retain their insertion order.
    while (i >= 0 && q->arr[i].priority > item.priority)
    {
        q->arr[i + 1] = q->arr[i];
        i--;
    }

    q->arr[i + 1] = item;
    q->rear++;

    printf("\nElement inserted successfully!");
}

void dequeue(struct Queue *q)
{
    int i;

    if (q->rear == -1)
    {
        printf("\nPriority Queue Underflow!");
        return;
    }

    printf("\nDeleted Element: %d", q->arr[0].data);
    printf("\nPriority: %d", q->arr[0].priority);

    // Shift remaining elements one position to the left.
    for (i = 0; i < q->rear; i++)
    {
        q->arr[i] = q->arr[i + 1];
    }

    q->rear--;
}

void display(struct Queue *q)
{
    int i;

    if (q->rear == -1)
    {
        printf("\nPriority Queue is Empty!");
        return;
    }

    printf("\nData\tPriority\n");

    for (i = 0; i <= q->rear; i++)
    {
        printf("%d\t%d\n", q->arr[i].data, q->arr[i].priority);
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
        printf("\n\n--- PRIORITY QUEUE OPERATIONS ---");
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
