# Question 9a – Infix to Postfix Conversion and Postfix Evaluation Using Stack

## A. Original Question

**9. a)** Menu-driven C program to convert an infix expression into a postfix expression and evaluate the postfix expression using Stack.

## B. Source Code

This is the complete C program. It is also provided separately as `9a_infix_to_postfix_evaluation.c` so it can be compiled and executed.

```c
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
```

## C. Expected Output

### Example 1 – Infix to postfix conversion

**Sample input**
```text
1
2+3*4
3
```

**Expected output**
```text
----- MENU -----
1. Infix to Postfix Conversion
2. Evaluate Postfix Expression
3. Exit
Enter your choice: 1
Enter Infix Expression: 2+3*4
Postfix Expression: 234*+

----- MENU -----
1. Infix to Postfix Conversion
2. Evaluate Postfix Expression
3. Exit
Enter your choice: 3
Exiting Program...
```

### Example 2 – Evaluate postfix expression

**Sample input**
```text
2
234*+
3
```

**Expected output**
```text
----- MENU -----
1. Infix to Postfix Conversion
2. Evaluate Postfix Expression
3. Exit
Enter your choice: 2
Enter Postfix Expression: 234*+
Result = 14

----- MENU -----
1. Infix to Postfix Conversion
2. Evaluate Postfix Expression
3. Exit
Enter your choice: 3
Exiting Program...
```

These examples follow the sample in the supplied document. The program was also compiled and run with these inputs.

## D. Program Logic Explanation

### 1. What the question asks

The program provides a menu with three choices:

1. Convert an infix expression into postfix form.
2. Evaluate a postfix expression.
3. Exit.

An **infix expression** places an operator between operands, for example `2+3*4`.

A **postfix expression** places the operator after its operands, for example `234*+`. Postfix form does not need parentheses because the order of operations is represented by the position of operators.

### 2. Basic concept – Stack

A stack follows **LIFO (Last In, First Out)**. The last item pushed onto the stack is the first item popped.

- `push`: inserts an item at the top.
- `pop`: removes and returns the top item.
- `top`: stores the index of the current top item.
- `top = -1`: represents an empty stack.

The program uses two stack structures:
- `struct Stack` stores operators and parentheses during conversion.
- `struct IntStack` stores integer operands and intermediate results during evaluation.

### 3. Variables and their purposes

| Variable | Purpose |
|---|---|
| `infix` | Stores the expression entered in infix form. |
| `postfix` | Stores the converted expression or the postfix expression to evaluate. |
| `s` | Character stack used by the conversion function. |
| `i` | Traverses the input expression. |
| `j` | Tracks the next free position in the postfix output. |
| `x` | Holds the current character being processed. |
| `a`, `b` | Store the two operands popped for an operation. |
| `result` | Stores the result of an arithmetic operation. |
| `choice` | Stores the user's menu selection. |
| `expectOperand` | Checks whether the next valid token should be an operand or an operator. |

### 4. Operator precedence

The `precedence()` function assigns priority to operators:

| Operator | Precedence |
|---|---:|
| `^` | 3 |
| `*`, `/` | 2 |
| `+`, `-` | 1 |

Higher-precedence operators are placed in the postfix output before lower-precedence operators. Parentheses control the order explicitly.

### 5. Infix-to-postfix conversion

The `infixToPostfix()` function scans the infix expression from left to right.

- If the character is a digit, it is copied to the postfix output.
- If it is `(`, it is pushed onto the operator stack.
- If it is `)`, operators are popped to the output until the matching `(` is found. The parentheses themselves are not copied.
- If it is an operator, operators with higher precedence (or equal precedence for left-associative operators) are popped first. The current operator is then pushed.
- At the end, remaining operators are popped into the postfix output.

The `^` operator is treated as right-associative. Therefore, an operator of equal precedence is not popped when the current operator is `^`.

### 6. Step-by-step conversion of `2+3*4`

| Scanned symbol | Action | Postfix output | Operator stack (bottom → top) |
|---|---|---|---|
| `2` | Copy operand | `2` | Empty |
| `+` | Push operator | `2` | `+` |
| `3` | Copy operand | `23` | `+` |
| `*` | Push because `*` has higher precedence than `+` | `23` | `+`, `*` |
| `4` | Copy operand | `234` | `+`, `*` |
| End | Pop `*`, then `+` | `234*+` | Empty |

So the postfix expression is `234*+`.

### 7. Postfix evaluation

The `evaluatePostfix()` function scans the postfix expression from left to right.

- If the character is a digit, its numeric value is pushed onto the integer stack. `x - '0'` converts a digit character such as `'4'` into the integer `4`.
- If the character is an operator, the function pops the second operand into `b`, then the first operand into `a`.
- It performs `a operator b` and pushes the result back onto the stack.
- At the end, a valid expression must leave exactly one value on the stack. That value is the answer.

**Why is the pop order important?** For subtraction and division, `a - b` is not the same as `b - a`. The first pop is the right operand, and the second pop is the left operand.

### 8. Step-by-step evaluation of `234*+`

| Scanned symbol | Action | Stack (bottom → top) |
|---|---|---|
| `2` | Push 2 | `2` |
| `3` | Push 3 | `2, 3` |
| `4` | Push 4 | `2, 3, 4` |
| `*` | Pop 4 and 3; calculate 3 × 4 = 12; push 12 | `2, 12` |
| `+` | Pop 12 and 2; calculate 2 + 12 = 14; push 14 | `14` |

The final stack contains one value, **14**, so the program displays `Result = 14`.

### 9. Menu operation

The `do...while` loop displays the menu repeatedly until the user chooses option 3. The `switch` statement selects the requested operation. An unsupported menu number displays `Invalid Choice!`.

## E. Algorithm

### Part 1 – Infix to Postfix Conversion

1. Start.
2. Read the infix expression.
3. Initialize the operator stack as empty and the postfix output as empty.
4. Scan the infix expression from left to right.
5. If the symbol is an operand, append it to postfix.
6. If the symbol is `(`, push it onto the stack.
7. If the symbol is `)`, pop operators to postfix until `(` is found, then discard the `(`.
8. If the symbol is an operator, pop operators of higher precedence (and equal precedence when the current operator is left-associative), then push the current operator.
9. After scanning, pop all remaining operators to postfix.
10. Display the postfix expression.

### Part 2 – Postfix Evaluation

1. Read the postfix expression.
2. Initialize the integer stack as empty.
3. Scan the postfix expression from left to right.
4. If the symbol is an operand, convert it to an integer and push it.
5. If the symbol is an operator, pop the right operand and then the left operand.
6. Perform the operation and push the result.
7. After scanning, check that exactly one value remains.
8. Display that value as the result.

### Part 3 – Menu

1. Display the menu.
2. Read the user's choice.
3. Execute conversion, evaluation, or exit according to the choice.
4. Repeat until the user selects Exit.

## F. Five Important Viva Questions

### 1. What is a stack, and which principle does it follow?

A stack is a linear data structure in which insertion and deletion take place at one end called the top. It follows LIFO (Last In, First Out).

### 2. What is the difference between infix and postfix expressions?

In infix notation, the operator is written between operands, such as `A+B`. In postfix notation, the operator is written after the operands, such as `AB+`.

### 3. Why is a stack used in infix-to-postfix conversion?

A stack temporarily stores operators and parentheses. It helps arrange operators according to precedence and associativity while scanning the infix expression.

### 4. Why are two operands popped when evaluating a postfix operator?

A binary operator needs two operands. The first popped value is the right operand (`b`), and the second popped value is the left operand (`a`). The operation is performed as `a operator b`.

### 5. What is operator precedence, and why is it important?

Operator precedence determines which operator is applied first. For example, multiplication has higher precedence than addition, so `2+3*4` is converted to `234*+` and evaluates to 14.

## Program Execution – Compile and Run

Save the source file as `9a_infix_to_postfix_evaluation.c`.

**Compile using GCC:**
```bash
gcc 9a_infix_to_postfix_evaluation.c -o 9a_program
```

**Run on Windows:**
```bash
9a_program.exe
```

**Run on Linux/macOS:**
```bash
./9a_program
```

Choose menu option 1 to convert an infix expression, option 2 to evaluate a postfix expression, and option 3 to exit.

## Important Corrections and Limitations

The supplied program's basic stack-based approach and menu are preserved, with safety and correctness improvements:

1. Added checks for invalid expressions, stack underflow, and stack overflow.
2. Added a check for unmatched parentheses and malformed operator/operand order.
3. Added a final-stack check so postfix evaluation succeeds only when exactly one result remains.
4. Preserved the division-by-zero check and made it report failure without returning a misleading numeric result.
5. Corrected equal-precedence handling for `^`, which is right-associative. The original `>=` condition treated it as left-associative.
6. The academic program processes **single-digit operands only** (0–9), does not support spaces inside expressions or unary operators, and uses integer arithmetic. Exponent operands must be non-negative. Keep calculation results within the range of the C `int` type.

The sample `2+3*4` → `234*+` → `14` is the same example shown in the uploaded academic document.
