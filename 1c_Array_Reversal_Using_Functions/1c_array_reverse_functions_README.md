# 1C ARRAY REVERSE FUNCTIONS

## A. Original Question
Create a pointer to an integer array and pass this as parameter to a function called Reverse which reverses the array contents using pointer. Write different functions called Read (P) to read the array elements using pointer P and Display (P) to display the array contents using P before and after reverse.

## B. Source Code
The following code is identical to the separate source file.

```c
/*
 * Question 1c:
 * Use Read, Display and Reverse functions to read, display and reverse
 * a dynamically allocated integer array using pointers.
 */
#include <stdio.h>
#include <stdlib.h>

void Read(int *P, int size)
{
    printf("Enter %d integer elements:\n", size);

    for (int i = 0; i < size; i++)
    {
        if (scanf("%d", P + i) != 1)
        {
            printf("Invalid input.\n");
            exit(EXIT_FAILURE);
        }
    }
}

void Display(const int *P, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%d ", *(P + i));
    }
    printf("\n");
}

void Reverse(int *P, int size)
{
    int *start = P;
    int *end = P + size - 1;

    while (start < end)
    {
        int temp = *start;
        *start = *end;
        *end = temp;

        start++;
        end--;
    }
}

int main(void)
{
    int arr_size;

    printf("Enter the size of the array: ");
    if (scanf("%d", &arr_size) != 1 || arr_size <= 0)
    {
        printf("Array size must be a positive integer.\n");
        return 1;
    }

    int *arr_ptr = malloc((size_t)arr_size * sizeof(*arr_ptr));
    if (arr_ptr == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    Read(arr_ptr, arr_size);

    printf("Array before reverse: ");
    Display(arr_ptr, arr_size);

    Reverse(arr_ptr, arr_size);

    printf("Array after reverse: ");
    Display(arr_ptr, arr_size);

    free(arr_ptr);
    arr_ptr = NULL;

    return 0;
}
```

## C. Expected Output
### Sample input
```text
Enter:
5
10 20 30 40 50
```
### Expected output
```text
Enter the size of the array: 5
Enter 5 integer elements:
10 20 30 40 50
Array before reverse: 10 20 30 40 50 
Array after reverse: 50 40 30 20 10
```

> This is a logically derived sample output, not a claim that the original PDF included this exact run. The program should be compiled and run with the shown input to verify it in your environment.

## D. Program Logic Explanation
**Basic concept:** Passing pointers to functions, dynamic memory allocation, and in-place array reversal.

### Question requirement
Use three separate functions: Read obtains the values, Display prints them, and Reverse reverses the same array through a pointer.

### Variables
`arr_size` stores the number of elements. `arr_ptr` points to dynamically allocated integer storage. In `Reverse`, `start` and `end` point to the first and last elements; `temp` temporarily holds a value during swapping.

### Memory allocation
`malloc((size_t)arr_size * sizeof(*arr_ptr))` requests enough memory for arr_size integers. The returned pointer is checked against NULL before use.

### Read function
`Read(arr_ptr, arr_size)` passes the first element's address and the count. `P + i` identifies each element's address for `scanf`.

### Display function
`Display` receives a pointer and count. `*(P + i)` reads each element without using array-index notation.

### Reverse function
`start` begins at the first element and `end` at the last. While they have not met or crossed, their values are swapped. The pointers then move inward. This reverses the array in place.

### Cleanup
`free(arr_ptr)` releases the allocated memory. Setting the pointer to NULL prevents it from retaining the old address.

## E. Algorithm

1. Start.
2. Read the array size and ensure it is positive.
3. Allocate memory for the required number of integers and check allocation success.
4. Call `Read` to accept all elements through pointer P.
5. Call `Display` to show the original array.
6. Call `Reverse` to swap values from the two ends while the pointers move inward.
7. Call `Display` to show the reversed array.
8. Free the allocated memory and stop.

## F. Five Important Viva Questions

### 1. Why is `malloc()` used?
It allocates a requested number of bytes dynamically at runtime and returns a pointer to the allocated memory.

### 2. Why must the return value of `malloc()` be checked?
Allocation can fail; on failure, `malloc()` returns NULL. The program must not dereference a NULL pointer.

### 3. How is an array passed to a function in this program?
The address of its first element is passed as an integer pointer, along with the array size.

### 4. Why are two pointers used in `Reverse()`?
One pointer starts at the beginning and the other at the end, allowing corresponding elements to be swapped while moving inward.

### 5. What is the purpose of `free()`?
It releases dynamically allocated memory so that it can be reused and avoids a memory leak.

## Important Corrections and Verification Notes
The supplied code used `malloc()` and `free()` but omitted `<stdlib.h>`, which declares them. That header is included. A positive-size check and input validation were added. The original pointer-based two-end swapping method is preserved.
