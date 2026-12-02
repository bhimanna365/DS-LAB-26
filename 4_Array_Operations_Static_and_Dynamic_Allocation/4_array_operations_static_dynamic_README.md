# Program 4 – Array Operations Using Static and Dynamic Memory Allocation

## Original question

**Program 4:** Develop a menu-driven program to implement the following operations on array storage representation with static and dynamic memory allocation:

1. Insert by position
2. Delete by position
3. Insert by key
4. Delete by key
5. Insert by order
6. Search by key
7. Search by position
8. Reverse the contents

## Source program

The complete executable C program is also available separately as `4_array_operations_static_dynamic.c`.

## What the program does

The program first asks the user to choose static or dynamic memory allocation and enter the initial array elements. It then provides a menu for eight array operations, along with Display and Exit.

- **Static allocation:** uses a fixed array of 100 integers.
- **Dynamic allocation:** uses `malloc()` to allocate the initial array and `realloc()` to increase capacity when an insertion needs more space.

Positions are **1-based**: the first array element is at position 1.

## Complete C code

```c
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

/* Function declarations */
static int ensureCapacity(int **a, int *capacity, int n);
void display(const int a[], int n);
int insertPosition(int a[], int *n, int capacity, int pos, int value);
void deletePosition(int a[], int *n, int pos);
int insertKey(int a[], int *n, int capacity, int key, int value);
void deleteKey(int a[], int *n, int key);
int insertOrder(int a[], int *n, int capacity, int value);
void searchKey(const int a[], int n, int key);
void searchPosition(const int a[], int n, int pos);
void reverseArray(int a[], int n);

int main(void)
{
    int choice, operation;
    int n, i;
    int pos, key, value;
    int capacity;
    int staticArray[MAX];
    int *a = NULL;

    /* Choose memory allocation */
    printf("Choose Memory Allocation:\n");
    printf("1. Static Memory Allocation\n");
    printf("2. Dynamic Memory Allocation\n");
    printf("Enter your choice: ");

    if (scanf("%d", &choice) != 1)
    {
        printf("Invalid choice input!\n");
        return EXIT_FAILURE;
    }

    if (choice != 1 && choice != 2)
    {
        printf("Invalid choice!\n");
        return EXIT_FAILURE;
    }

    printf("\nEnter number of elements: ");
    if (scanf("%d", &n) != 1 || n < 0 || (choice == 1 && n > MAX))
    {
        printf("Invalid number of elements!\n");
        return EXIT_FAILURE;
    }

    if (choice == 1)
    {
        a = staticArray;
        capacity = MAX;
    }
    else
    {
        capacity = (n > 0) ? n : 1;
        a = malloc((size_t)capacity * sizeof(int));

        if (a == NULL)
        {
            printf("Memory allocation failed!\n");
            return EXIT_FAILURE;
        }
    }

    printf("Enter %d elements:\n", n);
    for (i = 0; i < n; i++)
    {
        if (scanf("%d", &a[i]) != 1)
        {
            printf("Invalid element input!\n");
            if (choice == 2)
                free(a);
            return EXIT_FAILURE;
        }
    }

    /* Menu */
    do
    {
        printf("\n\n----- ARRAY OPERATIONS -----\n");
        printf("1. Insert by Position\n");
        printf("2. Delete by Position\n");
        printf("3. Insert by Key (after first matching key)\n");
        printf("4. Delete by Key\n");
        printf("5. Insert by Order (ascending)\n");
        printf("6. Search by Key\n");
        printf("7. Search by Position\n");
        printf("8. Reverse the Contents\n");
        printf("9. Display\n");
        printf("10. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &operation) != 1)
        {
            printf("Invalid menu input!\n");
            if (choice == 2)
                free(a);
            return EXIT_FAILURE;
        }

        switch (operation)
        {
            case 1:
                printf("Enter position: ");
                if (scanf("%d", &pos) != 1)
                    goto input_error;
                printf("Enter value: ");
                if (scanf("%d", &value) != 1)
                    goto input_error;

                if (choice == 1 && n == capacity)
                    printf("Array is full!\n");
                else if (choice == 2 && !ensureCapacity(&a, &capacity, n))
                    printf("Insertion cancelled.\n");
                else
                    insertPosition(a, &n, capacity, pos, value);
                break;

            case 2:
                printf("Enter position to delete: ");
                if (scanf("%d", &pos) != 1)
                    goto input_error;
                deletePosition(a, &n, pos);
                break;

            case 3:
                printf("Enter key: ");
                if (scanf("%d", &key) != 1)
                    goto input_error;
                printf("Enter value to insert: ");
                if (scanf("%d", &value) != 1)
                    goto input_error;

                if (choice == 1 && n == capacity)
                    printf("Array is full!\n");
                else if (choice == 2 && !ensureCapacity(&a, &capacity, n))
                    printf("Insertion cancelled.\n");
                else
                    insertKey(a, &n, capacity, key, value);
                break;

            case 4:
                printf("Enter key to delete: ");
                if (scanf("%d", &key) != 1)
                    goto input_error;
                deleteKey(a, &n, key);
                break;

            case 5:
                printf("Enter value: ");
                if (scanf("%d", &value) != 1)
                    goto input_error;

                if (choice == 1 && n == capacity)
                    printf("Array is full!\n");
                else if (choice == 2 && !ensureCapacity(&a, &capacity, n))
                    printf("Insertion cancelled.\n");
                else
                    insertOrder(a, &n, capacity, value);
                break;

            case 6:
                printf("Enter key to search: ");
                if (scanf("%d", &key) != 1)
                    goto input_error;
                searchKey(a, n, key);
                break;

            case 7:
                printf("Enter position to search: ");
                if (scanf("%d", &pos) != 1)
                    goto input_error;
                searchPosition(a, n, pos);
                break;

            case 8:
                reverseArray(a, n);
                printf("Array reversed successfully.\n");
                break;

            case 9:
                display(a, n);
                break;

            case 10:
                printf("Program terminated.\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (operation != 10);

    if (choice == 2)
        free(a);

    return 0;

input_error:
    printf("Invalid input!\n");
    if (choice == 2)
        free(a);
    return EXIT_FAILURE;
}

/* Ensure that a dynamically allocated array has one free slot. */
static int ensureCapacity(int **a, int *capacity, int n)
{
    int newCapacity;
    int *temp;

    if (n < *capacity)
        return 1;

    newCapacity = (*capacity == 0) ? 1 : (*capacity * 2);
    temp = realloc(*a, (size_t)newCapacity * sizeof(int));

    if (temp == NULL)
    {
        printf("Memory resize failed!\n");
        return 0;
    }

    *a = temp;
    *capacity = newCapacity;
    return 1;
}

/* Display array */
void display(const int a[], int n)
{
    int i;

    if (n == 0)
    {
        printf("Array is empty.\n");
        return;
    }

    printf("Array: ");
    for (i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

/* Insert by position (positions are 1-based) */
int insertPosition(int a[], int *n, int capacity, int pos, int value)
{
    int i;

    if (pos < 1 || pos > *n + 1)
    {
        printf("Invalid position!\n");
        return 0;
    }

    if (*n >= capacity)
    {
        printf("Array is full! Increase capacity before insertion.\n");
        return 0;
    }

    for (i = *n; i >= pos; i--)
        a[i] = a[i - 1];

    a[pos - 1] = value;
    (*n)++;

    printf("Element inserted successfully.\n");
    return 1;
}

/* Delete by position */
void deletePosition(int a[], int *n, int pos)
{
    int i;

    if (pos < 1 || pos > *n)
    {
        printf("Invalid position!\n");
        return;
    }

    for (i = pos - 1; i < *n - 1; i++)
        a[i] = a[i + 1];

    (*n)--;
    printf("Element deleted successfully.\n");
}

/* Insert by key: insert after the first occurrence of key */
int insertKey(int a[], int *n, int capacity, int key, int value)
{
    int i, position = -1;

    for (i = 0; i < *n; i++)
    {
        if (a[i] == key)
        {
            position = i;
            break;
        }
    }

    if (position == -1)
    {
        printf("Key not found!\n");
        return 0;
    }

    if (*n >= capacity)
    {
        printf("Array is full! Increase capacity before insertion.\n");
        return 0;
    }

    for (i = *n; i > position + 1; i--)
        a[i] = a[i - 1];

    a[position + 1] = value;
    (*n)++;

    printf("Element inserted after key %d.\n", key);
    return 1;
}

/* Delete by key: delete the first occurrence of key */
void deleteKey(int a[], int *n, int key)
{
    int i, position = -1;

    for (i = 0; i < *n; i++)
    {
        if (a[i] == key)
        {
            position = i;
            break;
        }
    }

    if (position == -1)
    {
        printf("Key not found!\n");
        return;
    }

    for (i = position; i < *n - 1; i++)
        a[i] = a[i + 1];

    (*n)--;
    printf("Key %d deleted successfully.\n", key);
}

/* Insert by order: array must already be sorted in ascending order */
int insertOrder(int a[], int *n, int capacity, int value)
{
    int i;

    for (i = 1; i < *n; i++)
    {
        if (a[i] < a[i - 1])
        {
            printf("Array is not in ascending order!\n");
            return 0;
        }
    }

    if (*n >= capacity)
    {
        printf("Array is full! Increase capacity before insertion.\n");
        return 0;
    }

    i = *n - 1;
    while (i >= 0 && a[i] > value)
    {
        a[i + 1] = a[i];
        i--;
    }

    a[i + 1] = value;
    (*n)++;

    printf("Element inserted in ascending order.\n");
    return 1;
}

/* Search by key */
void searchKey(const int a[], int n, int key)
{
    int i;

    for (i = 0; i < n; i++)
    {
        if (a[i] == key)
        {
            printf("Key %d found at position %d.\n", key, i + 1);
            return;
        }
    }

    printf("Key not found!\n");
}

/* Search by position (positions are 1-based) */
void searchPosition(const int a[], int n, int pos)
{
    if (pos < 1 || pos > n)
    {
        printf("Invalid position!\n");
        return;
    }

    printf("Element at position %d = %d\n", pos, a[pos - 1]);
}

/* Reverse array in place */
void reverseArray(int a[], int n)
{
    int i, temp;

    for (i = 0; i < n / 2; i++)
    {
        temp = a[i];
        a[i] = a[n - 1 - i];
        a[n - 1 - i] = temp;
    }
}
```

## Important concepts

| Concept | Meaning |
|---|---|
| Array | A collection of elements of the same data type stored in contiguous memory. |
| Static allocation | Uses a fixed-size array declared in the program. |
| Dynamic allocation | Requests memory at runtime using `malloc()`. |
| `realloc()` | Changes the size of a previously allocated memory block. |
| Insert by position | Inserts a value at a specified 1-based position and shifts later elements right. |
| Delete by position | Removes the value at a specified position and shifts later elements left. |
| Insert by key | Finds the first occurrence of a key and inserts a new value immediately after it. |
| Delete by key | Finds and removes the first occurrence of a key. |
| Insert by order | Inserts a value at the correct position to maintain ascending order. |
| Search by key | Finds the position of a specified value. |
| Search by position | Displays the value stored at a specified position. |
| Reverse | Reverses the order of elements in the array. |

## Algorithms

### 1. Insert by position
1. Read the position and value.
2. Check that position is from `1` to `n + 1`.
3. Check that free capacity is available.
4. Shift elements from the end toward the right, starting at the insertion position.
5. Store the new value at `a[pos - 1]`.
6. Increment `n`.

### 2. Delete by position
1. Read the position.
2. Check that position is from `1` to `n`.
3. Shift all elements after that position one place to the left.
4. Decrement `n`.

### 3. Insert by key
1. Search for the first occurrence of the key.
2. If the key is absent, display `Key not found!`.
3. Check that capacity is available.
4. Shift the elements after the key one place to the right.
5. Insert the new value immediately after the key.
6. Increment `n`.

### 4. Delete by key
1. Search for the first occurrence of the key.
2. If absent, display `Key not found!`.
3. Shift the elements after the matching key one place to the left.
4. Decrement `n`.

### 5. Insert by order
1. Check that the existing array is sorted in ascending order.
2. Check that capacity is available.
3. Start from the last element.
4. Shift every element greater than the new value one position to the right.
5. Insert the new value in the empty position.
6. Increment `n`.

### 6. Search by key
1. Read the key.
2. Compare it with each element from index `0` to `n - 1`.
3. If found, print its 1-based position.
4. Otherwise, print `Key not found!`.

### 7. Search by position
1. Read the position.
2. Validate that it is between `1` and `n`.
3. Print `a[pos - 1]`.

### 8. Reverse the contents
1. Set `i = 0`.
2. Swap `a[i]` with `a[n - 1 - i]`.
3. Increment `i`.
4. Continue while `i < n / 2`.

## Dry run – major insertion and deletion operations

Start with:

`Array = [10, 20, 30, 40]`

| Operation | Explanation | Result |
|---|---|---|
| Insert by position: position 2, value 15 | Shift 20, 30 and 40 right; place 15 at position 2 | `[10, 15, 20, 30, 40]` |
| Insert by key: key 20, value 25 | Insert 25 immediately after the first 20 | `[10, 15, 20, 25, 30, 40]` |
| Delete by key: 30 | Remove the first 30 and shift later values left | `[10, 15, 20, 25, 40]` |
| Delete by position: position 1 | Remove the first element | `[15, 20, 25, 40]` |

## Dry run – insert by order

Start with an array already sorted in ascending order:

`[10, 20, 30, 40]`

Insert value `25`.

1. Compare from the last element: `40 > 25`, shift 40 right.
2. `30 > 25`, shift 30 right.
3. `20 > 25` is false, so stop.
4. Insert 25 after 20.

Result:

`[10, 20, 25, 30, 40]`

**Important:** Insert by order assumes the existing array is already in ascending order. The program checks this condition and refuses the operation if the array is not sorted.

## Dry run – reverse

Before:

`[10, 20, 30, 40, 50]`

| Swap | Array |
|---|---|
| Swap first and last | `[50, 20, 30, 40, 10]` |
| Swap second and fourth | `[50, 40, 30, 20, 10]` |
| Middle element remains unchanged | `[50, 40, 30, 20, 10]` |

## Sample output

```text
Choose Memory Allocation:
1. Static Memory Allocation
2. Dynamic Memory Allocation
Enter your choice: 1

Enter number of elements: 4
Enter 4 elements:
10 20 30 40

----- ARRAY OPERATIONS -----
1. Insert by Position
2. Delete by Position
3. Insert by Key (after first matching key)
4. Delete by Key
5. Insert by Order (ascending)
6. Search by Key
7. Search by Position
8. Reverse the Contents
9. Display
10. Exit
Enter your choice: 1
Enter position: 2
Enter value: 15
Element inserted successfully.

----- ARRAY OPERATIONS -----
...
Enter your choice: 9
Array: 10 15 20 30 40

----- ARRAY OPERATIONS -----
...
Enter your choice: 10
Program terminated.
```

## Compile and run

### GCC (Linux / macOS / Windows with MinGW)

```bash
gcc 4_array_operations_static_dynamic.c -o array_operations
./array_operations
```

On Windows Command Prompt:

```bat
gcc 4_array_operations_static_dynamic.c -o array_operations.exe
array_operations.exe
```

## Five viva questions with answers

**1. What is the difference between static and dynamic memory allocation in this program?**  
Static allocation uses a fixed array of 100 integers. Dynamic allocation obtains memory at runtime using `malloc()` and can expand the allocated block using `realloc()`.

**2. What is the difference between insertion by position and insertion by key?**  
Insertion by position uses a specified index position. Insertion by key first searches for a value and inserts the new value immediately after the first matching key.

**3. What is the purpose of `realloc()`?**  
`realloc()` changes the size of a previously allocated memory block. This program uses it to expand the dynamic array when an insertion needs additional capacity.

**4. What is the condition for insertion by order?**  
The existing array must already be sorted in ascending order. The new value is placed where it belongs so that the array remains sorted.

**5. How is an array reversed without using another array?**  
The program swaps the first element with the last, the second with the second-last, and continues until it reaches the middle.

## Notes and limitations

- Static mode supports a maximum of 100 elements.
- Dynamic mode grows its allocated capacity when an insertion requires more room.
- Positions are 1-based in the menu and are converted to 0-based array indexes internally.
- Insert by key inserts after the first matching occurrence; delete by key removes the first matching occurrence.
- Insert by order requires the current array to be sorted in ascending order. Other operations, especially arbitrary insertion or reversing, may make it unsorted.
- The uploaded source resized dynamic memory before validating some operations and assigned `realloc()` directly to the original pointer. This version validates the operation first where applicable, uses a temporary pointer for safe resizing, and checks allocation results.
