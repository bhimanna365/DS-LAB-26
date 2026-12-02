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
