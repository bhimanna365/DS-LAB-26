# 1B ARRAY POINTER REVERSE

## A. Original Question
Create a pointer to an integer array, Read and display the contents using pointer and also display the contents in reverse order using pointer.

## B. Source Code
The following code is identical to the separate source file.

```c
/*
 * Question 1b:
 * Read an integer array using a pointer, display it in normal order,
 * and display it in reverse order using pointer arithmetic.
 */
#include <stdio.h>

#define SIZE 5

int main(void)
{
    int arr[SIZE];
    int *ptr = arr;

    printf("Enter %d integer elements:\n", SIZE);

    for (int i = 0; i < SIZE; i++)
    {
        printf("Element %d: ", i + 1);
        if (scanf("%d", ptr + i) != 1)
        {
            printf("Invalid input.\n");
            return 1;
        }
    }

    printf("\nArray elements (normal order):\n");
    for (int i = 0; i < SIZE; i++)
    {
        printf("%d ", *(ptr + i));
    }

    printf("\n\nArray elements (reverse order):\n");
    for (int i = SIZE - 1; i >= 0; i--)
    {
        printf("%d ", *(ptr + i));
    }

    printf("\n");
    return 0;
}
```

## C. Expected Output
### Sample input
```text
Enter:
10 20 30 40 50
```
### Expected output
```text
Enter 5 integer elements:
Element 1: 10
Element 2: 20
Element 3: 30
Element 4: 40
Element 5: 50

Array elements (normal order):
10 20 30 40 50 

Array elements (reverse order):
50 40 30 20 10
```

> This is a logically derived sample output, not a claim that the original PDF included this exact run. The program should be compiled and run with the shown input to verify it in your environment.

## D. Program Logic Explanation
**Basic concept:** Array traversal using pointer arithmetic.

### Question requirement
Read five integers through a pointer, then print the elements from first to last and last to first.

### Variables
`arr` is an integer array of five elements. `ptr` stores the base address of `arr`. `i` is the loop index.

### Pointer assignment
`int *ptr = arr;` makes ptr point to the first array element. In this expression, the array name provides the address of its first element.

### Reading
`ptr + i` points to element i. `scanf` needs an address, so it stores each entered integer at that location.

### Normal display
`*(ptr + i)` dereferences the address and obtains the current element's value.

### Reverse display
The loop starts at `SIZE - 1` and decreases to zero, so the same pointer expression accesses elements in reverse order.

## E. Algorithm

1. Start.
2. Declare an integer array of five elements and point `ptr` to its first element.
3. Read five values using `scanf` and `ptr + i`.
4. Traverse from index 0 to 4 and print `*(ptr + i)`.
5. Traverse from index 4 down to 0 and print `*(ptr + i)`.
6. Stop.

## F. Five Important Viva Questions

### 1. What is the relationship between an array name and a pointer?
In most expressions, an array name converts to a pointer to its first element.

### 2. What is pointer arithmetic?
It is arithmetic on pointers that moves by multiples of the size of the pointed-to type.

### 3. What does `*(ptr + i)` represent?
It represents the value of the array element at index i.

### 4. Why does reverse traversal start at `SIZE - 1`?
Because array indexing begins at zero, so the last element of a five-element array has index four.

### 5. What is the difference between `ptr + i` and `*(ptr + i)`?
`ptr + i` is an address; `*(ptr + i)` is the value stored at that address.

## Important Corrections and Verification Notes
The original approach is retained. Input validation was added so an invalid or non-integer input is reported instead of being used as an array value.
