#include "deque.h"
#include <stdio.h>


struct Node* head;
struct Node* tail;

struct Node* GiveNewNode(int x){
    struct Node* newNode = malloc(sizeof(struct Node));
    newNode->data = x;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void push_front(int x){
    struct Node* newNode = GiveNewNode(x);
    if (head == NULL){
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
    if (head == NULL){
        return 0;
    }
    return head->data;
}
int back_int(){
    if (tail == NULL){
        return 0;
    }
    return tail->data;
}

void SwapNodes(struct Node *a, struct Node *b) {
    struct Node **apn;
    struct Node **anp;
    struct Node **bpn;
    struct Node **bnp;
    struct Node *ptmp;

    if(head == a){
        apn = &head;
    }
    else{
        apn = &a->prev->next;
    }

    if(head == b){
        bpn = &head;
    }
    else{
        bpn = &b->prev->next;
    }

    if(tail == a){
        anp = &tail;
    }
    else{
        anp = &a->next->prev;
    }

    if(tail == b){
        bnp = &tail;
    }
    else{
        bnp = &b->next->prev;
    }

    *apn = b;
    *bpn = a;

    *anp = b;
    *bnp = a;

    ptmp = a->prev;
    a->prev = b->prev;
    b->prev = ptmp;

    ptmp = a->next;
    a->next = b->next;
    b->next = ptmp;
}

struct Node* GetNode(struct Node *head, int index){
    struct Node *temp = head;

    for(int i = 0; i < index; i++){
        if(temp == NULL){
            return NULL;
        }

        temp = temp->next;
    }
    return temp;
}