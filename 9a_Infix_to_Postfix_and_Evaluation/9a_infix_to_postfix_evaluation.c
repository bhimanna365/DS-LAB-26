/*
 * Question 9a:
 * Write a menu-driven C program to convert an infix expression into a
 * postfix expression and evaluate a postfix expression using stacks.
 *
 * Supported operands: single digits (0-9)
 * Supported operators: +, -, *, /, ^
 * Parentheses are supported in infix expressions.
 */
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

struct Stack
{
    char a[MAX];
    int top;
};

struct IntStack
{
    int a[MAX];
    int top;
};

int isOperator(char x)
{
    return x == '+' || x == '-' || x == '*' || x == '/' || x == '^';
}

int precedence(char x)
{
    if (x == '^')
        return 3;
    if (x == '*' || x == '/')
        return 2;
    if (x == '+' || x == '-')
        return 1;
    return 0;
}

int pushChar(struct Stack *s, char x)
{
    if (s->top >= MAX - 1)
        return 0;

    s->a[++s->top] = x;
    return 1;
}

char popChar(struct Stack *s)
{
    return s->a[s->top--];
}

/* Convert an infix expression into postfix form. */
int infixToPostfix(const char infix[], char postfix[])
{
    struct Stack s;
    int i, j = 0;
    int expectOperand = 1;

    s.top = -1;

    for (i = 0; infix[i] != '\0'; i++)
    {
        char x = infix[i];

        if (isdigit((unsigned char)x))
        {
            if (!expectOperand || j >= MAX - 1)
                return 0;

            postfix[j++] = x;
            expectOperand = 0;
        }
        else if (x == '(')
        {
            if (!expectOperand || !pushChar(&s, x))
                return 0;
        }
        else if (x == ')')
        {
            int foundOpening = 0;

            if (expectOperand)
                return 0;

            while (s.top != -1)
            {
                if (s.a[s.top] == '(')
                {
                    popChar(&s);
                    foundOpening = 1;
                    break;
                }
                if (j >= MAX - 1)
                    return 0;
                postfix[j++] = popChar(&s);
            }

            if (!foundOpening)
                return 0;

            expectOperand = 0;
        }
        else if (isOperator(x))
        {
            if (expectOperand)
                return 0;

            while (s.top != -1 && isOperator(s.a[s.top]) &&
                   (precedence(s.a[s.top]) > precedence(x) ||
                    (precedence(s.a[s.top]) == precedence(x) && x != '^')))
            {
                if (j >= MAX - 1)
                    return 0;
                postfix[j++] = popChar(&s);
            }

            if (!pushChar(&s, x))
                return 0;

            expectOperand = 1;
        }
        else
        {
            return 0;
        }
    }

    if (expectOperand)
        return 0;

    while (s.top != -1)
    {
        if (s.a[s.top] == '(')
            return 0;
        if (j >= MAX - 1)
            return 0;
        postfix[j++] = popChar(&s);
    }

    postfix[j] = '\0';
    return 1;
}

int pushInt(struct IntStack *s, int value)
{
    if (s->top >= MAX - 1)
        return 0;

    s->a[++s->top] = value;
    return 1;
}

/* Evaluate a postfix expression containing single-digit operands. */
int evaluatePostfix(const char postfix[], int *answer)
{
    struct IntStack s;
    int i;

    s.top = -1;

    for (i = 0; postfix[i] != '\0'; i++)
    {
        char x = postfix[i];

        if (isdigit((unsigned char)x))
        {
            if (!pushInt(&s, x - '0'))
                return 0;
        }
        else if (isOperator(x))
        {
            int a, b, result = 0;

            if (s.top < 1)
                return 0;

            b = s.a[s.top--];
            a = s.a[s.top--];

            switch (x)
            {
                case '+':
                    result = a + b;
                    break;

                case '-':
                    result = a - b;
                    break;

                case '*':
                    result = a * b;
                    break;

                case '/':
                    if (b == 0)
                        return -1;
                    result = a / b;
                    break;

                case '^':
                {
                    int k;

                    if (b < 0)
                        return 0;

                    result = 1;
                    for (k = 0; k < b; k++)
                        result *= a;
                    break;
                }
            }

            if (!pushInt(&s, result))
                return 0;
        }
        else
        {
            return 0;
        }
    }

    if (s.top != 0)
        return 0;

    *answer = s.a[s.top];
    return 1;
}

int main(void)
{
    char infix[MAX], postfix[MAX];
    int choice;

    do
    {
        printf("\n----- MENU -----\n");
        printf("1. Infix to Postfix Conversion\n");
        printf("2. Evaluate Postfix Expression\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid menu input.\n");
            return 1;
        }

        switch (choice)
        {
            case 1:
                printf("Enter Infix Expression: ");
                if (scanf("%99s", infix) != 1)
                {
                    printf("Unable to read expression.\n");
                    return 1;
                }

                if (infixToPostfix(infix, postfix))
                    printf("Postfix Expression: %s\n", postfix);
                else
                    printf("Invalid infix expression or expression too long.\n");
                break;

            case 2:
            {
                int result;
                int status;

                printf("Enter Postfix Expression: ");
                if (scanf("%99s", postfix) != 1)
                {
                    printf("Unable to read expression.\n");
                    return 1;
                }

                status = evaluatePostfix(postfix, &result);

                if (status == 1)
                    printf("Result = %d\n", result);
                else if (status == -1)
                    printf("Division by zero error!\n");
                else
                    printf("Invalid postfix expression.\n");
                break;
            }

            case 3:
                printf("Exiting Program...\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }
    } while (choice != 3);

    return 0;
}
