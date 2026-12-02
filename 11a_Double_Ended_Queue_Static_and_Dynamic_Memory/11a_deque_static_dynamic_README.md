# 11a – Double Ended Queue (Deque) Using Static and Dynamic Memory Allocation

## Original question

**11(a):** Develop a menu-driven program to implement Double Ended Queue with static and dynamic memory allocation mechanisms. Represent Queue using structure.

## Source program

The complete executable program is also available separately as `11a_deque_static_dynamic.c`.

## What the program does

A **Deque (Double Ended Queue)** is a queue in which insertion and deletion are allowed at both ends. This program uses a circular array inside a `struct Deque`.

At creation time, the user chooses:

1. **Static allocation:** uses the fixed array `a[MAX]`, where `MAX` is 5.
2. **Dynamic allocation:** reads the capacity and allocates an array at runtime using `malloc()`.

The menu provides:
- Insert at Front
- Insert at Rear
- Delete from Front
- Delete from Rear
- Display
- Exit

## Complete C code

```c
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
```

## Important concepts

| Term | Meaning |
|---|---|
| Deque | Double Ended Queue; insertion and deletion are possible at both ends. |
| `front` | Index of the first element. |
| `rear` | Index of the last element. |
| `isEmpty()` | Returns true when `front == -1`. |
| `isFull()` | Checks whether the circular array has no free position. |
| Circular array | The last index is treated as adjacent to index zero. |
| `malloc()` | Allocates memory dynamically at runtime. |
| `free()` | Releases dynamically allocated memory. |

Initially, `front = -1` and `rear = -1`, representing an empty deque.

## Algorithm

### 1. Create the deque
1. Display static and dynamic allocation choices.
2. Read the user's choice and initialize `front` and `rear` to `-1`.
3. For static allocation, set `size = MAX` and point `arr` to the structure's array `a`.
4. For dynamic allocation, read a positive size and allocate memory using `malloc()`.
5. Check whether allocation succeeded.

### 2. Check whether the deque is full
The deque is full if either condition is true:
- `front == 0 && rear == size - 1`
- `front == rear + 1`

### 3. Insert at Front
1. If the deque is full, display Deque Overflow.
2. Read the item.
3. If empty, set `front = rear = 0`.
4. If `front == 0`, wrap `front` to `size - 1`.
5. Otherwise, decrement `front`.
6. Store the item at `arr[front]`.

### 4. Insert at Rear
1. If full, display Deque Overflow.
2. Read the item.
3. If empty, set `front = rear = 0`.
4. If `rear == size - 1`, wrap `rear` to `0`.
5. Otherwise, increment `rear`.
6. Store the item at `arr[rear]`.

### 5. Delete from Front
1. If empty, display Deque Underflow.
2. Print the element at `arr[front]`.
3. If it was the only element, reset both indexes to `-1`.
4. If `front == size - 1`, wrap `front` to `0`.
5. Otherwise, increment `front`.

### 6. Delete from Rear
1. If empty, display Deque Underflow.
2. Print the element at `arr[rear]`.
3. If it was the only element, reset both indexes to `-1`.
4. If `rear == 0`, wrap `rear` to `size - 1`.
5. Otherwise, decrement `rear`.

### 7. Display
1. If empty, display Deque is Empty.
2. Start at `front`.
3. Print each element until `rear` is reached.
4. Move to the next index using `(i + 1) % size`.

## Dry run – insertion and deletion at both ends

Assume a deque with capacity `5`.

| Operation | `front` | `rear` | Logical deque (front → rear) |
|---|---:|---:|---|
| Create | -1 | -1 | Empty |
| Insert Rear 20 | 0 | 0 | 20 |
| Insert Rear 30 | 0 | 1 | 20, 30 |
| Insert Front 10 | 4 | 1 | 10, 20, 30 |
| Insert Rear 40 | 4 | 2 | 10, 20, 30, 40 |
| Delete Front | 0 | 2 | 20, 30, 40 |
| Delete Rear | 0 | 1 | 20, 30 |

**Notice the wrap-around:** When inserting `10` at the front while `front` is at index `0`, the program moves `front` to `size - 1` (index `4`). The logical order is still `10, 20, 30`.

## Sample output

```text
1. Static Memory Allocation
2. Dynamic Memory Allocation
Enter your choice: 1
Deque created using Static Allocation.

----- DEQUE OPERATIONS -----
1. Insert at Front
2. Insert at Rear
3. Delete from Front
4. Delete from Rear
5. Display
6. Exit
Enter your choice: 2
Enter element: 20
Element inserted at Rear.

----- DEQUE OPERATIONS -----
1. Insert at Front
2. Insert at Rear
3. Delete from Front
4. Delete from Rear
5. Display
6. Exit
Enter your choice: 1
Enter element: 10
Element inserted at Front.

----- DEQUE OPERATIONS -----
1. Insert at Front
2. Insert at Rear
3. Delete from Front
4. Delete from Rear
5. Display
6. Exit
Enter your choice: 5
Deque elements are:
10    20

----- DEQUE OPERATIONS -----
1. Insert at Front
2. Insert at Rear
3. Delete from Front
4. Delete from Rear
5. Display
6. Exit
Enter your choice: 6
Exiting...
```

## Compile and run

### GCC (Linux / macOS / Windows with MinGW)

```bash
gcc 11a_deque_static_dynamic.c -o deque
./deque
```

On Windows Command Prompt:

```bat
gcc 11a_deque_static_dynamic.c -o deque.exe
deque.exe
```

## Five viva questions with answers

**1. What is a Deque?**  
A Deque (Double Ended Queue) is a linear data structure in which insertion and deletion can be performed at both the front and rear ends.

**2. What is the difference between a queue and a deque?**  
In a standard queue, insertion is at the rear and deletion is at the front. In a deque, both insertion and deletion are allowed at both ends.

**3. What is the purpose of `isFull()` and `isEmpty()`?**  
`isFull()` checks whether the circular array is full. `isEmpty()` checks whether `front == -1`, meaning there are no elements.

**4. Why is a circular array used to implement a deque?**  
It allows the program to reuse array positions freed by deletions, by wrapping indexes from one end of the array to the other.

**5. What is the use of `malloc()` and `free()` in this program?**  
`malloc()` allocates the deque array at runtime when dynamic allocation is selected. `free()` releases that allocated memory when the program exits.

## Notes and limitations

- This program implements a general deque, allowing insertion and deletion at both ends.
- Static allocation has a capacity of 5 (`MAX`).
- Dynamic allocation uses the positive capacity entered by the user.
- The implementation uses a circular array, not a linked list.
- Input validation and safe allocation handling have been added while preserving the operations and circular-index logic in the uploaded program.
- The implementation does not restrict insertion to only one end or deletion to only one end; those restrictions would define input-restricted or output-restricted deque variants.
