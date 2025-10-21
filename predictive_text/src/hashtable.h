// header for hash table module

// section 1:
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#define TABLE_SIZE 5009
#define MAX_WORD_LEN 64

// struct defination 
struct node{
    char *word; 
    int frequency;
    struct node * next;
};

struct HashTable{
    struct node **buckets;
    int size;
};

struct HashTable* init_table(int size);
void free_table(struct HashTable* table);
unsigned int hash_function(const char *word , int size);
void insert_word(struct HashTable* table , const char * word);
struct node*find_word_node(struct HashTable* table, const char * word);
void increment_word_frequency(struct HashTable* table, const char* word);
int collect_prefix_matches(struct HashTable* table , const char *prefix,struct node** results);

#endif // HASHTABLE_H


