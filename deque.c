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