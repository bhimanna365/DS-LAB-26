# 1A POINTER CHAIN

## A. Original Question
Create 3 pointers called P1, P2, P3 and an integer variable X where P1 points to P2, P2 points to P3 and P3 points to X. Demonstrate how to read and retrieve the value of X using P1, P2 and P3.

## B. Source Code
This is the complete program source code for this question. The code and all documentation are intentionally kept together in this single file.

```c
/*
 * Question 1a:
 * Create pointers P1, P2, P3 and integer X such that P1 points to P2,
 * P2 points to P3, and P3 points to X. Retrieve X using the pointer chain.
 */
#include <stdio.h>

int main(void)
{
    int X = 100;

    int *P3 = &X;       /* P3 stores the address of X. */
    int **P2 = &P3;     /* P2 stores the address of P3. */
    int ***P1 = &P2;    /* P1 stores the address of P2. */

    int retrieved_X = ***P1;

    printf("The value of X is: %d\n", X);
    printf("The value of X retrieved using P1, P2 and P3 is: %d\n",
           retrieved_X);

    return 0;
}
```

## C. Expected Output
### Sample input
```text
No input is required.
```
### Expected output
```text
The value of X is: 100
The value of X retrieved using P1, P2 and P3 is: 100
```

> This is a logically derived sample output, not a claim that the original PDF included this exact run. The program should be compiled and run with the shown input to verify it in your environment.

## D. Program Logic Explanation
**Basic concept:** A chain of pointers (multiple levels of indirection).

### Question requirement
Build a three-level pointer chain ending at the integer X, then obtain X by dereferencing the chain.

### Variables
`X` stores 100. `P3` is an `int *` and points to X. `P2` is an `int **` and points to P3. `P1` is an `int ***` and points to P2. `retrieved_X` stores the value obtained through the chain.

### Pointer setup
`P3 = &X` stores X's address. `P2 = &P3` stores P3's address. `P1 = &P2` stores P2's address. The `&` operator obtains an address.

### Retrieval
`***P1` dereferences P1 to reach P2, then P3, and finally the integer X. Three `*` operators are required because there are three pointer levels.

### Output
Both print statements display 100: the first reads X directly and the second reads it through the pointer chain.

## E. Algorithm

1. Start.
2. Declare integer X and initialize it to 100.
3. Declare P3 and make it point to X.
4. Declare P2 and make it point to P3.
5. Declare P1 and make it point to P2.
6. Evaluate `***P1` and store the result in `retrieved_X`.
7. Print X and the retrieved value.
8. Stop.

## F. Five Important Viva Questions

### 1. What is a pointer?
A pointer is a variable that stores the memory address of another variable.

### 2. What does the address-of operator `&` do?
It returns the memory address of its operand.

### 3. What does the dereference operator `*` do?
It accesses the value stored at the address held by a pointer.

### 4. What is a triple pointer?
A triple pointer is a pointer to a double pointer; it is declared using three asterisks, as in `int ***P1`.

### 5. Why is `***P1` used here?
P1 points to P2, P2 points to P3, and P3 points to X, so three dereferences are needed to obtain X's integer value.

## Important Corrections and Verification Notes
The pointer chain in the supplied program was logically correct. The code is formatted consistently and uses `int main(void)`.
