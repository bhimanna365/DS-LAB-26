# 1E STRING CONCATENATION POINTERS

## A. Original Question
Create two pointers called PS1 and PS2 to two strings, Read the contents using pointers and also write a function StrCat (PS1, PS2) which concatenates second string to the end of first string using pointers PS1 and PS2.

## B. Source Code
The following code is identical to the separate source file.

```c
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
```

## C. Expected Output
### Sample input
```text
Enter:
Hello
World
```
### Expected output
```text
Enter the first string (no spaces): Hello
Enter the second string (no spaces): World

Original String 1: Hello
Original String 2: World

Concatenated String (PS1): HelloWorld
```

> This is a logically derived sample output, not a claim that the original PDF included this exact run. The program should be compiled and run with the shown input to verify it in your environment.

## D. Program Logic Explanation
**Basic concept:** C strings, character pointers, null terminators, and pointer-based concatenation.

### Question requirement
Read two strings using PS1 and PS2, then append the characters of the second string to the end of the first.

### Variables
`str1` is the destination buffer with 100 bytes. `str2` stores up to 49 input characters plus the null terminator. `PS1` points to str1 and `PS2` points to str2. `length` tracks the current destination position.

### Reading
`scanf("%99s", PS1)` and `scanf("%49s", PS2)` limit input width so each string fits in its buffer. These formats read one word and do not accept embedded spaces.

### Finding the end
`StrCat` advances through the first string until its null terminator is found. The capacity check prevents scanning beyond the destination buffer.

### Appending
The function copies each character pointed to by PS2 into the next free position in PS1, then advances PS2. It checks that there is room for both the character and the final null terminator.

### Terminating
`PS1[length] = '\0'` marks the end of the combined C string. Without this character, printing the result as a string would not be safe.

### Result
The first buffer contains its original characters followed by the second string's characters.

## E. Algorithm

1. Start.
2. Declare two character arrays with sufficient capacity.
3. Make PS1 point to the first array and PS2 point to the second array.
4. Read both strings using width-limited input.
5. Call StrCat with PS1, PS2 and the capacity of the destination buffer.
6. In StrCat, find the null terminator at the end of the first string.
7. Copy characters from the second string to the first, checking available space.
8. Append the final null terminator.
9. Display the concatenated first string and stop.

## F. Five Important Viva Questions

### 1. What is a string in C?
A string is a sequence of characters terminated by the null character `\0`.

### 2. What do PS1 and PS2 store?
They are character pointers that store the addresses of the first and second character arrays.

### 3. What is the purpose of the null terminator?
It marks where a C string ends and tells string-processing functions when to stop.

### 4. Why is a width limit used in `scanf`?
It limits the number of input characters stored, helping prevent writing beyond the destination array.

### 5. Why does StrCat check destination capacity?
Appending without enough space can write outside the array and cause undefined behavior; the check prevents that overflow.

## Important Corrections and Verification Notes
The supplied code used unbounded `%s` input and did not check whether the first array had enough room for the appended text. Width-limited input and a destination-capacity check were added. The function retains pointer-based character copying; its third capacity argument is an added safety parameter. Input is one word per string, as with the original `%s` approach.
