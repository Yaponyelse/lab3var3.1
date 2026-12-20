#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#include "files.h"

int read_numbers(FILE *file, Deque *d, int line){
    int value;
    int result;

    while(1){
        result = fscanf(file, "%d", &value);

        if(result == 1){
            push_back(d, value);
        }
        else if(result == EOF){
            if(ferror(file)){
                return 0;
            }

            break;
        }
        else{
            if(line){
                int ch;

                while((ch = fgetc(file)) != '\n' && ch != EOF){
                }
            }

            return 0;
        }

        if(line){
            int ch = fgetc(file);

            if(ch == '\n' || ch == EOF){
                break;
            }

            if(!isspace((unsigned char)ch)){
                return 0;
            }

            ungetc(ch, file);
        }
    }

    return 1;
}

void print_numbers(FILE *file, Deque *d){
    struct Node *current = d->head;

    while(current != NULL){
        fprintf(file, "%d ", current->data);
        current = current->next;
    }

    fprintf(file, "\n");
}

void copy(Deque *from, Deque *to){
    struct Node *current = from->head;

    while(current != NULL){
        push_back(to, current->data);
        current = current->next;
    }
}

int show_file(char *name){
    FILE *file = fopen(name, "r");

    if(file == NULL){
        perror(name);
        return 0;
    }

    int ch;

    while((ch = fgetc(file)) != EOF){
        putchar(ch);
    }

    if(ferror(file)){
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}
