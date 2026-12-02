# Program 3 – Time Structure: Read, Display, Update and Add

## Original question

**Program 3:** Define a structure called `Time` containing 3 integer members (`hour`, `minute`, `second`). Develop a menu-driven program with separate functions to:

a) Read (`T`) – read time.  
b) Display (`T`) – display time.  
c) Update (`T`) – update time.  
d) Add (`T1`, `T2`) – add two times.

The update function increments the time by one second and returns the new time. If seconds reach 60, seconds become zero and minutes increase by one. If minutes reach 60, minutes become zero and hours increase by one. When hours reach 24, time resets to zero. Addition must normalize the result in the same way.

**Note:** Illustrate passing a time variable to different functions using pointers.

## Source program

The complete executable C program is also available separately as `3_time_structure_update_add.c`.

## What the program does

The program defines a `Time` structure with three integer members. It uses separate functions to read, display, update and add time values.

- `readTime()` receives a pointer and reads a time.
- `displayTime()` receives a pointer to a constant time value and displays it.
- `updateTime()` receives a pointer and increments the time by one second.
- `addTimes()` receives pointers to two times, adds them and returns the normalized result.

The menu maintains two time variables, `T1` and `T2`.

## Complete C code

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Time
{
    int hour;
    int minute;
    int second;
} Time;

/* Normalize seconds, minutes and hours */
void normalizeTime(Time *t)
{
    t->minute += t->second / 60;
    t->second %= 60;

    t->hour += t->minute / 60;
    t->minute %= 60;

    t->hour %= 24;
}

/* a) Read Time */
void readTime(Time *t)
{
    printf("Enter hour: ");
    if (scanf("%d", &t->hour) != 1)
    {
        printf("\nInvalid hour input.");
        exit(EXIT_FAILURE);
    }

    printf("Enter minute: ");
    if (scanf("%d", &t->minute) != 1)
    {
        printf("\nInvalid minute input.");
        exit(EXIT_FAILURE);
    }

    printf("Enter second: ");
    if (scanf("%d", &t->second) != 1)
    {
        printf("\nInvalid second input.");
        exit(EXIT_FAILURE);
    }

    if (t->hour < 0 || t->minute < 0 || t->second < 0)
    {
        printf("\nTime values cannot be negative.");
        exit(EXIT_FAILURE);
    }

    normalizeTime(t);
}

/* b) Display Time */
void displayTime(const Time *t)
{
    printf("%02d:%02d:%02d\n", t->hour, t->minute, t->second);
}

/* c) Update Time (increment by one second) */
void updateTime(Time *t)
{
    t->second++;
    normalizeTime(t);
}

/* d) Add two times */
Time addTimes(const Time *t1, const Time *t2)
{
    Time result;

    result.second = t1->second + t2->second;
    result.minute = t1->minute + t2->minute;
    result.hour = t1->hour + t2->hour;

    normalizeTime(&result);
    return result;
}

int main(void)
{
    Time t1 = {0, 0, 0};
    Time t2 = {0, 0, 0};
    Time t_sum;
    int choice;
    int t1Ready = 0, t2Ready = 0;

    do
    {
        printf("\n--- Time Operations Menu ---\n");
        printf("1. Read Time (T1)\n");
        printf("2. Display Time (T1)\n");
        printf("3. Update Time (T1)\n");
        printf("4. Read Time (T2)\n");
        printf("5. Display Time (T2)\n");
        printf("6. Update Time (T2)\n");
        printf("7. Add Two Times (T1 + T2)\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid menu input.");
            return EXIT_FAILURE;
        }

        switch (choice)
        {
            case 1:
                printf("Reading Time T1:\n");
                readTime(&t1);
                t1Ready = 1;
                break;

            case 2:
                if (!t1Ready)
                    printf("\nPlease read T1 first.\n");
                else
                {
                    printf("Displaying Time T1: ");
                    displayTime(&t1);
                }
                break;

            case 3:
                if (!t1Ready)
                    printf("\nPlease read T1 first.\n");
                else
                {
                    printf("Updating Time T1 by one second...\n");
                    updateTime(&t1);
                    printf("New Time T1: ");
                    displayTime(&t1);
                }
                break;

            case 4:
                printf("Reading Time T2:\n");
                readTime(&t2);
                t2Ready = 1;
                break;

            case 5:
                if (!t2Ready)
                    printf("\nPlease read T2 first.\n");
                else
                {
                    printf("Displaying Time T2: ");
                    displayTime(&t2);
                }
                break;

            case 6:
                if (!t2Ready)
                    printf("\nPlease read T2 first.\n");
                else
                {
                    printf("Updating Time T2 by one second...\n");
                    updateTime(&t2);
                    printf("New Time T2: ");
                    displayTime(&t2);
                }
                break;

            case 7:
                if (!t1Ready || !t2Ready)
                {
                    printf("\nPlease read both T1 and T2 before adding.\n");
                }
                else
                {
                    printf("Adding T1 and T2...\n");
                    t_sum = addTimes(&t1, &t2);
                    printf("Sum of times: ");
                    displayTime(&t_sum);
                }
                break;

            case 0:
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}
```

## Important concepts

| Concept | Meaning |
|---|---|
| Structure | A user-defined data type that groups related variables. |
| `Time` | Structure containing `hour`, `minute` and `second`. |
| Structure pointer | A pointer that stores the address of a structure variable. |
| `Time *t` | A pointer parameter that allows a function to access or modify the original time variable. |
| `t->second` | Accesses the `second` member through a structure pointer. |
| `const Time *t` | A pointer through which the function can read, but not modify, the time structure. |
| Normalize | Convert overflowing seconds/minutes into the next unit and wrap hours at 24. |

## Algorithm

### 1. Read time – `readTime()`
1. Receive the address of a `Time` structure.
2. Read hour, minute and second.
3. Reject negative values.
4. Call `normalizeTime()` to bring the entered value into normalized form.

### 2. Normalize time – `normalizeTime()`
1. Add `second / 60` to minutes.
2. Keep the remaining seconds using `second % 60`.
3. Add `minute / 60` to hours.
4. Keep the remaining minutes using `minute % 60`.
5. Use `hour % 24` to wrap the hour into the 24-hour range.

### 3. Display time – `displayTime()`
1. Receive a pointer to a time structure.
2. Print hour, minute and second in `HH:MM:SS` format using `%02d`.

### 4. Update time – `updateTime()`
1. Receive the address of the time variable.
2. Increment seconds by one.
3. Call `normalizeTime()` to handle carry into minutes/hours and midnight rollover.

### 5. Add two times – `addTimes()`
1. Receive pointers to `T1` and `T2`.
2. Add their seconds, minutes and hours separately.
3. Store the totals in a result structure.
4. Normalize the result.
5. Return the result.

## Dry run 1 – update by one second

Initial time:

`T1 = 10:20:59`

| Step | Hour | Minute | Second |
|---|---:|---:|---:|
| Before update | 10 | 20 | 59 |
| Increment second | 10 | 20 | 60 |
| Carry 60 seconds into 1 minute | 10 | 21 | 0 |

**Updated time = `10:21:00`**

## Dry run 2 – update at midnight

Initial time:

`T1 = 23:59:59`

1. Increment seconds: `60`.
2. Seconds become `0`, and minutes increase to `60`.
3. Minutes become `0`, and hours increase to `24`.
4. Hours wrap to `0`.

**Updated time = `00:00:00`**

## Dry run 3 – add two times

Let:

- `T1 = 10:45:50`
- `T2 = 02:20:30`

| Unit | Addition | Result before normalization |
|---|---|---:|
| Seconds | 50 + 30 | 80 |
| Minutes | 45 + 20 | 65 |
| Hours | 10 + 2 | 12 |

Normalize:

1. `80` seconds = `1` minute and `20` seconds.
2. Minutes become `65 + 1 = 66`.
3. `66` minutes = `1` hour and `6` minutes.
4. Hours become `12 + 1 = 13`.

**Sum = `13:06:20`**

## Sample output

```text
--- Time Operations Menu ---
1. Read Time (T1)
2. Display Time (T1)
3. Update Time (T1)
4. Read Time (T2)
5. Display Time (T2)
6. Update Time (T2)
7. Add Two Times (T1 + T2)
0. Exit
Enter your choice: 1
Reading Time T1:
Enter hour: 10
Enter minute: 45
Enter second: 50

--- Time Operations Menu ---
1. Read Time (T1)
2. Display Time (T1)
3. Update Time (T1)
4. Read Time (T2)
5. Display Time (T2)
6. Update Time (T2)
7. Add Two Times (T1 + T2)
0. Exit
Enter your choice: 4
Reading Time T2:
Enter hour: 2
Enter minute: 20
Enter second: 30

--- Time Operations Menu ---
1. Read Time (T1)
2. Display Time (T1)
3. Update Time (T1)
4. Read Time (T2)
5. Display Time (T2)
6. Update Time (T2)
7. Add Two Times (T1 + T2)
0. Exit
Enter your choice: 7
Adding T1 and T2...
Sum of times: 13:06:20

--- Time Operations Menu ---
1. Read Time (T1)
2. Display Time (T1)
3. Update Time (T1)
4. Read Time (T2)
5. Display Time (T2)
6. Update Time (T2)
7. Add Two Times (T1 + T2)
0. Exit
Enter your choice: 0
Exiting program.
```

## Compile and run

### GCC (Linux / macOS / Windows with MinGW)

```bash
gcc 3_time_structure_update_add.c -o time_program
./time_program
```

On Windows Command Prompt:

```bat
gcc 3_time_structure_update_add.c -o time_program.exe
time_program.exe
```

## Five viva questions with answers

**1. What is a structure in C?**  
A structure is a user-defined data type that groups related variables, possibly of different data types, under one name.

**2. Why is a pointer used to pass a Time structure to a function?**  
Passing a pointer provides the function with the address of the original structure. The function can access its members and, when required, modify the original time without copying the entire structure.

**3. What is the arrow operator (`->`) used for?**  
The arrow operator accesses a structure member through a pointer. For example, `t->hour` accesses the `hour` member of the structure pointed to by `t`.

**4. What happens when the time is `23:59:59` and is updated by one second?**  
Seconds roll over to zero, minutes roll over to zero, and the hour becomes 24. The 24-hour normalization resets the time to `00:00:00`.

**5. How does the program normalize the addition of two times?**  
It adds the seconds, minutes and hours separately, then carries every 60 seconds into one minute, every 60 minutes into one hour, and wraps hours at 24.

## Notes and limitations

- Time values are normalized into a 24-hour clock.
- Non-negative input values are accepted; values such as `25:70:80` are normalized.
- The program uses `Time *` parameters to demonstrate pointer-based passing.
- `displayTime()` uses `const Time *` because it only reads the structure.
- The original source's `normalizeTime()` logic and menu operations are preserved.
- The original source did not check whether T1 and T2 had been read before display, update or addition. This version initializes both and adds menu checks to prevent use of uninitialized values.
- The update operation modifies the supplied time through its pointer. It does not return a `Time` value; this follows the provided source implementation.
