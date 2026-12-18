#include "deque.h"
#include <stdio.h>
#include <stdlib.h>

struct Node* head;
struct Node* tail;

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

void push_front(int x){
    struct Node* newNode = GiveNewNode(x);

    if(newNode == NULL){
        return;
    }

    if(head == NULL){
        head = newNode;
        tail = newNode;
        return;
    }

    head->prev = newNode;
    newNode->next = head;
    head = newNode;
}

void push_back(int x){
    struct Node* newNode = GiveNewNode(x);

    if(newNode == NULL){
        return;
    }

    if(head == NULL){
        head = newNode;
        tail = newNode;
        return;
    }

    newNode->prev = tail;
    tail->next = newNode;
    tail = newNode;
}

void pop_front(){
    if(head == NULL){
        return;
    }

    struct Node* temp = head;
    head = head->next;

    if(head != NULL){
        head->prev = NULL;
    }
    else{
        tail = NULL;
    }

    free(temp);
}

void pop_back(){
    if(tail == NULL){
        return;
    }

    struct Node* temp = tail;
    tail = tail->prev;

    if(tail != NULL){
        tail->next = NULL;
    }
    else{
        head = NULL;
    }

    free(temp);
}

void FreeDeque(){
    while(head != NULL){
        pop_front();
    }
}

void Print(){
    struct Node* temp = head;

    while(temp != NULL){
        printf("%d ", temp->data);
        temp = temp->next;
    }

    printf("\n");
}

int front_int(){
    if(head == NULL){
        return 0;
    }

    return head->data;
}

int back_int(){
    if(tail == NULL){
        return 0;
    }

    return tail->data;
}

struct Node** GetHeadAddress(){
    return &head;
}
void deque_init(Deque *d){
    d->head = NULL;
    d->tail = NULL;
}

int deque_is_empty(Deque *d){
    return d->head == NULL;
}

void deque_destroy(Deque *d){
    while(!deque_is_empty(d)){
        struct Node* temp = deque_pop_front(d);
        free(temp);
    }
}
struct Node* deque_pop_front(Deque *d){
    if(d->head == NULL){
        return NULL;
    }

    struct Node* temp = d->head;

    d->head = temp->next;

    if(d->head != NULL){
        d->head->prev = NULL;
    }
    else{
        d->tail = NULL;
    }

    temp->next = NULL;
    temp->prev = NULL;

    return temp;
}

struct Node* deque_pop_back(Deque *d){
    if(d->tail == NULL){
        return NULL;
    }

    struct Node* temp = d->tail;

    d->tail = temp->prev;

    if(d->tail != NULL){
        d->tail->next = NULL;
    }
    else{
        d->head = NULL;
    }

    temp->next = NULL;
    temp->prev = NULL;

    return temp;
}

void deque_push_front(Deque *d, struct Node *node){
    if(node == NULL){
        return;
    }

    node->prev = NULL;
    node->next = d->head;

    if(d->head != NULL){
        d->head->prev = node;
    }
    else{
        d->tail = node;
    }

    d->head = node;
}

void deque_push_back(Deque *d, struct Node *node){
    if(node == NULL){
        return;
    }

    node->next = NULL;
    node->prev = d->tail;

    if(d->tail != NULL){
        d->tail->next = node;
    }
    else{
        d->head = node;
    }

    d->tail = node;
}
void deque_swap_at(Deque *d, int pos1, int pos2){
    Deque tmp;

    int idx = 0;

    struct Node *node1 = NULL;
    struct Node *node2 = NULL;
    struct Node *cur = NULL;

    if(pos1 == pos2){
        return;
    }

    if(pos1 > pos2){
        int t = pos1;
        pos1 = pos2;
        pos2 = t;
    }

    deque_init(&tmp);

    while(!deque_is_empty(d)){
        cur = deque_pop_front(d);

        if(idx == pos1){
            node1 = cur;
        }
        else if(idx == pos2){
            node2 = cur;
        }
        else{
            deque_push_back(&tmp, cur);
        }

        idx++;
    }

    idx = 0;

    while(!deque_is_empty(&tmp) || idx <= pos2){
        if(idx == pos1){
            deque_push_back(d, node2);
        }
        else if(idx == pos2){
            deque_push_back(d, node1);
        }
        else{
            cur = deque_pop_front(&tmp);
            deque_push_back(d, cur);
        }

        idx++;
    }

    deque_destroy(&tmp);
}
int deque_size(Deque *d){
    int count = 0;
    struct Node *temp = d->head;

    while(temp != NULL){
        count++;
        temp = temp->next;
    }

    return count;
}