#include "utils.h"

//
// IMPLEMENTATION OF UTILITY FUNCTIONS
//

// 1. Convert a string to lowercase
void to_lowercase(char *word) {
    for(int i = 0 ; word[i]!='\0'; i++){
        word[i] = tolower(word[i]);
    }
    // TODO: iterate and convert tolower()
}

// 2. Remove newline characters
void trim_newline(char *word) {
    int len = strlen(word);
    if (len>0 && word[len-1] == '\n'){
        word[len-1] = '\0';
    }
    // replace the \n  witn \0
    // TODO: strip '\n' or '\r' from end
}

// 3. Initialize dynamic result array
void init_result_array(struct ResultArray *arr) {
    arr->size=0;
    arr->capacity = 16;
    arr->data = (struct node**)malloc(sizeof(struct node*)* arr->capacity);
    // TODO: set size=0, capacity=16, allocate memory
}

// 4. Add node to result array
void add_result(struct ResultArray *arr, struct node *node) {
    if (arr->size == arr->capacity){
        arr->capacity *=2;
        arr->data = realloc(arr->data,sizeof(struct node*)* arr->capacity);
    }
    arr->data[arr->size] = node;
    // TODO: reallocate if full, then append node
}

// 5. Free result array memory
void free_result_array(struct ResultArray *arr) {
    // TODO: free only the array, not the nodes
    free(arr);
    arr->data =NULL;
    arr->capacity = 0;
    arr->data =0;
    arr->size =0;
}

// 6. Sort results by frequency (qsort)
void sort_results(struct ResultArray *arr) {
    for (int i = 0 ; i< arr->size -1 ; i++){
        for (int j = 0; i < arr->size-i-1; j++){
            if (arr->data[j]->frequency > arr->data[j+1]->frequency){
                int temp = arr->data[j]->frequency;
                arr->data[j]->frequency = arr->data[j+1]->frequency;
                arr->data[j+1]->frequency = temp;
            }
        }
    }
    // TODO: implement comparator and call qsort()
}

// 7. Print top N results
void print_top_results(struct ResultArray *arr, int limit) {
    // TODO: loop through sorted array and print
    for(int i = 0; i< arr->size && i < limit; i++){
        printf("%s (%d)\n",arr->data[i]->word,arr->data[i]->frequency);
    }
}
