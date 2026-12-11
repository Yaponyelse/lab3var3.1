#include "deque.h"

struct Node* GetNode(struct Node *head, int index) {
    struct Node *temp = head;

    for (int i = 0; i < index; i++) {
        if (temp == NULL) {
            return NULL;
        }

        temp = temp->next;
    }

    return temp;
}

void bubble_sort(struct Node **h, int n) {
    for (int i = 0; i < n - 1; i++) {
        struct Node *tec = *h;

        for (int j = 0; j < n - i - 1; j++) {
            struct Node *next = tec->next;

            if (tec->data > next->data) {
                SwapNodes(tec, next);
            }

            tec = tec->next;
        }
    }
}

void Heapify(struct Node **h, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    struct Node *root = GetNode(*h, i);
    struct Node *l = GetNode(*h, left);
    struct Node *r = GetNode(*h, right);

    if (left < n && l->data > root->data) {
        largest = left;
    }

    if (right < n) {
        struct Node *largest_node = GetNode(*h, largest);

        if (r->data > largest_node->data) {
            largest = right;
        }
    }

    if (largest != i) {
        struct Node *largest_node = GetNode(*h, largest);

        SwapNodes(root, largest_node);

        Heapify(h, n, largest);
    }
}

void HeapSort(struct Node **h, int n) {
    if (n <= 1) {
        return;
    }

    for (int i = n / 2 - 1; i >= 0; i--) {
        Heapify(h, n, i);
    }

    for (int i = n - 1; i > 0; i--) {
        struct Node *root = GetNode(*h, 0);
        struct Node *last = GetNode(*h, i);

        SwapNodes(root, last);

        Heapify(h, i, 0);
    }
}