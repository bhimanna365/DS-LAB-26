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
