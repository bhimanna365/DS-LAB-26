# 10b – Circular Queue Using Static and Dynamic Memory Allocation

## Original question

**10(b):** Develop a menu-driven program to implement Circular Queue with static and dynamic memory allocation mechanisms. Represent Queue using structure.

## Source program

The complete program is also available separately as `10b_circular_queue_static_dynamic.c`.

## What the program does

This program implements a **circular queue** using an array and a `struct Queue`. At creation time, the user chooses one of two memory allocation methods:

1. **Static allocation:** uses the fixed array `a[MAX]`, where `MAX` is 5.
2. **Dynamic allocation:** asks for the queue capacity and allocates the array at runtime using `malloc()`.

The menu supports enqueue, dequeue, display and exit.

## Complete C code

```c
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
```

## Important concepts

| Term | Meaning |
|---|---|
| Circular queue | A queue in which the last array position is logically connected to the first position. |
| FIFO | First In, First Out – the first inserted element is removed first. |
| `front` | Index of the first element to be deleted. |
| `rear` | Index where the last element was inserted. |
| Enqueue | Inserts an item at the rear. |
| Dequeue | Removes an item from the front. |
| Overflow | The circular queue is full and cannot accept another item. |
| Underflow | The queue is empty and cannot provide an item. |
| `malloc()` | Allocates memory dynamically at runtime. |
| `free()` | Releases dynamically allocated memory. |

Initially, `front = -1` and `rear = -1`, meaning the queue is empty.

## Algorithm

### 1. Create the circular queue
1. Display static and dynamic memory allocation options.
2. Read the user's choice.
3. Initialize `front = -1` and `rear = -1`.
4. For static allocation, set `size = MAX` and `arr = a`.
5. For dynamic allocation, read a positive capacity and allocate memory using `malloc()`.
6. Check whether memory allocation succeeded.

### 2. Enqueue
1. Check the full condition:
   - `(front == 0 && rear == size - 1)`, or
   - `front == rear + 1`.
2. If either condition is true, display Circular Queue Overflow.
3. Otherwise, read the item.
4. If the queue is empty, set `front = rear = 0`.
5. Else if `rear` is at the last index, wrap it to `0`.
6. Otherwise, increment `rear`.
7. Insert the item at `arr[rear]`.

### 3. Dequeue
1. If `front == -1`, display Circular Queue Underflow.
2. Otherwise, print `arr[front]`.
3. If `front == rear`, the queue had only one element; reset both indexes to `-1`.
4. Else if `front` is at the last index, wrap it to `0`.
5. Otherwise, increment `front`.

### 4. Display
1. If `front == -1`, display that the queue is empty.
2. Otherwise, start at `front`.
3. Print each element until `rear` is reached.
4. Move to the next index using `(i + 1) % size`, which wraps the index to zero after the last position.

## Dry run – circular wrap-around

Assume dynamic allocation with capacity `5`.

| Operation | `front` | `rear` | Array positions used | Logical queue |
|---|---:|---:|---|---|
| Create | -1 | -1 | None | Empty |
| Enqueue 10 | 0 | 0 | 0 | 10 |
| Enqueue 20 | 0 | 1 | 0, 1 | 10, 20 |
| Enqueue 30 | 0 | 2 | 0, 1, 2 | 10, 20, 30 |
| Enqueue 40 | 0 | 3 | 0, 1, 2, 3 | 10, 20, 30, 40 |
| Dequeue (10) | 1 | 3 | 1, 2, 3 | 20, 30, 40 |
| Dequeue (20) | 2 | 3 | 2, 3 | 30, 40 |
| Enqueue 50 | 2 | 4 | 2, 3, 4 | 30, 40, 50 |
| Enqueue 60 | 2 | 0 | 2, 3, 4, 0 | 30, 40, 50, 60 |
| Display | 2 | 0 | Traverses 2, 3, 4, 0 | 30, 40, 50, 60 |

**Key observation:** When `rear` reaches index 4 and another item is inserted, it wraps to index 0. This is the circular behavior. The display operation also wraps around using modulo (`%`).

## Sample output

```text
1. Static Memory Allocation
2. Dynamic Memory Allocation
Enter your choice: 2
Enter the size of Queue: 5
Queue created using Dynamic Allocation.

--- CIRCULAR QUEUE OPERATIONS ---
1. Enqueue
2. Dequeue
3. Display
4. Exit
Enter your choice: 1
Enter the element: 10
Element inserted successfully.

--- CIRCULAR QUEUE OPERATIONS ---
1. Enqueue
2. Dequeue
3. Display
4. Exit
Enter your choice: 1
Enter the element: 20
Element inserted successfully.

--- CIRCULAR QUEUE OPERATIONS ---
1. Enqueue
2. Dequeue
3. Display
4. Exit
Enter your choice: 3
Queue elements are:
10    20

--- CIRCULAR QUEUE OPERATIONS ---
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
gcc 10b_circular_queue_static_dynamic.c -o circular_queue
./circular_queue
```

On Windows Command Prompt:

```bat
gcc 10b_circular_queue_static_dynamic.c -o circular_queue.exe
circular_queue.exe
```

## Five viva questions with answers

**1. What is a circular queue?**  
A circular queue is a queue in which the last position is connected back to the first position, allowing freed array positions to be reused.

**2. What principle does a queue follow?**  
A queue follows FIFO (First In, First Out).

**3. How does `rear` move from the last position to the first position?**  
When `rear == size - 1`, the enqueue operation sets `rear = 0`, wrapping it to the beginning of the array.

**4. What is the purpose of the modulo operator in the display operation?**  
`(i + 1) % size` calculates the next array index and wraps it to zero when the current index is the last position.

**5. What is the difference between an ordinary queue and a circular queue?**  
In an ordinary linear queue, positions freed at the beginning are not reused until the queue becomes empty. A circular queue wraps around and reuses those positions.

## Notes and limitations

- Static allocation has a capacity of 5 because `#define MAX 5`.
- Dynamic allocation uses the positive capacity entered by the user.
- This is an array-based circular queue represented using a structure.
- The full condition used here is `(front == 0 && rear == size - 1) || (front == rear + 1)`.
- Input validation and safe allocation handling have been added to the uploaded program's core logic.
- Dynamic memory is released using `free()` when the user exits.
