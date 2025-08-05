#include<stdio.h>
/*
Name:Vidya V K
Date:
Description:
Sample Input:
Sample output:
*/
#include <stdio.h>

#define INF 9999
#define MAX 10

int cost[MAX][MAX], dist[MAX][MAX], next_hop[MAX][MAX], nodes;

void initialize() {
    for (int i = 0; i < nodes; i++) {
        for (int j = 0; j < nodes; j++) {
            dist[i][j] = cost[i][j];
            next_hop[i][j] = (cost[i][j] != INF && i != j) ? j : -1;
        }
    }
}

void distance_vector_routing() {
    int updated;
    do {
        updated = 0;
        for (int i = 0; i < nodes; i++) {
            for (int j = 0; j < nodes; j++) {
                for (int k = 0; k < nodes; k++) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        next_hop[i][j] = next_hop[i][k];
                        updated = 1;
                    }
                }
            }
        }
    } while (updated);
}

void print_routing_tables() {
    for (int i = 0; i < nodes; i++) {
        printf("\nRouter %d Table:\n", i);
        printf("Dest\tNextHop\tCost\n");
        for (int j = 0; j < nodes; j++) {
            printf("%d\t", j);
            if (next_hop[i][j] == -1) printf("-\t");
            else printf("%d\t", next_hop[i][j]);
            printf("%d\n", dist[i][j]);
        }
    }
}

int main() {
    printf("Enter number of routers: ");
    scanf("%d", &nodes);
    
    printf("Enter cost matrix (%d for INF):\n", INF);
    for (int i = 0; i < nodes; i++)
        for (int j = 0; j < nodes; j++)
            scanf("%d", &cost[i][j]);

    initialize();
    distance_vector_routing();
    print_routing_tables();

    return 0;
}

