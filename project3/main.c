#include <stdio.h>
#include <stdlib.h>

#define V 7
#define E 9

char hubs[V] = {'A', 'B', 'C', 'D', 'E', 'F', 'G'};

// Edge structure
typedef struct {
  int u, v, w;
} Edge;

// all edges
Edge edges[E] = {
    {0, 1, 6},  // A-B
    {1, 2, 11}, // B-C
    {1, 3, 5},  // B-D
    {2, 3, 17}, // C-D
    {3, 4, 22}, // D-E
    {4, 5, 10}, // E-F
    {3, 5, 22}, // D-F
    {5, 6, 22}, // F-G
    {2, 6, 25}  // C-G
};

// Union-Find arrays
int parent[V];

// Find with path compression
int find(int x) {
  if (parent[x] != x)
    parent[x] = find(parent[x]);
  return parent[x];
}

// Union two sets
void unite(int a, int b) { parent[find(a)] = find(b); }

// Compare edges by weight
int compare(const void *a, const void *b) {
  return ((Edge *)a)->w - ((Edge *)b)->w;
}

int main() {
  int totalCost = 0;
  int edgesUsed = 0;

  for (int i = 0; i < V; i++)
    parent[i] = i;

  // Sort edges by weight
  qsort(edges, E, sizeof(Edge), compare);

  printf("Edges selected  -- Minimum Spanning Tree:\n");

  for (int i = 0; i < E && edgesUsed < V - 1; i++) {
    int u = edges[i].u;
    int v = edges[i].v;

    if (find(u) != find(v)) {
      unite(u, v);
      totalCost += edges[i].w;
      edgesUsed++;

      printf("%c - %c  (Cost: %d)\n", hubs[u], hubs[v], edges[i].w);
    }
  }

  printf("\nTotal installation cost: %d \n", totalCost);
  return 0;
}
