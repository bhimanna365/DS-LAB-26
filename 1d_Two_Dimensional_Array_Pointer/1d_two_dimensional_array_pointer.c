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
