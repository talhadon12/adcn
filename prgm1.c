
#include <stdio.h>

#define INF 9999

void dijkstra(int n, int cost[10][10], int source)
{
    int dist[10], visited[10], parent[10];
    int i, j, min, u;

    for(i = 0; i < n; i++)
    {
        dist[i] = cost[source][i];
        visited[i] = 0;
        parent[i] = source;
    }

    dist[source] = 0;
    parent[source] = -1;
    visited[source] = 1;

    for(i = 1; i < n; i++)
    {
        min = INF;
        u = -1;

        for(j = 0; j < n; j++)
        {
            if(!visited[j] && dist[j] < min)
            {
                min = dist[j];
                u = j;
            }
        }

        if(u == -1)
            break;

        visited[u] = 1;

        for(j = 0; j < n; j++)
        {
            if(!visited[j] &&
               cost[u][j] != INF &&
               dist[u] + cost[u][j] < dist[j])
            {
                dist[j] = dist[u] + cost[u][j];
                parent[j] = u;
            }
        }
    }

    printf("\nShortest Path from vertex %d:\n", source);

    for(i = 0; i < n; i++)
    {
        if(dist[i] == INF)
        {
            printf("Vertex %d is unreachable\n", i);
            continue;
        }

        int path[10], k = 0, v = i;

        while(v != -1)
        {
            path[k++] = v;
            v = parent[v];
        }

        printf("To vertex %d: ", i);

        for(j = k - 1; j >= 0; j--)
        {
            printf("%d", path[j]);

            if(j > 0)
                printf(" -> ");
        }

        printf(" | Distance = %d\n", dist[i]);
    }
}

int main()
{
    int n, source, cost[10][10];
    int i, j;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter cost matrix (0 for no edge):\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            scanf("%d", &cost[i][j]);

            if(i != j && cost[i][j] == 0)
                cost[i][j] = INF;
        }
    }

    printf("Enter source vertex: ");
    scanf("%d", &source);

    dijkstra(n, cost, source);

    return 0;
}
