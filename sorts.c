#include "deque.h"
#include "sorts.h"



void bubble_sort(Deque *d1){
    int flag = 1;
    Deque d2 = {0};
    while(flag && !is_empty(d1)){
        flag = 0;
        int cur = pop_front(d1);
        while(!is_empty(d1)){
            int next = pop_front(d1);
            if(cur > next){
                push_back(&d2, next);
                flag = 1;
            }
            else{
                push_back(&d2, cur);
                cur = next;
            }
        }
        push_back(&d2, cur);
        while(!is_empty(&d2)){
            push_back(d1, pop_front(&d2));
        }
    }
}
