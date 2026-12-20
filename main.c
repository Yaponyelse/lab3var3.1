#include "benchmark.h"
#include <stdio.h>
#include <string.h>
#include "deque.h"
#include "sorts.h"
#include "files.h"

int sort_numbers(FILE *input, char *name, int line){
    Deque original = {0};
    Deque bubble = {0};
    Deque heap = {0};

    int ok = read_numbers(input, &original, line);

    if(input != stdin && fclose(input) != 0){
        ok = 0;
    }

    if(!ok || is_empty(&original)){
        fprintf(stderr, "Ошибка: нужен непустой ряд целых чисел.\n");
        clear(&original);
        return 0;
    }

    FILE *file = fopen(name, "w");

    if(file == NULL){
        perror(name);
        clear(&original);
        return 0;
    }

    copy(&original, &bubble);
    copy(&original, &heap);

    bubble_sort(&bubble);
    HeapSort(&heap);

    printf("\nИсходный ряд:\n");
    print_numbers(stdout, &original);

    printf("\nПузырьковая сортировка:\n");
    print_numbers(stdout, &bubble);

    printf("\nПирамидальная сортировка:\n");
    print_numbers(stdout, &heap);

    fprintf(file, "Исходный ряд:\n");
    print_numbers(file, &original);

    fprintf(file, "\nПузырьковая сортировка:\n");
    print_numbers(file, &bubble);

    fprintf(file, "\nПирамидальная сортировка:\n");
    print_numbers(file, &heap);

    ok = !ferror(file);

    if(fclose(file) != 0){
        ok = 0;
    }

    clear(&original);
    clear(&bubble);
    clear(&heap);

    if(!ok){
        fprintf(stderr, "Ошибка записи в файл %s.\n", name);
        return 0;
    }

    printf("\nРезультаты записаны в %s.\n", name);

    return 1;
}

int main(int argc, char *argv[]){
    if(argc == 2 && strcmp(argv[1], "--test") == 0){
    if(!benchmark("times.csv")){
            fprintf(stderr, "Ошибка выполнения бенчмарка.\n");
            return 1;
        }

        printf("Результаты записаны в times.csv\n");
        return 0;
    }
    if(argc == 3 && strcmp(argv[1], "--file") == 0){
        if(!show_file(argv[2])){
            fprintf(stderr, "Не удалось прочитать файл.\n");
            return 1;
        }

        return 0;
    }

    char *input_name = NULL;
    char *output_name = "result.txt";

    for(int i = 1; i < argc; i++){
        if(strcmp(argv[i], "--input") == 0 && i + 1 < argc && input_name == NULL){
            input_name = argv[++i];
        }
        else if(strcmp(argv[i], "--out") == 0 && i + 1 < argc){
            output_name = argv[++i];
        }
        else{
            return 1;
        }
    }

    FILE *input = stdin;

    if(input_name != NULL){
        input = fopen(input_name, "r");

        if(input == NULL){
            perror(input_name);
            return 1;
        }
    }
    else{
        printf("Введите целые числа через пробел:\n");
    }

    return !sort_numbers(input, output_name, input_name == NULL);
}