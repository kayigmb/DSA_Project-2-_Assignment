#include <stdio.h>
#include <string.h>

typedef struct {
  char name[20];
  int risk;
} Passenger;

Passenger heap[20];
int size = 0;

void swap(Passenger *a, Passenger *b) {
  Passenger t = *a;
  *a = *b;
  *b = t;
}

void heapifyUp(int i) {
  if (i == 0)
    return;
  int p = (i - 1) / 2;
  if (heap[i].risk > heap[p].risk) {
    swap(&heap[i], &heap[p]);
    heapifyUp(p);
  }
}

void heapifyDown(int i) {
  int largest = i;
  int l = 2 * i + 1, r = 2 * i + 2;

  if (l < size && heap[l].risk > heap[largest].risk)
    largest = l;
  if (r < size && heap[r].risk > heap[largest].risk)
    largest = r;

  if (largest != i) {
    swap(&heap[i], &heap[largest]);
    heapifyDown(largest);
  }
}

void insert(char name[], int risk) {
  strcpy(heap[size].name, name);
  heap[size].risk = risk;
  size++;
  heapifyUp(size - 1);
}

Passenger extractMax() {
  Passenger root = heap[0];
  heap[0] = heap[size - 1];
  size--;
  heapifyDown(0);
  return root;
}

int main() {
  insert("Alice", 45);
  insert("Brian", 72);
  insert("Chen", 30);
  insert("Eric", 90);
  insert("Noah", 60);
  insert("Sofia", 85);

  printf("\n =Screening Order:\n");
  while (size > 0) {
    Passenger p = extractMax();
    printf("%s (%d)\n", p.name, p.risk);
  }

  return 0;
}
