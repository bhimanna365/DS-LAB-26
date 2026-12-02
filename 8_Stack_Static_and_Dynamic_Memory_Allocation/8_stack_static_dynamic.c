#include <stdio.h>
#include <stdlib.h>

#define MAX 5

struct Stack {
    int a[MAX];
    int *p;
    int top;
    int size;
    int choice;
};

/* Read an integer safely. */
int readInt(int *value) {
    if (scanf("%d", value) != 1) {
        printf("Invalid input. Please enter an integer.\n");
        return 0;
    }
    return 1;
}

/* Return the address of the active stack storage. */
int *stackArray(struct Stack *s) {
    return (s->choice == 1) ? s->a : s->p;
}

/* PUSH: add an element at the top of the stack. */
void push(struct Stack *s) {
    int x;

    if (s->top == s->size - 1) {
        printf("Stack Overflow\n");
        return;
    }

    printf("Enter element: ");
    if (!readInt(&x))
        return;

    s->top++;
    stackArray(s)[s->top] = x;
    printf("Element inserted successfully\n");
}

/* POP: remove the top element. */
void pop(struct Stack *s) {
    if (s->top == -1) {
        printf("Stack Underflow\n");
        return;
    }

    printf("Deleted element = %d\n", stackArray(s)[s->top]);
    s->top--;
}

/* PEEK: display the top element without removing it. */
void peek(struct Stack *s) {
    if (s->top == -1) {
        printf("Stack is Empty\n");
        return;
    }

    printf("Top element = %d\n", stackArray(s)[s->top]);
}

/* DISPLAY: show elements from top to bottom. */
void display(struct Stack *s) {
    int i;
    int *arr = stackArray(s);

    if (s->top == -1) {
        printf("Stack is Empty\n");
        return;
    }

    printf("Stack elements are:\n");
    for (i = s->top; i >= 0; i--)
        printf("%d\n", arr[i]);
}

int main(void) {
    struct Stack s;
    int ch;

    s.top = -1;
    s.p = NULL;

    printf("\n1. Static Memory Allocation");
    printf("\n2. Dynamic Memory Allocation");
    printf("\nEnter choice: ");

    if (!readInt(&s.choice))
        return EXIT_FAILURE;

    if (s.choice == 1) {
        s.size = MAX;
    } else if (s.choice == 2) {
        printf("Enter stack size: ");
        if (!readInt(&s.size))
            return EXIT_FAILURE;

        if (s.size <= 0) {
            printf("Stack size must be greater than zero\n");
            return EXIT_FAILURE;
        }

        s.p = malloc((size_t)s.size * sizeof *s.p);
        if (s.p == NULL) {
            printf("Memory allocation failed\n");
            return EXIT_FAILURE;
        }
    } else {
        printf("Invalid choice\n");
        return EXIT_FAILURE;
    }

    do {
        printf("\n\n----- STACK MENU -----");
        printf("\n1. PUSH");
        printf("\n2. POP");
        printf("\n3. PEEK");
        printf("\n4. DISPLAY");
        printf("\n5. EXIT");
        printf("\nEnter choice: ");

        if (!readInt(&ch))
            break;

        switch (ch) {
            case 1:
                push(&s);
                break;
            case 2:
                pop(&s);
                break;
            case 3:
                peek(&s);
                break;
            case 4:
                display(&s);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (ch != 5);

    if (s.choice == 2)
        free(s.p);

    return 0;
}
