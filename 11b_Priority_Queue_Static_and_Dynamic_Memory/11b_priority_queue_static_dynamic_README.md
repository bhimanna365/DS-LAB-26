# 11b – Priority Queue Using Static and Dynamic Memory Allocation

## Original question

**11(b):** Develop a menu-driven program to implement Priority Queue with static and dynamic memory allocation mechanisms. Represent Queue using structure.

## Source program

The complete executable program is also available separately as `11b_priority_queue_static_dynamic.c`.

## What the program does

This program implements an array-based **Priority Queue** using two structures:

- `struct Element` stores the element's `data` and `priority`.
- `struct Queue` stores the array, capacity, rear index and allocation choice.

The user chooses:
1. **Static allocation:** fixed capacity of 5 using `a[MAX]`.
2. **Dynamic allocation:** capacity entered by the user and memory allocated using `malloc()`.

The menu supports enqueue, dequeue, display and exit. Elements are kept in ascending priority-number order: **priority 1 is the highest priority**, so the element at index 0 is removed first.

## Complete C code

```c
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
```

## Important concepts

| Term | Meaning |
|---|---|
| Priority Queue | A queue where removal order is based on priority rather than only arrival time. |
| `data` | The actual value stored in an element. |
| `priority` | The priority number associated with that value. |
| `rear` | Index of the last occupied array position. |
| Enqueue | Inserts an element in its correct priority position. |
| Dequeue | Removes the element with the highest priority. |
| Overflow | Attempting to insert when the array is full. |
| Underflow | Attempting to delete when the queue is empty. |
| `malloc()` | Allocates the element array dynamically. |
| `free()` | Releases dynamically allocated memory. |

**Priority convention in this program:** a smaller number means a higher priority. For example, priority `1` is served before priority `2`.

## Algorithm

### 1. Create the priority queue
1. Display static and dynamic allocation options.
2. Read the user's choice and set `rear = -1`.
3. For static allocation, set `size = MAX` and `arr = a`.
4. For dynamic allocation, read a positive size and allocate `size * sizeof(struct Element)` bytes using `malloc()`.
5. Check whether allocation succeeded.

### 2. Enqueue
1. If `rear == size - 1`, display Priority Queue Overflow.
2. Read the element's data and priority.
3. Require a positive priority number.
4. Start from index `rear`.
5. While the existing element's priority number is greater than the new priority, shift that existing element one position to the right.
6. Insert the new element in the resulting position.
7. Increment `rear`.

Because the comparison uses `>` (not `>=`), elements with equal priority retain their arrival order.

### 3. Dequeue
1. If `rear == -1`, display Priority Queue Underflow.
2. Print the element at index `0`, which has the highest priority.
3. Shift all remaining elements one position to the left.
4. Decrement `rear`.

### 4. Display
1. If `rear == -1`, display Priority Queue is Empty.
2. Otherwise, print each element's data and priority from index `0` through `rear`.

## Dry run – priority-based insertion

Assume dynamic allocation with capacity `5`.

Insert the following values in this order:

| Insertion order | Data | Priority |
|---:|---:|---:|
| 1 | 100 | 3 |
| 2 | 200 | 1 |
| 3 | 300 | 2 |
| 4 | 400 | 1 |

The queue is maintained in ascending priority-number order.

| Step | Queue after operation (data, priority) |
|---|---|
| Insert (100, 3) | (100, 3) |
| Insert (200, 1) | (200, 1), (100, 3) |
| Insert (300, 2) | (200, 1), (300, 2), (100, 3) |
| Insert (400, 1) | (200, 1), (400, 1), (300, 2), (100, 3) |
| Dequeue | Removes (200, 1) |
| Queue after dequeue | (400, 1), (300, 2), (100, 3) |

**Why is 200 removed first?** Its priority is `1`, the highest priority according to this program's convention. The two priority-1 elements are served in insertion order.

## Sample output

```text
1. Static Memory Allocation
2. Dynamic Memory Allocation
Enter your choice: 2
Enter the size of Queue: 5
Priority Queue created using Dynamic Allocation.

--- PRIORITY QUEUE OPERATIONS ---
1. Enqueue
2. Dequeue
3. Display
4. Exit
Enter your choice: 1
Enter data: 100
Enter priority (1 = Highest): 3
Element inserted successfully!

--- PRIORITY QUEUE OPERATIONS ---
1. Enqueue
2. Dequeue
3. Display
4. Exit
Enter your choice: 1
Enter data: 200
Enter priority (1 = Highest): 1
Element inserted successfully!

--- PRIORITY QUEUE OPERATIONS ---
1. Enqueue
2. Dequeue
3. Display
4. Exit
Enter your choice: 3
Data    Priority
200     1
100     3

--- PRIORITY QUEUE OPERATIONS ---
1. Enqueue
2. Dequeue
3. Display
4. Exit
Enter your choice: 2
Deleted Element: 200
Priority: 1

--- PRIORITY QUEUE OPERATIONS ---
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
gcc 11b_priority_queue_static_dynamic.c -o priority_queue
./priority_queue
```

On Windows Command Prompt:

```bat
gcc 11b_priority_queue_static_dynamic.c -o priority_queue.exe
priority_queue.exe
```

## Five viva questions with answers

**1. What is a Priority Queue?**  
A Priority Queue is a data structure in which each element is associated with a priority, and deletion is performed according to priority.

**2. Which element is deleted first in this program?**  
The element with the smallest priority number is deleted first. Priority `1` is treated as the highest priority.

**3. How does enqueue maintain priority order?**  
It compares the new element's priority with existing elements and shifts lower-priority elements (larger priority numbers) to the right before inserting the new element.

**4. What happens when two elements have the same priority?**  
The program keeps their insertion order because it shifts only when an existing priority is strictly greater than the new priority.

**5. What is the difference between overflow and underflow?**  
Overflow occurs when insertion is attempted while the queue is full. Underflow occurs when deletion is attempted while the queue is empty.

## Notes and limitations

- Static allocation has a capacity of 5 (`MAX = 5`).
- Dynamic allocation uses the positive capacity entered by the user.
- Priority `1` is highest; larger numbers represent lower priorities.
- Equal-priority elements are served in their insertion order.
- This implementation uses an array and shifts elements during insertion and deletion; it is not a heap-based priority queue.
- Input validation and safe allocation handling have been added while preserving the uploaded program's array-based priority-ordering approach.
- The source question does not specify a different priority convention, so the program's printed prompt (`1 = Highest`) is followed.
