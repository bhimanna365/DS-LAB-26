/*
 * Question 1e:
 * Read two strings through pointers and concatenate the second string
 * to the end of the first string using pointer traversal.
 */
#include <stdio.h>
#include <stddef.h>

#define STR1_CAPACITY 100
#define STR2_CAPACITY 50

int StrCat(char *PS1, const char *PS2, size_t capacity)
{
    size_t length = 0;

    /* Find the end of the first string without exceeding its capacity. */
    while (length < capacity && PS1[length] != '\0')
    {
        length++;
    }

    if (length == capacity)
    {
        return 0; /* The first buffer is not null-terminated within capacity. */
    }

    /* Copy PS2 to the end of PS1, leaving room for the null character. */
    while (*PS2 != '\0')
    {
        if (length + 1 >= capacity)
        {
            return 0; /* Not enough space for another character and '\0'. */
        }

        PS1[length] = *PS2;
        length++;
        PS2++;
    }

    PS1[length] = '\0';
    return 1;
}

int main(void)
{
    char str1[STR1_CAPACITY];
    char str2[STR2_CAPACITY];

    char *PS1 = str1;
    char *PS2 = str2;

    printf("Enter the first string (no spaces): ");
    if (scanf("%99s", PS1) != 1)
    {
        printf("Invalid first string.\n");
        return 1;
    }

    printf("Enter the second string (no spaces): ");
    if (scanf("%49s", PS2) != 1)
    {
        printf("Invalid second string.\n");
        return 1;
    }

    printf("\nOriginal String 1: %s\n", PS1);
    printf("Original String 2: %s\n", PS2);

    if (!StrCat(PS1, PS2, sizeof(str1)))
    {
        printf("Concatenation failed: first string buffer is too small.\n");
        return 1;
    }

    printf("\nConcatenated String (PS1): %s\n", PS1);

    return 0;
}
