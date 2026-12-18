#include <stdio.h>
#include "deque.h"
#include "sorts.h"

void PrintDeque(Deque *d){
    struct Node *temp = d->head;

    while(temp != NULL){
        printf("%d ", temp->data);
        temp = temp->next;
    }

    printf("\n");
}

int main(){
    Deque d;

    deque_init(&d);

    deque_push_back(&d, GiveNewNode(5));
    deque_push_back(&d, GiveNewNode(2));
    deque_push_back(&d, GiveNewNode(8));

    // Сохраняем адреса узлов до сортировки
    struct Node *first = d.head;
    struct Node *second = d.head->next;
    struct Node *third = d.tail;

    printf("Before sorting: ");
    PrintDeque(&d);

    printf("\nAddresses before sorting:\n");
    printf("First:  %p\n", (void*)first);
    printf("Second: %p\n", (void*)second);
    printf("Third:  %p\n", (void*)third);

    HeapSort(&d, 3);

    printf("\nAfter sorting: ");
    PrintDeque(&d);

    printf("\nAddresses after sorting:\n");
    printf("First:  %p\n", (void*)d.head);
    printf("Second: %p\n", (void*)d.head->next);
    printf("Third:  %p\n", (void*)d.tail);

    deque_destroy(&d);

    return 0;
}