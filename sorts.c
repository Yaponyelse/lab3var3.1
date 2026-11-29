void bubble_sort(deque a[], int n){
        int i = 0;
        bool t;
        while(t){
                t = false;
                for(int j = 0; j < n-i-2; i++){
                        if(a[i] > a[i+1]){
                                swap(&a[i], &(a[i+1]);
                                t = true;
                        }

                }
                i++;
        }
}
void swap(int *a, int *b){
        int tec = *a;
        *a = *b;
        *b = *tec;
}
void Heapsort(deque a[], int n){

}
void Heaptree(deque a[], int n, int i){

}