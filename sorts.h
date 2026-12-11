#include "deque.h"

struct Node* GetNode(struct Node *head, int index);
void Heapify(struct Node **h, int n, int i);
void HeapSort(struct Node **h, int n);
void bubble_sort(struct Node **h, int n);