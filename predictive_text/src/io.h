#ifndef IO_H
#define IO_H

#include "hashtable.h"

// File handling functions
void load_dictionary(struct HashTable *table, const char *filename);
void load_frequencies(struct HashTable *table, const char *filename);
void save_frequencies(struct HashTable *table, const char *filename);

#endif // IO_H
