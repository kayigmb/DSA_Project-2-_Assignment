#include <stdio.h>

#define N 7

char nodes[N] = {'A', 'B', 'C', 'D', 'E', 'F', 'G'};

int graph[N][N] = {
    {0, 6, 0, 0, 0, 0, 0},    // A
    {6, 0, 11, 5, 0, 0, 0},   // B
    {0, 11, 0, 17, 0, 0, 25}, // C
    {0, 5, 17, 0, 22, 22, 0}, // D
    {0, 0, 0, 22, 0, 10, 0},  // E
    {0, 0, 0, 22, 10, 0, 22}, // F
    {0, 0, 25, 0, 0, 22, 0}   // G
};

void bfsRiskAnalysis(int start) {
  int visited[N] = {0};
  int queue[N];
  int front = 0, rear = 0;

  int maxRisk = -1;
  int riskyNode = -1;

  // Start search
  visited[start] = 1;
  queue[rear++] = start;

  printf("\nDirectly connected workstations to %c:\n", nodes[start]);

  while (front < rear) {
    int u = queue[front++];

    for (int v = 0; v < N; v++) {
      if (graph[u][v] > 0 && !visited[v]) {
        visited[v] = 1;

        printf("  %c (Data transfer time: %d minutes)\n", nodes[v],
               graph[u][v]);

        if (graph[u][v] > maxRisk) {
          maxRisk = graph[u][v];
          riskyNode = v;
        }
      }
    }
  }

  if (riskyNode != -1) {
    printf("Highest risk exposure:\n");
    printf("Workstation %c with %d minutes of data transfer\n",
           nodes[riskyNode], maxRisk);
  }
}

int main() {
  char input;
  int start = -1;

  printf("Enter suspected compromised workstation (A-G): ");
  scanf(" %c", &input);

  // Convert input node to index
  for (int i = 0; i < N; i++) {
    if (nodes[i] == input) {
      start = i;
      break;
    }
  }

  if (start == -1) {
    printf("Invalid workstation entered.\n");
    return 1;
  }

  bfsRiskAnalysis(start);
  return 0;
}
