#include "deque.h"

int second_el(void){
    int first = front_int();
    pop_front();
    int second = front_int();
    push_front(first);
    return second;
}

void swap(void){
    int first = front_int();
    pop_front();
    int second = front_int();
    pop_front();
    push_front(first);
    push_front(second);
}

void bubble_sort(int n){
    if (n <= 1){
        return;
    }

    int i = 1;

    while(i){
        i = 0;
        int mark_pose = 0;

        while(1){
            int a = front_int();
            int b = second_el();

            if (a > b) {
                swap();
                i = 1;

                if(mark_pose == 0){
                    mark_pose = 1;
                } 
                else if(mark_pose == 1){
                    mark_pose = 0;
                }
            }

            int top = front_int();
            pop_front();
            push_back(top);

            if (mark_pose > 0){
                mark_pose--;
            } 
            else{
                mark_pose = n - 1;
            }

            if (mark_pose == 1){
                break;
            }
        }

        int last_top = front_int();
        pop_front();
        push_back(last_top);
    }
}

void qswap(int a, int b){
    
}
    

void Heapyfy(){

}
