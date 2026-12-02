/*
 * Question 9b:
 * Write a menu-driven C program to convert an infix expression into
 * prefix form and evaluate the prefix expression using a stack.
 *
 * Supported operands: single digits (0-9)
 * Supported operators: +, -, *, /, ^
 * Parentheses are supported in infix expressions.
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX 100

char operatorStack[MAX];
int top = -1;

int isOperator(char ch)
{
    return ch == '+' || ch == '-' || ch == '*' ||
           ch == '/' || ch == '^';
}

int precedence(char ch)
{
    if (ch == '^')
        return 3;
    if (ch == '*' || ch == '/')
        return 2;
    if (ch == '+' || ch == '-')
        return 1;
    return 0;
}

int push(char ch)
{
    if (top >= MAX - 1)
        return 0;

    operatorStack[++top] = ch;
    return 1;
}

char pop(void)
{
    return operatorStack[top--];
}

/* Reverse an expression and interchange its parentheses. */
void reverseExpression(char expression[])
{
    int i = 0;
    int j = (int)strlen(expression) - 1;

    while (i < j)
    {
        char temp = expression[i];
        expression[i] = expression[j];
        expression[j] = temp;
        i++;
        j--;
    }

    for (i = 0; expression[i] != '\0'; i++)
    {
        if (expression[i] == '(')
            expression[i] = ')';
        else if (expression[i] == ')')
            expression[i] = '(';
    }
}

/* Convert an infix expression into prefix form. */
int infixToPrefix(const char infixInput[], char prefix[])
{
    char infix[MAX];
    char postfix[MAX];
    int i, j = 0;
    int expectOperand = 1;

    if (strlen(infixInput) >= MAX)
        return 0;

    strcpy(infix, infixInput);
    reverseExpression(infix);
    top = -1;

    for (i = 0; infix[i] != '\0'; i++)
    {
        char ch = infix[i];

        if (isdigit((unsigned char)ch))
        {
            if (!expectOperand || j >= MAX - 1)
                return 0;

            postfix[j++] = ch;
            expectOperand = 0;
        }
        else if (ch == '(')
        {
            if (!expectOperand || !push(ch))
                return 0;
        }
        else if (ch == ')')
        {
            int foundOpening = 0;

            if (expectOperand)
                return 0;

            while (top != -1)
            {
                if (operatorStack[top] == '(')
                {
                    pop();
                    foundOpening = 1;
                    break;
                }

                if (j >= MAX - 1)
                    return 0;
                postfix[j++] = pop();
            }

            if (!foundOpening)
                return 0;

            expectOperand = 0;
        }
        else if (isOperator(ch))
        {
            if (expectOperand)
                return 0;

            /*
             * Because the infix expression was reversed, equal-precedence
             * handling is adjusted: pop equal precedence for '^'.
             */
            while (top != -1 && isOperator(operatorStack[top]) &&
                   (precedence(operatorStack[top]) > precedence(ch) ||
                    (precedence(operatorStack[top]) == precedence(ch) &&
                     ch == '^')))
            {
                if (j >= MAX - 1)
                    return 0;
                postfix[j++] = pop();
            }

            if (!push(ch))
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

    while (top != -1)
    {
        if (operatorStack[top] == '(' || j >= MAX - 1)
            return 0;

        postfix[j++] = pop();
    }

    postfix[j] = '\0';
    reverseExpression(postfix);
    strcpy(prefix, postfix);

    return 1;
}

/* Evaluate a prefix expression containing single-digit operands. */
int evaluatePrefix(const char prefix[], int *answer)
{
    int valueStack[MAX];
    int valueTop = -1;
    int i;

    for (i = (int)strlen(prefix) - 1; i >= 0; i--)
    {
        char ch = prefix[i];

        if (isdigit((unsigned char)ch))
        {
            if (valueTop >= MAX - 1)
                return 0;

            valueStack[++valueTop] = ch - '0';
        }
        else if (isOperator(ch))
        {
            int operand1, operand2, result = 0;
            int k;

            if (valueTop < 1)
                return 0;

            operand1 = valueStack[valueTop--];
            operand2 = valueStack[valueTop--];

            switch (ch)
            {
                case '+':
                    result = operand1 + operand2;
                    break;

                case '-':
                    result = operand1 - operand2;
                    break;

                case '*':
                    result = operand1 * operand2;
                    break;

                case '/':
                    if (operand2 == 0)
                        return -1;
                    result = operand1 / operand2;
                    break;

                case '^':
                    if (operand2 < 0)
                        return 0;

                    result = 1;
                    for (k = 0; k < operand2; k++)
                        result *= operand1;
                    break;
            }

            valueStack[++valueTop] = result;
        }
        else
        {
            return 0;
        }
    }

    if (valueTop != 0)
        return 0;

    *answer = valueStack[valueTop];
    return 1;
}

int main(void)
{
    char infix[MAX], prefix[MAX];
    int choice;

    while (1)
    {
        printf("\n----- MENU -----\n");
        printf("1. Convert Infix to Prefix and Evaluate\n");
        printf("2. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid menu input!\n");
            return 1;
        }

        switch (choice)
        {
            case 1:
            {
                int result;
                int status;

                printf("Enter infix expression: ");
                if (scanf("%99s", infix) != 1)
                {
                    printf("Unable to read expression!\n");
                    return 1;
                }

                if (!infixToPrefix(infix, prefix))
                {
                    printf("Invalid infix expression!\n");
                    break;
                }

                printf("Prefix Expression: %s\n", prefix);

                status = evaluatePrefix(prefix, &result);

                if (status == 1)
                    printf("Evaluation Result: %d\n", result);
                else if (status == -1)
                    printf("Division by zero!\n");
                else
                    printf("Unable to evaluate this prefix expression!\n");

                break;
            }

            case 2:
                printf("Exiting Program...\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
