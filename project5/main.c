#include <stdio.h>
#include <limits.h>

#define V 10
#define E 24
#define INF 9999

// edge structure
typedef struct {
    int u, v, w;
} Edge;

char branch[V] = {'A','B','C','D','J','F','G','H','E','I'};

Edge edges[E] = {
    {0,1,4},   {1,0,4},    // A-B
    {0,3,16},  {3,0,16},   // A-D
    {1,2,6},   {2,1,6},    // B-C
    {1,3,6},   {3,1,6},    // B-D
    {1,4,7},   {4,1,7},    // B-J
    {3,8,7},   {8,3,7},    // D-E
    {4,5,3},   {5,4,3},    // J-F
    {8,9,2},   {9,8,2},    // E-I
    {5,9,10},  {9,5,10},   // F-I
    {8,5,10},  {5,8,10},   // E-F
    {2,6,9},   {6,2,9},    // C-G
    {6,7,13},  {7,6,13}    // G-H
};

// Print shortest path
void printPath(int parent[], int v) {
    if (parent[v] == -1) {
        printf("%c", branch[v]);
        return;
    }
    printPath(parent, parent[v]);
    printf(" -> %c", branch[v]);
}

int main() {
    int dist[V], parent[V];

    // Initialize distances
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[0] = 0; 

    for (int i = 1; i < V; i++) {
        for (int j = 0; j < E; j++) {
            int u = edges[j].u;
            int v = edges[j].v;
            int w = edges[j].w;

            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
            }
        }
    }

    for (int j = 0; j < E; j++) {
        int u = edges[j].u;
        int v = edges[j].v;
        int w = edges[j].w;
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            printf("Negative weight cycle detected!\n");
            return 0;
        }
    }

    // results
    printf("Shortest transaction paths from Branch A:\n\n");
    for (int i = 0; i < V; i++) {
        printf("A → %c | Cost = %d | Path: ",
               branch[i], dist[i]);
        printPath(parent, i);
        printf("\n");
    }

    return 0;
}
