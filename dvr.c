#include <stdio.h>
#define INF 9999
#define MAX 26   // supports up to 26 nodes (A-Z)
struct node {
    int dist[MAX];
    int nextHop[MAX];
} rt[MAX];
int main() {
    int costMat[MAX][MAX];
    int nodes;
    printf("Enter number of nodes: ");
    scanf("%d", &nodes);
    printf("\nEnter the cost matrix (use -1 for no direct link):\n");
    for (int i = 0; i < nodes; i++) {
        for (int j = 0; j < nodes; j++) {
            scanf("%d", &costMat[i][j]);
            if (costMat[i][j] == -1 && i != j)
                costMat[i][j] = INF; // convert -1 to INF
            if (i == j)
                costMat[i][j] = 0; // distance to itself = 0
        }
    }
    // Initialize routing tables
    for (int i = 0; i < nodes; i++) {
        for (int j = 0; j < nodes; j++) {
            rt[i].dist[j] = costMat[i][j];
            rt[i].nextHop[j] = j;
        }
    }
    int updated;
    do {
        updated = 0;
        for (int i = 0; i < nodes; i++) {
            for (int j = 0; j < nodes; j++) {
                for (int k = 0; k < nodes; k++) {
                    if (rt[i].dist[j] > costMat[i][k] + rt[k].dist[j]) {
                        rt[i].dist[j] = costMat[i][k] + rt[k].dist[j];
                        rt[i].nextHop[j] = k;
                        updated = 1;
                    }
                }
            }
        }
    } while (updated);
    // Print final routing tables
    for (int i = 0; i < nodes; i++) {
        printf("\nRouting table for node %c:\n", 'A' + i);
        printf("Destination\tDistance\tNext Hop\n");
        for (int j = 0; j < nodes; j++) {
            if (rt[i].dist[j] >= INF)
                printf("%c\t\tINF\t\t-\n", 'A' + j);
            else
                printf("%c\t\t\t%d\t\t\t%c\n", 'A' + j, rt[i].dist[j],
'A' + rt[i].nextHop[j]);
        }
    }
    return 0;
}
