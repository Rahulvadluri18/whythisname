#include <stdio.h>
#include <limits.h>

#define INF INT_MAX

int minDistance(int dist[], int visited[], int n) {
    int min = INF, min_index = -1;
    for (int v = 0; v < n; v++)
        if (!visited[v] && dist[v] <= min)
            min = dist[v], min_index = v;
    return min_index;
}

void dijkstra(int graph[][20], int src, int n) {
    int dist[20];      // shortest distance from src to each node
    int visited[20];   // visited nodes
    int prev[20];      // previous node in shortest path

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = 0;
        prev[i] = -1;
    }
    dist[src] = 0;

    for (int count = 0; count < n-1; count++) {
        int u = minDistance(dist, visited, n);
        if(u == -1) break;  // no reachable remaining nodes
        visited[u] = 1;

        for (int v = 0; v < n; v++)
            if (!visited[v] && graph[u][v] != 0 && dist[u] != INF
                && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                prev[v] = u;
            }
    }

    // Print shortest paths
    printf("\nNode\tDistance from Source\tPath\n");
    for (int i = 0; i < n; i++) {
        if(dist[i] == INF) {
            printf("%d\t\tINF\t\tNo path\n", i);
            continue;
        }
        printf("%d\t\t%d\t\t", i, dist[i]);
        int path[20], count = 0;
        int crawl = i;
        path[count++] = crawl;
        while(prev[crawl] != -1) {
            crawl = prev[crawl];
            path[count++] = crawl;
        }
        for(int j = count-1; j >= 0; j--)
            printf("%d ", path[j]);
        printf("\n");
    }
}

int main() {
    int n;
    printf("Enter number of nodes: ");
    scanf("%d", &n);

    int graph[20][20];
    printf("Enter adjacency matrix (0 if no direct link):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &graph[i][j]);

    int src;
    printf("Enter the source node (0 to %d): ", n-1);
    scanf("%d", &src);

    dijkstra(graph, src, n);

    return 0;
}
