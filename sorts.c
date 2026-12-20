#include "deque.h"
#include "sorts.h"

int leveling(Deque *d1, Deque *d2, Deque *d3){
    if(is_empty(d2)){
        return 0;
    }

    int parent = pop_back(d2);
    int flag = leveling(d1, d2, d3);

    if(!is_empty(d1)){
        int left = pop_front(d1);

        if(!is_empty(d1)){
            int right = pop_front(d1);

            if(right > left){
                if(right > parent){
                    int temp = parent;
                    parent = right;
                    right = temp;
                    flag = 1;
                }
            }
            else if(left > parent){
                int temp = parent;
                parent = left;
                left = temp;
                flag = 1;
            }

            push_back(d2, left);
            push_back(d2, right);
        }
        else{
            if(left > parent){
                int temp = parent;
                parent = left;
                left = temp;
                flag = 1;
            }

            push_back(d2, left);
        }
    }

    push_back(d3, parent);
    return flag;
}

int make_heap(Deque *d1, Deque *d2, Deque *d3){
    if(is_empty(d1)){
        return 0;
    }

    int flag = 1;

    while(flag){
        flag = 0;

        push_back(d2, pop_front(d1));

        while(!is_empty(d2)){
            if(leveling(d1, d2, d3)){
                flag = 1;
            }
        }

        while(!is_empty(d3)){
            push_back(d1, pop_front(d3));
        }
    }

    return 1;
}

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

void HeapSort(Deque *d1){
    Deque d2 = {0};
    Deque d3 = {0};
    Deque result = {0};
    while(!is_empty(d1)){
        make_heap(d1, &d2, &d3);

        push_front(&result, pop_front(d1));
    }
    while(!is_empty(&result)){
        push_back(d1, pop_front(&result));
    }
}