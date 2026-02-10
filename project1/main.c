#include <stdio.h>

int heap[20];
int size = 0;

void swap(int *a, int *b) {
  int t = *a;
  *a = *b;
  *b = t;
}

void heapifyUp(int i) {
  if (i == 0)
    return;
  int p = (i - 1) / 2;
  if (heap[i] > heap[p]) {
    swap(&heap[i], &heap[p]);
    heapifyUp(p);
  }
}

void heapifyDown(int i) {
  int largest = i;
  int l = 2 * i + 1, r = 2 * i + 2;

  if (l < size && heap[l] > heap[largest])
    largest = l;
  if (r < size && heap[r] > heap[largest])
    largest = r;

  if (largest != i) {
    swap(&heap[i], &heap[largest]);
    heapifyDown(largest);
  }
}

void insert(int val) {
  heap[size] = val;
  size++;
  heapifyUp(size - 1);
}

void deleteRoot() {
  heap[0] = heap[size - 1];
  size--;
  heapifyDown(0);
}

void printHeap() {
  for (int i = 0; i < size; i++)
    printf("%d ", heap[i]);
  printf("\n");
}

int main() {
  int jobs[] = {42, 17, 93, 28, 65, 81, 54, 60, 99, 73, 88};
  int n = 11;

  for (int i = 0; i < n; i++)
    insert(jobs[i]);

  printf("Initial Max-Heap -- :\n");
  printHeap();

  printf("Insert urgent job -- (100):\n");
  insert(100);
  printHeap();

  printf("Remove urgent job -- (100):\n");
  deleteRoot();
  printHeap();

  return 0;
}
