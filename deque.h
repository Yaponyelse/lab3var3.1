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
void pop_front();
void pop_back();
void FreeDeque();
void Print();
int front_int();
int back_int();
struct Node** GetHeadAddress();
struct Node* deque_pop_front(Deque *d);
struct Node* deque_pop_back(Deque *d);
void deque_push_front(Deque *d, struct Node *node);
void deque_push_back(Deque *d, struct Node *node);
void deque_swap_at(Deque *d, int pos1, int pos2);
void deque_init(Deque *d);
int deque_is_empty(Deque *d);
void deque_destroy(Deque *d);
int deque_size(Deque *d);