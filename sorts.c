#include "deque.h"
#include "sorts.h"

struct Node* GetNode(struct Node *head, int index){
    struct Node *temp = head;

    for(int i = 0; i < index; i++){
        if (temp == NULL) {
            return NULL;
        }
        temp = temp->next;
    }
    return temp;
}

void bubble_sort(Deque *d, int n){
    for(int i = 0; i < n - 1; i++){
        for(int j = 0; j < n - i - 1; j++){
            struct Node *cur = GetNode(d->head, j);
            struct Node *next = GetNode(d->head, j + 1);

            if(cur->data > next->data){
                deque_swap_at(d, j, j + 1);
            }
        }
    }
}

void Heapify(Deque *d, int n, int i){
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    struct Node *root = GetNode(d->head, i);

    if(left < n){
        struct Node *l = GetNode(d->head, left);

        if(l->data > root->data){
            largest = left;
        }
    }

    if(right < n){
        struct Node *r = GetNode(d->head, right);
        struct Node *largest_node = GetNode(d->head, largest);

        if(r->data > largest_node->data){
            largest = right;
        }
    }

    if(largest != i){
        deque_swap_at(d, i, largest);
        Heapify(d, n, largest);
    }
}

void HeapSort(Deque *d, int n){
    if(n <= 1){
        return;
    }

    for(int i = n / 2 - 1; i >= 0; i--){
        Heapify(d, n, i);
    }

    for(int i = n - 1; i > 0; i--){
        deque_swap_at(d, 0, i);

        Heapify(d, i, 0);
    }
}