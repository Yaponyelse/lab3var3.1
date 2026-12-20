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

int pop_front(){
    if(head == NULL){
        return 0;
    }

    struct Node* temp = head; 
    int value = temp->data;
    head = head->next;

    if(head != NULL){
        head->prev = NULL;
    }
    else{
        tail = NULL;
    }

    free(temp);
    return value;
}

int pop_back(){
    if(tail == NULL){
        return 0;
    }

    struct Node* temp = tail;
    int value = temp->data;
    tail = tail->prev;

    if(tail != NULL){
        tail->next = NULL;
    }
    else{
        head = NULL;
    }

    free(temp);
    return value;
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