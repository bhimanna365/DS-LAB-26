#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int a[MAX][MAX], visited[MAX];
int n;

// Create Graph using an adjacency matrix
void createGraph(void)
{
    int i, j;

    printf("\nEnter number of vertices: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX)
    {
        printf("\nNumber of vertices must be between 1 and %d.", MAX);
        exit(EXIT_FAILURE);
    }

    printf("\nEnter adjacency matrix:\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (scanf("%d", &a[i][j]) != 1 ||
                (a[i][j] != 0 && a[i][j] != 1))
            {
                printf("\nInvalid adjacency matrix. Enter only 0 or 1.");
                exit(EXIT_FAILURE);
            }
        }
    }
}

// Breadth First Search
void BFS(int start)
{
    int queue[MAX];
    int front = 0, rear = -1;
    int i, v;

    for (i = 0; i < n; i++)
        visited[i] = 0;

    queue[++rear] = start;
    visited[start] = 1;

    printf("\nBFS Traversal: ");

    while (front <= rear)
    {
        v = queue[front++];
        printf("%d\t", v);

        for (i = 0; i < n; i++)
        {
            if (a[v][i] == 1 && visited[i] == 0)
            {
                queue[++rear] = i;
                visited[i] = 1;
            }
        }
    }
}

// Depth First Search
void DFS(int v)
{
    int i;

    visited[v] = 1;
    printf("%d\t", v);

    for (i = 0; i < n; i++)
    {
        if (a[v][i] == 1 && visited[i] == 0)
        {
            DFS(i);
        }
    }
}

// Main Function
int main(void)
{
    int ch, start, i;

    createGraph();

    do
    {
        printf("\n\n----- GRAPH TRAVERSAL -----");
        printf("\n1. BFS Traversal");
        printf("\n2. DFS Traversal");
        printf("\n3. Exit");
        printf("\nEnter your choice: ");

        if (scanf("%d", &ch) != 1)
        {
            printf("\nInvalid menu input.");
            return EXIT_FAILURE;
        }

        switch (ch)
        {
            case 1:
                printf("\nEnter starting vertex (0 to %d): ", n - 1);
                if (scanf("%d", &start) != 1)
                    return EXIT_FAILURE;

                if (start < 0 || start >= n)
                {
                    printf("\nInvalid starting vertex!");
                    break;
                }

                BFS(start);
                break;

            case 2:
                printf("\nEnter starting vertex (0 to %d): ", n - 1);
                if (scanf("%d", &start) != 1)
                    return EXIT_FAILURE;

                if (start < 0 || start >= n)
                {
                    printf("\nInvalid starting vertex!");
                    break;
                }

                for (i = 0; i < n; i++)
                    visited[i] = 0;

                printf("\nDFS Traversal: ");
                DFS(start);
                break;

            case 3:
                printf("\nExiting...");
                break;

            default:
                printf("\nInvalid Choice!");
        }
    } while (ch != 3);

    return 0;
}
