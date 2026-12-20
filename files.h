#ifndef FILES_H
#define FILES_H

#include <stdio.h>
#include "deque.h"

int read_numbers(FILE *file, Deque *d, int line);
void print_numbers(FILE *file, Deque *d);
void copy(Deque *from, Deque *to);
int show_file(char *name);

#endif