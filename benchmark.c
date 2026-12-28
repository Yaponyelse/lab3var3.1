#include "benchmark.h"
#include "files.h"
#include "deque.h"
#include "sorts.h"
#include <stdio.h>
#include <time.h>

#define REPEATS 10

static const char *names[] = {
    "100", "300", "500", "1000",
    "1500", "1800", "2400", "3000",
    NULL
};

int benchmark(char *name){
    FILE *result = fopen(name, "w");

    if(result == NULL){
        perror(name);
        return 0;
    }

    fprintf(result, "data;bubble;heap\n");

    for(int i = 0; names[i] != NULL; i++){
        char input[64];
        snprintf(input, sizeof(input), "data/%s.txt", names[i]);

        FILE *file = fopen(input, "r");

        if(file == NULL){
            perror(input);
            fclose(result);
            return 0;
        }

        Deque original = {0};

        int ok = read_numbers(file, &original, 0);

        if(fclose(file) != 0){
            ok = 0;
        }

        if(!ok || is_empty(&original)){
            fprintf(stderr, "Ошибка чтения файла: %s\n", input);
            clear(&original);
            fclose(result);
            return 0;
        }

        double bubble_time = 0;
        double heap_time = 0;

        for(int run = 0; run < REPEATS; run++){
            Deque a = {0};
            Deque b = {0};

            copy(&original, &a);
            copy(&original, &b);

            clock_t start = clock();

            if(start == (clock_t)-1){
                clear(&a);
                clear(&b);
                clear(&original);
                fclose(result);
                return 0;
            }

            bubble_sort(&a);

            clock_t end = clock();

            if(end == (clock_t)-1){
                clear(&a);
                clear(&b);
                clear(&original);
                fclose(result);
                return 0;
            }

            bubble_time += (double)(end - start) / CLOCKS_PER_SEC;

            start = clock();

            if(start == (clock_t)-1){
                clear(&a);
                clear(&b);
                clear(&original);
                fclose(result);
                return 0;
            }

            HeapSort(&b);

            end = clock();

            if(end == (clock_t)-1){
                clear(&a);
                clear(&b);
                clear(&original);
                fclose(result);
                return 0;
            }

            heap_time += (double)(end - start) / CLOCKS_PER_SEC;

            clear(&a);
            clear(&b);
        }

        bubble_time /= REPEATS;
        heap_time /= REPEATS;

        fprintf(result, "%s;%.9f;%.9f\n",
                names[i], bubble_time, heap_time);

        clear(&original);
    }

    int success = !ferror(result);

    if(fclose(result) != 0){
        success = 0;
    }

    return success;
}