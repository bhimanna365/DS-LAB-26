# Question 9b – Infix to Prefix Conversion and Prefix Evaluation Using Stack

## A. Original Question

**9b.** Menu-Driven C Program to Convert Infix Expression to Prefix and Evaluate the Prefix Expression.

## B. Source Code

The complete executable C program is also supplied separately as `9b_infix_to_prefix_evaluation.c`.

```c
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
```

## C. Expected Output

### Sample run 1 – Convert and evaluate `2+3*4`

**Input**
```text
1
2+3*4
2
```

**Expected output**
```text
----- MENU -----
1. Convert Infix to Prefix and Evaluate
2. Exit
Enter your choice: 1
Enter infix expression: 2+3*4
Prefix Expression: +2*34
Evaluation Result: 14

----- MENU -----
1. Convert Infix to Prefix and Evaluate
2. Exit
Enter your choice: 2
Exiting Program...
```

The supplied academic document describes the program but does not show a sample output run. The above is a logically derived example and was checked by compiling and running this implementation.

### Sample run 2 – Parentheses

**Input**
```text
1
(2+3)*4
2
```

**Expected output**
```text
Prefix Expression: *+234
Evaluation Result: 20
```

## D. Program Logic Explanation

### 1. What the question asks

The program displays a menu that allows the user to:
1. Convert an infix expression into prefix form and evaluate the resulting prefix expression.
2. Exit the program.

An **infix expression** places an operator between operands. Example: `2+3*4`.

A **prefix expression** places the operator before its operands. Example: `+2*34`.

### 2. Basic concept – Stack

A stack is a linear data structure that follows **LIFO (Last In, First Out)**. The last element inserted is the first one removed.

The program uses:
- `operatorStack[]` to temporarily store operators and parentheses during conversion.
- `valueStack[]` inside `evaluatePrefix()` to store operands and intermediate calculation results.
- `top` to track the top position of the operator stack. `top = -1` means the stack is empty.
- `valueTop` to track the top of the evaluation stack.

### 3. Operator precedence

The `precedence()` function gives each operator a priority:

| Operator | Precedence |
|---|---:|
| `^` | 3 |
| `*`, `/` | 2 |
| `+`, `-` | 1 |

An operator with higher precedence is handled before an operator with lower precedence. Parentheses control the order explicitly.

### 4. How infix-to-prefix conversion works

The conversion uses the reverse-and-convert method:

1. Copy the input infix expression.
2. Reverse the copied expression.
3. Interchange every opening parenthesis `(` with a closing parenthesis `)` and vice versa.
4. Convert the modified expression into postfix form using an operator stack.
5. Reverse the postfix result. The reversed result is the prefix expression.

The equal-precedence rule needs adjustment because the expression is processed in reverse. In this implementation, equal precedence is popped when the current operator is `^`, preserving the original operators' associativity.

### 5. Step-by-step conversion of `2+3*4`

Original infix expression:

```text
2+3*4
```

Reverse it:

```text
4*3+2
```

Convert the reversed expression into postfix:

| Scanned symbol | Action | Postfix output | Operator stack |
|---|---|---|---|
| `4` | Add operand to output | `4` | Empty |
| `*` | Push operator | `4` | `*` |
| `3` | Add operand to output | `43` | `*` |
| `+` | Pop `*`, then push `+` | `43*` | `+` |
| `2` | Add operand to output | `43*2` | `+` |
| End | Pop remaining `+` | `43*2+` | Empty |

Reverse the postfix result:

```text
43*2+  →  +2*34
```

Therefore, the prefix expression is:

```text
+2*34
```

### 6. How prefix evaluation works

The `evaluatePrefix()` function scans the prefix expression **from right to left**.

- If the scanned character is a digit, convert it to an integer using `ch - '0'` and push it onto the value stack.
- If it is an operator, pop the first value into `operand1` and the next value into `operand2`.
- Perform `operand1 operator operand2`.
- Push the result back onto the stack.
- At the end, exactly one value must remain. That value is the final answer.

The order of operands is important for subtraction and division. The first value popped is the left operand in this right-to-left prefix evaluation method.

### 7. Dry run of prefix expression `+2*34`

Scan from right to left:

| Scanned symbol | Operation | Stack (bottom → top) |
|---|---|---|
| `4` | Push 4 | `4` |
| `3` | Push 3 | `4, 3` |
| `*` | Pop 3 and 4; calculate 3 × 4 = 12 | `12` |
| `2` | Push 2 | `12, 2` |
| `+` | Pop 2 and 12; calculate 2 + 12 = 14 | `14` |

Final result:

```text
14
```

### 8. Important functions

| Function | Purpose |
|---|---|
| `isOperator()` | Checks whether a character is one of the supported operators. |
| `precedence()` | Returns the priority of an operator. |
| `push()` | Inserts an operator into the operator stack. |
| `pop()` | Removes and returns the top operator. |
| `reverseExpression()` | Reverses the expression and swaps parentheses. |
| `infixToPrefix()` | Converts infix notation into prefix notation. |
| `evaluatePrefix()` | Evaluates a prefix expression using an integer stack. |
| `main()` | Displays the menu and calls the required operations. |

## E. Algorithm

### Part 1 – Infix to Prefix Conversion

1. Start.
2. Read the infix expression.
3. Reverse the expression.
4. Interchange opening and closing parentheses.
5. Initialize the operator stack as empty.
6. Scan the reversed expression from left to right.
7. If the symbol is an operand, append it to the temporary postfix expression.
8. If the symbol is `(`, push it onto the stack.
9. If the symbol is `)`, pop operators until the matching `(` is found.
10. If the symbol is an operator, use precedence and the adjusted associativity rule to decide which operators to pop before pushing it.
11. Pop all remaining operators into the temporary postfix expression.
12. Reverse the temporary postfix expression to obtain prefix form.
13. Display the prefix expression.

### Part 2 – Prefix Evaluation

1. Initialize an integer stack as empty.
2. Scan the prefix expression from right to left.
3. If the symbol is an operand, convert it to an integer and push it.
4. If the symbol is an operator, pop the first operand and then the second operand.
5. Perform the operation in the correct order.
6. Push the result onto the stack.
7. After scanning, check that exactly one value remains.
8. Display the final result.

### Part 3 – Menu

1. Display the menu.
2. Read the user's choice.
3. If choice is 1, read the infix expression, convert it to prefix and evaluate it.
4. If choice is 2, exit the program.
5. Otherwise, display an invalid-choice message.
6. Repeat until the user selects Exit.

## F. Five Important Viva Questions

### 1. What is a prefix expression?

A prefix expression is an expression in which the operator appears before its operands. For example, `+AB` represents `A+B`.

### 2. Why is a stack used in infix-to-prefix conversion?

A stack temporarily stores operators and parentheses. It helps arrange operators according to precedence and associativity while converting the expression.

### 3. Why is the infix expression reversed during prefix conversion?

Reversing the infix expression allows the conversion to use a stack-based postfix-conversion technique. After converting the reversed expression, reversing the result produces prefix notation.

### 4. In which direction is a prefix expression evaluated?

A prefix expression is evaluated from right to left. Operands are pushed onto a stack, and when an operator is encountered, the required operands are popped and the result is pushed back.

### 5. What is the difference between infix, postfix and prefix notation?

- Infix: operator between operands, such as `A+B`.
- Postfix: operator after operands, such as `AB+`.
- Prefix: operator before operands, such as `+AB`.

## Program Execution – Compile and Run

Save the source code as `9b_infix_to_prefix_evaluation.c`.

**Compile using GCC:**
```bash
gcc 9b_infix_to_prefix_evaluation.c -o 9b_program
```

**Run on Windows:**
```bash
9b_program.exe
```

**Run on Linux/macOS:**
```bash
./9b_program
```

Choose option 1, enter an infix expression such as `2+3*4`, and observe its prefix form and evaluation result. Choose option 2 to exit.

## Important Corrections and Limitations

The uploaded academic program's reverse-expression, stack conversion, prefix evaluation and menu approach are retained. The implementation includes these corrections and safety checks:

1. Added stack overflow and underflow checks.
2. Added validation for malformed expressions and unmatched parentheses.
3. Added a final stack check so evaluation succeeds only when exactly one result remains.
4. Division by zero is reported as an evaluation error rather than returning a misleading result.
5. Preserved the adjusted equal-precedence handling for `^` required by the reverse-conversion method.
6. The program supports **single-digit numeric operands (0–9)** only. Although the supplied conversion code uses `isalnum()`, its evaluator converts digit characters to numbers and cannot evaluate alphabetic operands. This implementation consistently restricts operands to digits.
7. Spaces, multi-digit numbers, unary operators and negative exponents are not supported. Integer arithmetic results must fit within the C `int` type.
