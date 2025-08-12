
#ifndef HASH_TABLE_H
#define HASH_TABLE_H
#include "Defs.h"

typedef struct hashTable_s* hashTable;

hashTable createHashTable(CopyFunction copyKey, FreeFunction freeKey, PrintFunction printKey, CopyFunction copyValue, FreeFunction freeValue, PrintFunction printValue, EqualFunction equalKey, TransformIntoNumberFunction transformIntoNumber, int hashNumber); // create a hash table
status destroyHashTable(hashTable); // destroys a KeyValue pair
status addToHashTable(hashTable, Element key,Element value); // adds an element with key and value to hash table
Element lookupInHashTable(hashTable, Element key); // search for a value of given key in hash table
status removeFromHashTable(hashTable, Element key); // remove an element from hash table using given key
status displayHashElements(hashTable); // display all hash table elements

#endif /* HASH_TABLE_H */
