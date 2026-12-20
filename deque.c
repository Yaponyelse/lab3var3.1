#include "deque.h"
#include <stdio.h>
#include <stdlib.h>

struct Node* GiveNewNode(int x){
    struct Node* newNode = malloc(sizeof(struct Node));

    if(newNode == NULL){
        return NULL;
    }

    newNode->data = x;
    newNode->prev = NULL;
    newNode->next = NULL;

    return newNode;
}

void push_front(Deque *d, int x){
    struct Node* newNode = GiveNewNode(x);

    if(newNode == NULL){
        return;
    }

    if(d->head == NULL){
        d->head = newNode;
        d->tail = newNode;
        return;
    }

    d->head->prev = newNode;
    newNode->next = d->head;
    d->head = newNode;
}

void push_back(Deque *d, int x){
    struct Node* newNode = GiveNewNode(x);

    if(newNode == NULL){
        return;
    }

    if(d->head == NULL){
        d->head = newNode;
        d->tail = newNode;
        return;
    }

    newNode->prev = d->tail;
    d->tail->next = newNode;
    d->tail = newNode;
}

int pop_front(Deque *d){
    if(d->head == NULL){
        return 0;
    }

    struct Node* temp = d->head;
    int value = temp->data;
    d->head = d->head->next;

    if(d->head != NULL){
        d->head->prev = NULL;
    }
    else{
        d->tail = NULL;
    }

    free(temp);
    return value;
}

int pop_back(Deque *d){
    if(d->tail == NULL){
        return 0;
    }

    struct Node* temp = d->tail;
    int value = temp->data;
    d->tail = d->tail->prev;

    if(d->tail != NULL){
        d->tail->next = NULL;
    }
    else{
        d->head = NULL;
    }

    free(temp);
    return value;
}

int is_empty(Deque *d){
    return d->head == NULL;
}

void clear(Deque *d){
    while(d->head != NULL){
        pop_front(d);
    }
}

void Print(Deque *d){
    struct Node* temp = d->head;

    while(temp != NULL){
        printf("%d ", temp->data);
        temp = temp->next;
    }

    printf("\n");
}

int front_int(Deque *d){
    if(d->head == NULL){
        return 0;
    }

    return d->head->data;
}

int back_int(Deque *d){
    if(d->tail == NULL){
        return 0;
    }

    return d->tail->data;
}