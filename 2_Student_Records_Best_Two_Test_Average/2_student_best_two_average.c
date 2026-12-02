#include <stdio.h>
#include <stdlib.h>

#define NAME_LENGTH 30

struct Student
{
    char Name[NAME_LENGTH];
    int Reg_no;
    float marks[3];
    float average_marks;
};

/* Function to read student information */
void readStudents(struct Student *p, int n)
{
    int i, j;

    for (i = 0; i < n; i++)
    {
        printf("\nEnter details of Student %d\n", i + 1);

        printf("Name: ");
        if (scanf("%29s", (p + i)->Name) != 1)
        {
            printf("\nInvalid name input.");
            exit(EXIT_FAILURE);
        }

        printf("Register Number: ");
        if (scanf("%d", &(p + i)->Reg_no) != 1)
        {
            printf("\nInvalid register number.");
            exit(EXIT_FAILURE);
        }

        printf("Enter marks in 3 tests:\n");
        for (j = 0; j < 3; j++)
        {
            printf("Test %d: ", j + 1);
            if (scanf("%f", &(p + i)->marks[j]) != 1)
            {
                printf("\nInvalid marks input.");
                exit(EXIT_FAILURE);
            }
        }

        (p + i)->average_marks = 0.0f;
    }
}

/* Function to calculate average of best two marks */
void calculateAverage(struct Student *p, int n)
{
    int i;
    float m1, m2, m3, sum;

    for (i = 0; i < n; i++)
    {
        m1 = (p + i)->marks[0];
        m2 = (p + i)->marks[1];
        m3 = (p + i)->marks[2];

        /* Find the sum of the best two marks */
        if (m1 <= m2 && m1 <= m3)
            sum = m2 + m3;
        else if (m2 <= m1 && m2 <= m3)
            sum = m1 + m3;
        else
            sum = m1 + m2;

        (p + i)->average_marks = sum / 2.0f;
    }
}

/* Function to display student information */
void displayStudents(struct Student *p, int n)
{
    int i;

    printf("\n----------- STUDENT INFORMATION -----------\n");

    for (i = 0; i < n; i++)
    {
        printf("\nStudent %d\n", i + 1);
        printf("Name : %s\n", (p + i)->Name);
        printf("Register No. : %d\n", (p + i)->Reg_no);
        printf("Test 1 Marks : %.2f\n", (p + i)->marks[0]);
        printf("Test 2 Marks : %.2f\n", (p + i)->marks[1]);
        printf("Test 3 Marks : %.2f\n", (p + i)->marks[2]);
        printf("Average (Best 2): %.2f\n",
               (p + i)->average_marks);
    }
}

int main(void)
{
    struct Student *p;
    int n, choice;
    int studentsRead = 0;
    int averageCalculated = 0;

    printf("Enter number of students: ");
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("\nNumber of students must be a positive integer.\n");
        return EXIT_FAILURE;
    }

    /* Dynamic memory allocation for an array of structures */
    p = malloc((size_t)n * sizeof(struct Student));
    if (p == NULL)
    {
        printf("Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    do
    {
        printf("\n========== MENU ==========\n");
        printf("1. Read student information\n");
        printf("2. Calculate average of best two tests\n");
        printf("3. Display student information\n");
        printf("4. Exit\n");
        printf("==========================\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid menu input!\n");
            free(p);
            return EXIT_FAILURE;
        }

        switch (choice)
        {
            case 1:
                readStudents(p, n);
                studentsRead = 1;
                averageCalculated = 0;
                break;

            case 2:
                if (!studentsRead)
                {
                    printf("\nPlease read student information first.\n");
                }
                else
                {
                    calculateAverage(p, n);
                    averageCalculated = 1;
                    printf("\nAverage calculated successfully.\n");
                }
                break;

            case 3:
                if (!studentsRead)
                {
                    printf("\nPlease read student information first.\n");
                }
                else if (!averageCalculated)
                {
                    printf("\nPlease calculate the average before displaying student information.\n");
                }
                else
                {
                    displayStudents(p, n);
                }
                break;

            case 4:
                printf("\nExiting program...\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }
    } while (choice != 4);

    /* Free dynamically allocated memory */
    free(p);

    return 0;
}
