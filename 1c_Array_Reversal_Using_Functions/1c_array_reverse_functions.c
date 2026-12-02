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
