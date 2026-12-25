#ifndef DEQUE_H
#define DEQUE_H
#include <stdlib.h>
struct Node{
    int data;
    struct Node* next;
    struct Node* prev;
};
typedef struct Deque{
    struct Node* head;
    struct Node* tail;
} Deque;
struct Node* GiveNewNode(int x);
void push_front(Deque *d, int x);
void push_back(Deque *d, int x);
int pop_front(Deque *d);
int pop_back(Deque *d);
int is_empty(Deque *d);
void clear(Deque *d);

#endif