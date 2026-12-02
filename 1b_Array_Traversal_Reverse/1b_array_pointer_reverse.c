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
