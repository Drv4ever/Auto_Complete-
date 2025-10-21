#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashtable.h"
#include "utils.h"
#include "io.h"

#define MAX_RESULTS 100
#define MAX_PREFIX_LEN 64

int main() {
struct HashTable *table = init_table(5009);  // initializing a table 

if (table == NULL){
    printf("Error: failed to initialize hash table.\n");
    return 1;
}
//-----------------------------------------------------------------------------------
load_dictionary(table,"data/dictionary.txt"); // read words form the file and insert then into hash table 
load_frequencies(table,"data/frequency.txt"); // read stored freq and updates the existing word
printf("the Dictionary and frequency data loaded\n");

char prefix[MAX_PREFIX_LEN];
 while(1){
    printf("enter a prefix (or |exit| to quit)");
    if (scanf("%s",prefix) != 1)break;
    to_lowercase(prefix);
    if (strcmp(prefix,"exit")==0)break;
    struct node* result[MAX_RESULTS];
    int count = collect_prefix_matches(table,prefix,result);
    if (count  == 0 ){
        printf("NO MATCH FOUND! adding it to the dictionary\n");
        insert_word(table,prefix);
        increment_word_frequency(table,prefix);
    }
    else{
        // int n = sizeof(result)/sizeof(result[0]);
        printf("\n Suggestions for '%s': \n",prefix);
        for (int i = 0 ; i< count; i++){
            printf("%s  (freq:->) %d\n",result[i]->word, result[i]->frequency);
            if (strcmp(prefix,result[i]->word)==0){
                result[i]->frequency++;
            }
        }
    }
    printf("\n");
 }

// step - 4 
save_frequencies(table,"data/frequency.txt");
free_table(table);






    return 0;
}
