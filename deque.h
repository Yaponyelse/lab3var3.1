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
void push_front(int x);
void push_back(int x);
int pop_front();
int pop_back();
void FreeDeque();
void Print();
int front_int();
int back_int();