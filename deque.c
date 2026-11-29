typedef struct tag_obj{
        int data;
        struct tag_obj* next;
} obj;

// obj* top = NULL;
obj* push(obj* top, int data){
    obj* ptr = malloc(sizeof(obj));
    ptr->data = data;
    ptr->next = top;
    return ptr;
}

obj* pop(obj* top){
    if(top == NULL){
        return top;
    }
    obj* ptr_next = top->next;
    top = top->next;
    free(top);
    
    return ptr_next;
}