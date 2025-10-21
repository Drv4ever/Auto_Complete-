#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "hashtable.h"

// Dynamic array for storing results can se we will use vector 

struct ResultArray {
    struct node **data;
    int size;
    int capacity;
};

// Utility function declarations
void to_lowercase(char *word);
void trim_newline(char *word);

void init_result_array(struct ResultArray *arr);
void add_result(struct ResultArray *arr, struct node *node);
void free_result_array(struct ResultArray *arr);

void sort_results(struct ResultArray *arr);
void print_top_results(struct ResultArray *arr, int limit);

#endif // UTILS_H
