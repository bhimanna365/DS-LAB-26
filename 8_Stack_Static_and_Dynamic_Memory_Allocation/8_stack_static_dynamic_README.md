# Program 8 – Stack Using Static and Dynamic Memory Allocation

## Original question

Develop a menu-driven program to implement a **Stack** with static and dynamic memory allocation mechanisms. Represent the stack using a structure.

The supplied program provides:
- Static memory allocation with a fixed maximum size of 5.
- Dynamic memory allocation after the user enters the stack size.
- PUSH, POP, PEEK, DISPLAY, and EXIT operations.

## 1. Understand a stack

A **stack** is a linear data structure that follows **LIFO**:

**Last In, First Out**

This means the last element inserted is the first element removed.

Example:

Push 10, then 20, then 30:

```text
TOP -> 30
       20
       10
```

POP removes 30 first.

## 2. Important terms

| Term | Meaning |
|---|---|
| `top` | Index of the current top element |
| `top == -1` | Stack is empty |
| `top == size - 1` | Stack is full |
| PUSH | Insert an element |
| POP | Remove the top element |
| PEEK | Read the top element without removing it |
| Overflow | Attempt to push into a full stack |
| Underflow | Attempt to pop from an empty stack |

## 3. Structure used

```c
#define MAX 5

struct Stack {
    int a[MAX];
    int *p;
    int top;
    int size;
    int choice;
};
```

- `a[MAX]` stores elements for static allocation.
- `p` points to dynamically allocated memory.
- `top` tracks the top element.
- `size` stores the stack capacity.
- `choice` identifies the selected allocation method.

The program uses one structure for both allocation methods. The `stackArray()` helper selects the correct storage area.

## 4. Static and dynamic memory allocation

| Static allocation | Dynamic allocation |
|---|---|
| Uses the fixed array `a[MAX]` | Uses pointer `p` |
| Capacity is fixed at 5 | User enters the capacity |
| Memory is part of the structure | Memory is obtained using `malloc()` |
| No explicit `free()` is needed for the array | Allocated memory is released using `free()` |

## 5. Stack operations and algorithms

### A. PUSH

Purpose: insert a new element at the top.

Algorithm:
1. Check whether `top == size - 1`.
2. If true, display `Stack Overflow`.
3. Otherwise, read the new value.
4. Increment `top`.
5. Store the value at `stack[top]`.

Core logic:

```c
top++;
stack[top] = value;
```

### B. POP

Purpose: remove the top element.

Algorithm:
1. Check whether `top == -1`.
2. If true, display `Stack Underflow`.
3. Otherwise, display the element at `stack[top]`.
4. Decrement `top`.

Core logic:

```c
printf("%d", stack[top]);
top--;
```

### C. PEEK

Purpose: display the top element without deleting it.

Algorithm:
1. If `top == -1`, display `Stack is Empty`.
2. Otherwise, display `stack[top]`.
3. Do not change `top`.

### D. DISPLAY

Purpose: print all stack elements from top to bottom.

Algorithm:
1. If `top == -1`, display `Stack is Empty`.
2. Otherwise, start at index `top`.
3. Print each element while decreasing the index until 0.

## 6. Dry run

Assume a stack capacity of 5.

### Step 1: Initial state

```text
top = -1
Stack = empty
```

### Step 2: PUSH 10

- `top` is not `size - 1`.
- Increment `top`: `-1 -> 0`.
- Store 10 at index 0.

```text
TOP -> 10
top = 0
```

### Step 3: PUSH 20 and PUSH 30

```text
TOP -> 30   index 2
       20   index 1
       10   index 0

top = 2
```

### Step 4: PEEK

Output: `Top element = 30`

The stack remains unchanged and `top` stays 2.

### Step 5: POP

- Display `stack[2]`, which is 30.
- Decrement `top`: `2 -> 1`.

```text
TOP -> 20
       10

top = 1
```

### Step 6: DISPLAY

Output:

```text
Stack elements are:
20
10
```

## 7. Sample interaction – static allocation

```text
1. Static Memory Allocation
2. Dynamic Memory Allocation
Enter choice: 1

----- STACK MENU -----
1. PUSH
2. POP
3. PEEK
4. DISPLAY
5. EXIT
Enter choice: 1
Enter element: 10
Element inserted successfully

Enter choice: 1
Enter element: 20
Element inserted successfully

Enter choice: 3
Top element = 20

Enter choice: 4
Stack elements are:
20
10

Enter choice: 2
Deleted element = 20

Enter choice: 4
Stack elements are:
10

Enter choice: 5
Exiting...
```

## 8. Sample interaction – dynamic allocation

```text
1. Static Memory Allocation
2. Dynamic Memory Allocation
Enter choice: 2
Enter stack size: 3

Enter choice: 1
Enter element: 100
Element inserted successfully

Enter choice: 1
Enter element: 200
Element inserted successfully

Enter choice: 4
Stack elements are:
200
100

Enter choice: 5
Exiting...
```

## 9. Compile and run

Compile using GCC with C11 and warning checks:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic 8_stack_static_dynamic.c -o stack
```

Run on Linux/macOS:

```bash
./stack
```

Run on Windows:

```bash
stack.exe
```

## 10. Time complexity

| Operation | Time complexity |
|---|---:|
| PUSH | O(1) |
| POP | O(1) |
| PEEK | O(1) |
| DISPLAY | O(n) |

Here, `n` is the number of elements currently in the stack.

## 11. Five viva questions with answers

**1. What is a stack?**  
A stack is a linear data structure that follows the LIFO (Last In, First Out) principle.

**2. What is stack overflow?**  
Stack overflow occurs when we try to insert an element into a stack that is already full.

**3. What is stack underflow?**  
Stack underflow occurs when we try to remove an element from an empty stack.

**4. What is the difference between PUSH and POP?**  
PUSH inserts an element at the top of the stack. POP removes the element at the top.

**5. What is the difference between static and dynamic memory allocation in this program?**  
Static allocation uses the fixed array of size 5. Dynamic allocation uses `malloc()` to allocate an array whose size is entered by the user, and the memory is later released using `free()`.

## 12. Notes and implementation details

- Static capacity is `MAX = 5`, as in the supplied program.
- Dynamic capacity is entered by the user and must be greater than zero.
- Both modes use the same PUSH, POP, PEEK, and DISPLAY functions.
- `top` starts at `-1`, indicating an empty stack.
- The program checks overflow and underflow.
- The dynamically allocated array is released before normal program termination.
- Integer input is expected. Invalid non-integer input is reported.
- Allocation and input checks have been added for safer execution while preserving the original question and menu behavior.

## 13. Complete source code

The following source is identical to `8_stack_static_dynamic.c`.

```c
#include <stdio.h>
#include <stdlib.h>

#define MAX 5

struct Stack {
    int a[MAX];
    int *p;
    int top;
    int size;
    int choice;
};

/* Read an integer safely. */
int readInt(int *value) {
    if (scanf("%d", value) != 1) {
        printf("Invalid input. Please enter an integer.\n");
        return 0;
    }
    return 1;
}

/* Return the address of the active stack storage. */
int *stackArray(struct Stack *s) {
    return (s->choice == 1) ? s->a : s->p;
}

/* PUSH: add an element at the top of the stack. */
void push(struct Stack *s) {
    int x;

    if (s->top == s->size - 1) {
        printf("Stack Overflow\n");
        return;
    }

    printf("Enter element: ");
    if (!readInt(&x))
        return;

    s->top++;
    stackArray(s)[s->top] = x;
    printf("Element inserted successfully\n");
}

/* POP: remove the top element. */
void pop(struct Stack *s) {
    if (s->top == -1) {
        printf("Stack Underflow\n");
        return;
    }

    printf("Deleted element = %d\n", stackArray(s)[s->top]);
    s->top--;
}

/* PEEK: display the top element without removing it. */
void peek(struct Stack *s) {
    if (s->top == -1) {
        printf("Stack is Empty\n");
        return;
    }

    printf("Top element = %d\n", stackArray(s)[s->top]);
}

/* DISPLAY: show elements from top to bottom. */
void display(struct Stack *s) {
    int i;
    int *arr = stackArray(s);

    if (s->top == -1) {
        printf("Stack is Empty\n");
        return;
    }

    printf("Stack elements are:\n");
    for (i = s->top; i >= 0; i--)
        printf("%d\n", arr[i]);
}

int main(void) {
    struct Stack s;
    int ch;

    s.top = -1;
    s.p = NULL;

    printf("\n1. Static Memory Allocation");
    printf("\n2. Dynamic Memory Allocation");
    printf("\nEnter choice: ");

    if (!readInt(&s.choice))
        return EXIT_FAILURE;

    if (s.choice == 1) {
        s.size = MAX;
    } else if (s.choice == 2) {
        printf("Enter stack size: ");
        if (!readInt(&s.size))
            return EXIT_FAILURE;

        if (s.size <= 0) {
            printf("Stack size must be greater than zero\n");
            return EXIT_FAILURE;
        }

        s.p = malloc((size_t)s.size * sizeof *s.p);
        if (s.p == NULL) {
            printf("Memory allocation failed\n");
            return EXIT_FAILURE;
        }
    } else {
        printf("Invalid choice\n");
        return EXIT_FAILURE;
    }

    do {
        printf("\n\n----- STACK MENU -----");
        printf("\n1. PUSH");
        printf("\n2. POP");
        printf("\n3. PEEK");
        printf("\n4. DISPLAY");
        printf("\n5. EXIT");
        printf("\nEnter choice: ");

        if (!readInt(&ch))
            break;

        switch (ch) {
            case 1:
                push(&s);
                break;
            case 2:
                pop(&s);
                break;
            case 3:
                peek(&s);
                break;
            case 4:
                display(&s);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (ch != 5);

    if (s.choice == 2)
        free(s.p);

    return 0;
}
```
