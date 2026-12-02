# 10a – Ordinary Queue Using Static and Dynamic Memory Allocation

## Original question

**10(a):** Develop a menu-driven program to implement an ordinary Queue with static and dynamic memory allocation mechanisms. Represent Queue using structure.

## Source program

The following program is also available separately as `10a_ordinary_queue_static_dynamic.c`.

## What the program does

This C program implements a **linear (ordinary) queue** using an array. During creation, the user chooses:

1. **Static allocation:** uses the fixed array `a[MAX]`, where `MAX` is 5.
2. **Dynamic allocation:** asks for the queue capacity and allocates memory at runtime using `malloc()`.

The menu supports enqueue (insert), dequeue (delete), display, and exit.

## Complete C code

```c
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
```

## Important concepts

| Term | Meaning |
|---|---|
| Queue | A linear data structure that follows FIFO (First In, First Out). |
| `front` | Index of the first element that will be removed. |
| `rear` | Index of the last inserted element. |
| Enqueue | Inserts an element at the rear. |
| Dequeue | Removes an element from the front. |
| Overflow | Attempting to insert when the linear queue is full. |
| Underflow | Attempting to delete when the queue is empty. |
| `malloc()` | Allocates memory dynamically at runtime. |
| `free()` | Releases dynamically allocated memory. |

Initially, `front = -1` and `rear = -1`, which represents an empty queue. In this implementation, when the final element is deleted, both indexes are reset to `-1`.

## Algorithm

### Queue creation
1. Display the static and dynamic allocation choices.
2. Read the user's choice.
3. Set `front` and `rear` to `-1`.
4. If static allocation is selected, set `size = MAX` and point `arr` to the structure's array `a`.
5. If dynamic allocation is selected, read a positive capacity and allocate `size * sizeof(int)` bytes using `malloc()`.
6. Check whether allocation succeeded.

### Enqueue
1. If `rear == size - 1`, display Queue Overflow and stop the operation.
2. Read the new item.
3. If the queue is empty (`front == -1`), set `front = 0`.
4. Increment `rear`.
5. Store the item at `arr[rear]`.

### Dequeue
1. If `front == -1`, display Queue Underflow.
2. Otherwise, print the element at `arr[front]`.
3. If `front == rear`, reset both indexes to `-1`.
4. Otherwise, increment `front`.

### Display
1. If `front == -1`, display that the queue is empty.
2. Otherwise, traverse from `front` to `rear` and print each element.

## Dry run – dynamic queue

Assume the user selects dynamic allocation and enters capacity `3`.

| Operation | `front` | `rear` | Queue contents (front to rear) |
|---|---:|---:|---|
| Create | -1 | -1 | Empty |
| Enqueue 10 | 0 | 0 | 10 |
| Enqueue 20 | 0 | 1 | 10, 20 |
| Enqueue 30 | 0 | 2 | 10, 20, 30 |
| Dequeue | 1 | 2 | 20, 30 |
| Display | 1 | 2 | Prints `20 30` |
| Dequeue | 2 | 2 | 30 |
| Dequeue | -1 | -1 | Empty |

**Why does `front` move?** A dequeue removes the item at the current front, so `front` advances to the next array position. The values are not shifted.

## Sample output

```text
1. Static Memory Allocation
2. Dynamic Memory Allocation
Enter your choice: 2
Enter the size of Queue: 3
Queue created using Dynamic Memory Allocation.

----- QUEUE OPERATIONS -----
1. Enqueue
2. Dequeue
3. Display
4. Exit
Enter your choice: 1
Enter the element: 10
Element inserted successfully.

----- QUEUE OPERATIONS -----
1. Enqueue
2. Dequeue
3. Display
4. Exit
Enter your choice: 1
Enter the element: 20
Element inserted successfully.

----- QUEUE OPERATIONS -----
1. Enqueue
2. Dequeue
3. Display
4. Exit
Enter your choice: 3
Queue elements are:
10    20

----- QUEUE OPERATIONS -----
1. Enqueue
2. Dequeue
3. Display
4. Exit
Enter your choice: 2
Deleted element = 10

----- QUEUE OPERATIONS -----
1. Enqueue
2. Dequeue
3. Display
4. Exit
Enter your choice: 4
Exiting...
```

## Compile and run

### GCC (Linux / macOS / Windows with MinGW)

```bash
gcc 10a_ordinary_queue_static_dynamic.c -o queue
./queue
```

On Windows Command Prompt:

```bat
gcc 10a_ordinary_queue_static_dynamic.c -o queue.exe
queue.exe
```

## Five viva questions with answers

**1. What is a queue?**  
A queue is a linear data structure that follows FIFO (First In, First Out). The first element inserted is the first one removed.

**2. What are the two main queue operations?**  
Enqueue inserts an element at the rear, while dequeue removes an element from the front.

**3. What is the difference between static and dynamic memory allocation in this program?**  
Static allocation uses the fixed-size array `a[MAX]` inside the structure. Dynamic allocation obtains an array at runtime using `malloc()`, based on the capacity entered by the user.

**4. What do Queue Overflow and Queue Underflow mean?**  
Overflow occurs when an insertion is attempted on a full queue. Underflow occurs when deletion is attempted on an empty queue.

**5. Why are `front` and `rear` initialized to `-1`?**  
The value `-1` indicates that the queue has no valid first or last element. When the first item is inserted, both indexes are adjusted to valid array positions.

## Notes and limitations

- This is an **ordinary linear queue**, not a circular queue.
- Because it is linear, positions freed at the beginning by dequeue are not reused until the queue becomes empty and the indexes reset. Consequently, it can report overflow even when earlier array positions are unused.
- Static mode has a maximum capacity of 5 because `#define MAX 5`.
- Dynamic mode uses the positive capacity entered by the user.
- The uploaded program's core queue logic and menu have been retained. Input checks and safer allocation handling have been added; dynamically allocated memory is released on normal exit.
