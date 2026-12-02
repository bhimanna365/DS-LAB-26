# 1D TWO DIMENSIONAL ARRAY POINTER

## A. Original Question
Create a pointer to two-dimensional array of integers. Write functions Read (P) and Display (P) to read and display the contents using pointer.

## B. Source Code
The following code is identical to the separate source file.

```c
/*
 * Question 1d:
 * Use a pointer to a two-dimensional integer array and Read/Display
 * functions to input and print its elements using pointer arithmetic.
 */
#include <stdio.h>

#define ROWS 3
#define COLS 4

void Read(int (*P)[COLS])
{
    printf("Enter %d x %d integer values:\n", ROWS, COLS);

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (scanf("%d", (*(P + i) + j)) != 1)
            {
                printf("Invalid input.\n");
                return;
            }
        }
    }
}

void Display(const int (*P)[COLS])
{
    printf("\nContents of the 2D array:\n");

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            printf("%d\t", *(*(P + i) + j));
        }
        printf("\n");
    }
}

int main(void)
{
    int arr[ROWS][COLS];
    int (*ptr_to_array)[COLS] = arr;

    Read(ptr_to_array);
    Display(ptr_to_array);

    return 0;
}
```

## C. Expected Output
### Sample input
```text
Enter:
1 2 3 4
5 6 7 8
9 10 11 12
```
### Expected output
```text
Enter 3 x 4 integer values:

Contents of the 2D array:
1\t2\t3\t4\t
5\t6\t7\t8\t
9\t10\t11\t12\t
```

> This is a logically derived sample output, not a claim that the original PDF included this exact run. The program should be compiled and run with the shown input to verify it in your environment.

## D. Program Logic Explanation
**Basic concept:** Pointer to an array (row) and two-dimensional pointer arithmetic.

### Question requirement
Create a pointer suitable for a 3-by-4 integer array and use Read and Display functions to access its elements through pointers.

### Variables
`arr` is a 3-row, 4-column integer array. `ptr_to_array` points to an array of four integers (one row). `i` and `j` represent row and column positions.

### Pointer declaration
`int (*ptr_to_array)[COLS]` means a pointer to an array of COLS integers. Parentheses matter: this is not an array of pointers.

### Read function
`P + i` identifies row i. `*(P + i)` identifies that row, and `*(P + i) + j` identifies column j within it. `scanf` stores the input at that address.

### Display function
`*(*(P + i) + j)` dereferences the row and then the element address to obtain the integer value.

### Function calls
The array is passed to Read and Display through its address; the functions use the known column count to perform correct row stepping.

## E. Algorithm

1. Start.
2. Declare a 3-by-4 integer array.
3. Declare a pointer to an array of four integers and assign the array's address to it.
4. Call Read and input each element using row and column pointer arithmetic.
5. Call Display and print each element using pointer dereferencing.
6. Stop.

## F. Five Important Viva Questions

### 1. What is a two-dimensional array?
It is an array arranged in rows and columns; in C it is stored in contiguous row-major order.

### 2. What does `int (*P)[COLS]` declare?
It declares P as a pointer to an array containing COLS integers.

### 3. Why are parentheses used around `*P`?
They make P a pointer to an array; without them, the declaration would have a different meaning.

### 4. What does `*(*(P + i) + j)` access?
It accesses the integer at row i and column j.

### 5. How are two-dimensional arrays stored in C?
They are stored in row-major order, meaning all elements of one row are stored consecutively before the next row.

## Important Corrections and Verification Notes
The original pointer-to-row declaration and pointer arithmetic are retained. Input validation was added. `Display` accepts a pointer to const data because it only reads the array.
