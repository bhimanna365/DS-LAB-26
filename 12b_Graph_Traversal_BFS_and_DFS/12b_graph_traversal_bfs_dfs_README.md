# 12b – Graph Traversal Using BFS and DFS

## Original question

**12(b):** Develop a menu-driven program to implement Graph traversal techniques.

## Source program

The complete executable C program is also available separately as `12b_graph_traversal_bfs_dfs.c`.

## What the program does

This program represents a graph using an **adjacency matrix** and provides two traversal techniques:

1. **Breadth First Search (BFS):** visits adjacent vertices level by level using a queue.
2. **Depth First Search (DFS):** explores a path as far as possible before backtracking, using recursion.

The graph supports up to 20 vertices. Vertices are numbered from `0` to `n - 1`. The adjacency matrix uses `1` to indicate an edge and `0` to indicate no edge.

## Complete C code

```c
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
```

## Important concepts

| Term | Meaning |
|---|---|
| Graph | A collection of vertices (nodes) and edges (connections). |
| Vertex | A node in a graph. |
| Edge | A connection between two vertices. |
| Adjacency matrix | A 2D array in which `a[i][j] = 1` indicates an edge from vertex `i` to vertex `j`. |
| Visited array | Prevents a vertex from being visited more than once during a traversal. |
| BFS | Breadth First Search; explores neighboring vertices level by level. |
| DFS | Depth First Search; explores deeply along a path before backtracking. |
| Queue | FIFO structure used by BFS. |
| Recursion | A function calling itself; used here by DFS. |

## Algorithm

### 1. Create the graph
1. Read the number of vertices `n`.
2. Check that `n` is between 1 and 20.
3. Read the `n × n` adjacency matrix.
4. In this implementation, each matrix entry must be either `0` or `1`.

### 2. Breadth First Search (BFS)
1. Initialize all `visited[]` entries to `0`.
2. Insert the starting vertex into the queue and mark it visited.
3. While the queue is not empty:
   - Remove the vertex at the front.
   - Print that vertex.
   - Check all possible adjacent vertices.
   - If a vertex is connected and not visited, mark it visited and insert it into the queue.
4. Stop when the queue becomes empty.

### 3. Depth First Search (DFS)
1. Mark the current vertex as visited.
2. Print the current vertex.
3. Check all possible adjacent vertices.
4. For each connected, unvisited vertex, call DFS recursively.
5. Return when there are no more unvisited adjacent vertices.

## Example graph

Use the following undirected graph with four vertices:

```text
0 ----- 1
|       |
|       |
2 ----- 3
```

Its adjacency matrix is:

```text
0 1 1 0
1 0 0 1
1 0 0 1
0 1 1 0
```

Starting from vertex `0`, and checking neighbors in increasing vertex-number order:

### BFS dry run

| Step | Action | Queue after action | Visited order |
|---:|---|---|---|
| 1 | Start at 0; mark and enqueue 0 | 0 | 0 |
| 2 | Remove 0; discover 1 and 2 | 1, 2 | 0 |
| 3 | Remove 1; discover 3 | 2, 3 | 0, 1 |
| 4 | Remove 2; 3 is already visited | 3 | 0, 1, 2 |
| 5 | Remove 3; no new vertex | Empty | 0, 1, 2, 3 |

**BFS output:** `0 1 2 3`

### DFS dry run

Starting from vertex `0`:
1. Visit `0`.
2. Its first unvisited neighbor is `1`; visit `1`.
3. From `1`, visit its unvisited neighbor `3`.
4. From `3`, visit its unvisited neighbor `2`.
5. Vertex `2` has no unvisited neighbor, so recursion backtracks and finishes.

**DFS output:** `0 1 3 2`

The exact traversal order can depend on the order in which neighbors are checked. This program checks vertices from index `0` upward.

## Sample input

```text
Enter number of vertices: 4
Enter adjacency matrix:
0 1 1 0
1 0 0 1
1 0 0 1
0 1 1 0
```

## Sample output

```text
----- GRAPH TRAVERSAL -----
1. BFS Traversal
2. DFS Traversal
3. Exit
Enter your choice: 1
Enter starting vertex (0 to 3): 0
BFS Traversal: 0    1    2    3

----- GRAPH TRAVERSAL -----
1. BFS Traversal
2. DFS Traversal
3. Exit
Enter your choice: 2
Enter starting vertex (0 to 3): 0
DFS Traversal: 0    1    3    2

----- GRAPH TRAVERSAL -----
1. BFS Traversal
2. DFS Traversal
3. Exit
Enter your choice: 3
Exiting...
```

## Compile and run

### GCC (Linux / macOS / Windows with MinGW)

```bash
gcc 12b_graph_traversal_bfs_dfs.c -o graph_traversal
./graph_traversal
```

On Windows Command Prompt:

```bat
gcc 12b_graph_traversal_bfs_dfs.c -o graph_traversal.exe
graph_traversal.exe
```

## Five viva questions with answers

**1. What is graph traversal?**  
Graph traversal is the process of visiting vertices of a graph in a systematic order.

**2. What is BFS?**  
Breadth First Search visits neighboring vertices level by level. It uses a queue to keep track of vertices waiting to be explored.

**3. What is DFS?**  
Depth First Search explores an unvisited neighbor as deeply as possible before backtracking. This program implements DFS using recursion.

**4. Why is a visited array required?**  
It records which vertices have already been visited. This prevents repeated visits and avoids getting stuck following cycles.

**5. What is an adjacency matrix?**  
It is a two-dimensional array used to represent graph connections. In this program, `a[i][j] = 1` means there is an edge from vertex `i` to vertex `j`, while `0` means there is no edge.

## Notes and limitations

- The program supports at most 20 vertices (`MAX = 20`).
- Vertices are numbered from `0` to `n - 1`.
- The adjacency matrix accepts only `0` and `1`.
- The program starts traversal from the vertex selected by the user. Vertices not connected to that starting vertex are not included in that traversal.
- The sample graph is undirected because its adjacency matrix is symmetric. The program can also read a directed graph if a non-symmetric matrix is supplied.
- The traversal order follows increasing vertex index because the neighbor loop checks `i` from `0` to `n - 1`.
- Input validation has been added while preserving the uploaded program's adjacency-matrix, queue-based BFS and recursive DFS approach.
