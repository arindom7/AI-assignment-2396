#include <stdio.h>
#include <stdlib.h>

#define N 9
#define MAX 100000

typedef struct
{
    int a[N];
    int g, h, f;
    int parent;
} Node;

Node nodes[MAX];
int total = 0;

int goal[N] = {1,2,3,4,5,6,7,8,0};

int heuristic(int a[])
{
    int h = 0;

    for (int i = 0; i < N; i++)
    {
        if (a[i] != 0)
        {
            int goalPos = a[i] - 1;

            h += abs(i / 3 - goalPos / 3);
            h += abs(i % 3 - goalPos % 3);
        }
    }

    return h;
}

int equal(int a[], int b[])
{
    for (int i = 0; i < N; i++)
        if (a[i] != b[i])
            return 0;

    return 1;
}

void display(int a[])
{
    for (int i = 0; i < N; i++)
    {
        printf("%d ", a[i]);

        if (i % 3 == 2)
            printf("\n");
    }

    printf("\n");
}

int findBest(int closed[])
{
    int best = -1;

    for (int i = 0; i < total; i++)
    {
        if (!closed[i] &&
            (best == -1 || nodes[i].f < nodes[best].f))
            best = i;
    }

    return best;
}

int main()
{
    int closed[MAX] = {0};

    printf("Enter initial state:\n");

    for (int i = 0; i < N; i++)
        scanf("%d", &nodes[0].a[i]);

    nodes[0].g = 0;
    nodes[0].h = heuristic(nodes[0].a);
    nodes[0].f = nodes[0].g + nodes[0].h;
    nodes[0].parent = -1;

    total = 1;

    while (total < MAX)
    {
        int current = findBest(closed);

        if (current == -1)
            break;

        if (equal(nodes[current].a, goal))
        {
            int path[MAX], count = 0;
            int p = current;

            while (p != -1)
            {
                path[count++] = p;
                p = nodes[p].parent;
            }

            printf("\nSolution found!\n");

            for (int i = count - 1; i >= 0; i--)
                display(nodes[path[i]].a);

            return 0;
        }

        closed[current] = 1;

        int zero = 0;

        for (int i = 0; i < N; i++)
            if (nodes[current].a[i] == 0)
                zero = i;

        int moves[] = {-3, 3, -1, 1};

        for (int k = 0; k < 4; k++)
        {
            int next = zero + moves[k];

            if (next < 0 || next >= N)
                continue;

            if ((k == 2 && zero % 3 == 0) ||
                (k == 3 && zero % 3 == 2))
                continue;

            int temp[N];

            for (int i = 0; i < N; i++)
                temp[i] = nodes[current].a[i];

            temp[zero] = temp[next];
            temp[next] = 0;

            int duplicate = 0;

            for (int i = 0; i < total; i++)
            {
                if (equal(nodes[i].a, temp))
                {
                    duplicate = 1;
                    break;
                }
            }

            if (!duplicate && total < MAX)
            {
                for (int i = 0; i < N; i++)
                    nodes[total].a[i] = temp[i];

                nodes[total].g = nodes[current].g + 1;
                nodes[total].h = heuristic(temp);
                nodes[total].f =
                    nodes[total].g + nodes[total].h;

                nodes[total].parent = current;

                total++;
            }
        }
    }

    printf("No solution found or search limit reached.\n");

    return 0;
}
