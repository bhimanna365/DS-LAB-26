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
