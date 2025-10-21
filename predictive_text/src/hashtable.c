#include "hashtable.h"
#include "utils.h"

//
// IMPLEMENTATION OF HASH TABLE FUNCTIONS
//

// Step 1: Create hash function
unsigned int hash_function(const char *word, int size) {
    // TODO: implement polynomial rolling hash
    unsigned long hash = 0,factor = 31;
    for (int i = 0 ; word[i]!= '\0'; i++){
     hash = ((hash * factor + tolower(word[i]))%size);
    }   

    return (unsigned int)hash;
}

// Step 2: Initialize hash table
struct HashTable* init_table(int size) {
    struct HashTable* table = malloc(sizeof(struct HashTable));
    // first alocate memory othr eise sthe size will go to some random hash memory
    table->size = size;

     table->buckets = (struct node **)malloc(sizeof(struct node*)* table->size);
     if (table->buckets == NULL){
        printf("Memory allocated failed for buckets\n");
        free(table);
        return NULL;
     }
     for (int i = 0 ; i< table->size; i++){
        table->buckets[i] = NULL;
     }

    return table;
}

// Step 3: Insert word into hash table
void insert_word(struct HashTable *table, const char *word) {
    // TODO: compute hash, insert node at head if not present
    int bucketindex = hash_function(word,table->size);
    struct node* newnode = (struct node*)malloc(sizeof(struct node));
    if (newnode == NULL){
        printf("Memory allocation failed for new node\n");
        return;
    }
    newnode->word = strdup(word);
    newnode->frequency = 1;
    newnode->next = NULL;
    // insert at the head (seperate chaining)

    if (table->buckets[bucketindex] == NULL){
        table->buckets[bucketindex] = newnode;
    }
    else { // if collision occurs {}
         newnode->next = table->buckets[bucketindex];
         table->buckets[bucketindex] = newnode;
    }
    return;
}



// Step 4: Find a word node-------------->>>>>>>>>>>>>>>>>>>>><<<<<<<<<<<<<<<--------------------
struct node* find_word_node(struct HashTable *table, const char *word) {
    // TODO: compute hash and traverse linked list
    int bucketindex = hash_function(word,table->size);
    // get the bucket index for the given key
    struct node* current = table->buckets[bucketindex];
    while(current != NULL){
        if (strcmp(current-> word, word)==0){
            return current;
        }
        current = current->next;
    } 

    return NULL;
}

// Step 5: Increment frequency or add new word
void increment_word_frequency(struct HashTable *table, const char *word) {
    // TODO: find or insert, then increment frequency
    struct node* newword = find_word_node(table,word);
    if (newword != NULL){
       newword->frequency++;
    }
    else{
        // if word not found then insert it 
        insert_word(table,word);

    }
}


// Step 6: Collect words matching prefix
int collect_prefix_matches(struct HashTable *table, const char *prefix, struct node **results) {
    // TODO: traverse all buckets, compare prefix
    int count =0;
    for (int i = 0; i< table->size ; i++){
        struct node* current = table->buckets[i];
        while(current != NULL){
            if(strncmp(current->word, prefix, strlen(prefix))== 0){
                (results)[count] = current;
                count ++;
            }
            current = current->next;
        }
    }
    return count;
}

// Step 7: Free hash table memory
void free_table(struct HashTable *table) {
    for (int i = 0 ;i< table->size; i++){
        struct node* current = table->buckets[i];
        while(current != NULL){
        struct node* temp = current;
        current = current->next;
        free(temp->word);
        free(temp);
        }
    }
    free(table->buckets);
    free(table);
}

