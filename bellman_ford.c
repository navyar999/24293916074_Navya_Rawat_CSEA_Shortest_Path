#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>
#include <time.h>

#define V 6
#define E 9
#define INF INT_MAX

typedef struct {
    int src, dest, weight;
} Edge;

void printSolution(int dist[], int src) {
    printf("Vertex\tDistance from Source %d\n", src);
    for (int i = 0; i < V; i++) {
        if (dist[i] == INF)
            printf("%d\tINF\n", i);
        else
            printf("%d\t%d\n", i, dist[i]);
    }
}

bool bellmanFord(Edge edges[], int src, int dist[]) {
    for (int i = 0; i < V; i++)
        dist[i] = INF;
    dist[src] = 0;

    for (int i = 1; i <= V - 1; i++) {
        for (int j = 0; j < E; j++) {
            int u = edges[j].src;
            int v = edges[j].dest;
            int weight = edges[j].weight;
            
            if (dist[u] != INF && dist[u] + weight < dist[v])
                dist[v] = dist[u] + weight;
        }
    }

    for (int j = 0; j < E; j++) {
        int u = edges[j].src;
        int v = edges[j].dest;
        int weight = edges[j].weight;
        
        if (dist[u] != INF && dist[u] + weight < dist[v]) {
            printf("Graph contains negative weight cycle\n");
            return false;
        }
    }
    return true;
}

int main() {
    Edge edges[E] = {
        {0, 1, 4},
        {1, 0, 4},
        {1, 2, 8},
        {2, 1, 8},
        {2, 3, 7},
        {3, 2, 7},
        {3, 4, 9},
        {4, 3, 9},
        {2, 5, 4},
        {5, 2, 4},
        {3, 5, 14},
        {5, 3, 14},
        {4, 5, 10},
        {5, 4, 10}
    };
    
    int dist[V];
    
    clock_t start = clock();
    bool result = bellmanFord(edges, 0, dist);
    clock_t end = clock();
    
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    
    printf("Bellman-Ford Algorithm:\n");
    if (result) {
        printSolution(dist, 0);
    }
    printf("Time taken: %f seconds\n", time_taken);
    
    return 0;
}
