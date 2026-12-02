# Program 2 – Student Information and Best Two Test Average

## Original question

**Program 2:** Define a structure called `Student` with the members: `Name`, `Reg_no`, marks in 3 tests and `average_marks`. Develop a menu-driven program to perform the following by writing separate function for each operation:

a) Read information of N students.  
b) Display students' information.  
c) Calculate the average of the best two test marks of each student.

**Note:** Allocate memory dynamically and illustrate the use of pointer to an array of structure.

## Source program

The complete executable C program is also available separately as `2_student_best_two_average.c`.

## What the program does

The program defines a `struct Student` containing:
- `Name` – student name.
- `Reg_no` – registration number.
- `marks[3]` – marks in three tests.
- `average_marks` – average of the best two test marks.

It dynamically allocates memory for `N` students using `malloc()`. A pointer to the first structure in this allocated array is passed to separate functions for reading, calculating and displaying student information.

## Complete C code

```c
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
```

## Important concepts

| Concept | Meaning |
|---|---|
| Structure | A user-defined data type that groups related variables of different types. |
| `struct Student` | Structure containing a student's name, register number, three test marks and average. |
| Array of structures | A collection of Student records stored one after another. |
| Structure pointer | A pointer that stores the address of a structure. |
| Dynamic allocation | Memory requested at runtime using `malloc()`. |
| `p + i` | Points to the `i`th student structure in the allocated array. |
| `(p + i)->Name` | Accesses the `Name` member of the `i`th student. |
| `free(p)` | Releases the dynamically allocated array after use. |

## Algorithm

### 1. Main function
1. Read the number of students `N`.
2. Check that `N` is positive.
3. Allocate memory for `N` structures using `malloc(N * sizeof(struct Student))`.
4. Check whether memory allocation succeeded.
5. Display the menu repeatedly until the user selects Exit.
6. Call the appropriate function for each menu operation.
7. Release allocated memory using `free(p)` before exiting.

### 2. Read student information – `readStudents()`
1. Repeat for each student from `0` to `N - 1`.
2. Read the student's name.
3. Read the registration number.
4. Read marks in Test 1, Test 2 and Test 3.
5. Initialize `average_marks` to zero until the average is calculated.

### 3. Calculate average of best two marks – `calculateAverage()`
For each student:
1. Store the three marks in `m1`, `m2` and `m3`.
2. Find the smallest mark.
3. Exclude the smallest mark from the total.
4. Divide the sum of the remaining two marks by `2`.
5. Store the result in `average_marks`.

The conditions are:

- If `m1` is the smallest, `sum = m2 + m3`.
- Else if `m2` is the smallest, `sum = m1 + m3`.
- Otherwise, `sum = m1 + m2`.

Finally:

`average_marks = sum / 2`

### 4. Display student information – `displayStudents()`
1. Traverse the array of structures.
2. Display each student's name and registration number.
3. Display all three test marks.
4. Display the calculated average of the best two marks.

## Dry run – finding the best two marks

Suppose a student has these marks:

| Test | Marks |
|---|---:|
| Test 1 (`m1`) | 65 |
| Test 2 (`m2`) | 80 |
| Test 3 (`m3`) | 90 |

**Step 1 – Compare the marks**

The smallest mark is `65`.

**Step 2 – Exclude the smallest mark**

Best two marks = `80` and `90`.

**Step 3 – Add the best two marks**

`sum = 80 + 90 = 170`

**Step 4 – Calculate the average**

`average_marks = 170 / 2 = 85`

**Final result: 85.00**

## Sample output

```text
Enter number of students: 2

========== MENU ==========
1. Read student information
2. Calculate average of best two tests
3. Display student information
4. Exit
==========================
Enter your choice: 1

Enter details of Student 1
Name: Ravi
Register Number: 101
Enter marks in 3 tests:
Test 1: 65
Test 2: 80
Test 3: 90

Enter details of Student 2
Name: Anu
Register Number: 102
Enter marks in 3 tests:
Test 1: 75
Test 2: 70
Test 3: 85

========== MENU ==========
1. Read student information
2. Calculate average of best two tests
3. Display student information
4. Exit
==========================
Enter your choice: 2

Average calculated successfully.

========== MENU ==========
1. Read student information
2. Calculate average of best two tests
3. Display student information
4. Exit
==========================
Enter your choice: 3

----------- STUDENT INFORMATION -----------

Student 1
Name : Ravi
Register No. : 101
Test 1 Marks : 65.00
Test 2 Marks : 80.00
Test 3 Marks : 90.00
Average (Best 2): 85.00

Student 2
Name : Anu
Register No. : 102
Test 1 Marks : 75.00
Test 2 Marks : 70.00
Test 3 Marks : 85.00
Average (Best 2): 80.00

========== MENU ==========
1. Read student information
2. Calculate average of best two tests
3. Display student information
4. Exit
==========================
Enter your choice: 4

Exiting program...
```

## Compile and run

### GCC (Linux / macOS / Windows with MinGW)

```bash
gcc 2_student_best_two_average.c -o student
./student
```

On Windows Command Prompt:

```bat
gcc 2_student_best_two_average.c -o student.exe
student.exe
```

## Five viva questions with answers

**1. What is a structure in C?**  
A structure is a user-defined data type that groups related variables, possibly of different data types, under one name.

**2. Why is dynamic memory allocation used in this program?**  
The number of students `N` is entered at runtime. `malloc()` allocates enough memory for that many Student structures.

**3. What is a pointer to an array of structures?**  
The pointer `p` stores the address of the first element in the dynamically allocated array of Student structures. `p + i` refers to the `i`th student.

**4. How is the average of the best two test marks calculated?**  
The program identifies the smallest of the three marks, excludes it, adds the other two marks and divides their sum by 2.

**5. Why is `free(p)` used?**  
`free(p)` releases the memory allocated by `malloc()`, preventing the program from leaving that allocated memory unreleased after it finishes.

## Notes and limitations

- The program accepts a positive number of students.
- The name input uses `%29s`, so it reads a single word (names containing spaces are not supported by this version).
- No maximum or minimum mark range is imposed because the original question does not specify one.
- Read student information before calculating the averages.
- Calculate the averages before selecting Display; the menu checks this sequence to avoid showing an uncalculated average.
- The original best-two calculation logic is preserved: the smallest of the three marks is excluded.
- Input validation and safer name-width handling have been added while preserving the required structure, pointer arithmetic, dynamic allocation and separate functions.
