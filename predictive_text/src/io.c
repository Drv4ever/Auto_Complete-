#include "io.h"
#include "utils.h"

//
// IMPLEMENTATION OF FILE I/O FUNCTIONS
//

void load_dictionary(struct HashTable *table, const char *filename) {
    // TODO: open file, read words, insert into table
   FILE* p = fopen(filename,"r");
   if(p == NULL){
    printf("error while opening dictionary file : %s\n",filename);
    return;
   }
// reading the content fo the table
   char word[128];
  while(fgets(word, sizeof(word), p) != NULL)
  {
    trim_newline(word);
    to_lowercase(word);
    if (strlen(word) > 0){
      insert_word(table,word);
    }
    
  }
  fclose(p);
   printf("Dictionary loaded from %s\n", filename);
}

void load_frequencies(struct HashTable *table, const char *filename) {
    // TODO: open file, read "word freq" pairs, update tabl
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("No previous frequency file found: %s (skipping)\n", filename);
        return;
    }

    char word[128];
    int freq;

    while (fscanf(file, "%s %d", word, &freq) == 2) {
        struct node *n = find_word_node(table, word);
        if (n != NULL) {
            n->frequency = freq;
        } else {
            insert_word(table, word);
            struct node *newNode = find_word_node(table, word);
            if (newNode) newNode->frequency = freq;
        }
    }

    fclose(file);
    printf("Frequencies loaded from %s\n", filename);
}

void save_frequencies(struct HashTable *table, const char *filename) {
    // TODO: open file, write each word and frequency
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Could not open file to save frequencies: %s\n", filename);
        return;
    }

    for (int i = 0; i < table->size; i++) {
        struct node *current = table->buckets[i];
        while (current) {
            fprintf(file, "%s %d\n", current->word, current->frequency);
            current = current->next;
        }
    }

    fclose(file);
    printf("Frequencies saved to %s\n", filename);
}
