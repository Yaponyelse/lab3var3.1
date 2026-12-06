#include <stdlib.h>
struct Node{
    int data;
    struct Node* next;
    struct Node* prev;
};

struct Node* GiveNewNode(int x);
void push_front(int x);
void push_back(int x);
void pop_front();
void pop_back();
void FreeDeque();
void Print();
int front_int();