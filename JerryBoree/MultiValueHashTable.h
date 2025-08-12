#ifndef MULTI_VALUE_HASH_TABLE_H
#define MULTI_VALUE_HASH_TABLE_H
#include "Defs.h"

typedef struct MultiValueHashTable* MultiValueHashTable;

MultiValueHashTable createMultiValueHashTable(CopyFunction copyKey, FreeFunction freeKey, PrintFunction printKey, CopyFunction copyValue, FreeFunction freeValue, FreeFunction freeNested, PrintFunction printValue, EqualFunction equalKey, EqualFunction equalValue, TransformIntoNumberFunction transformIntoNumber, int hashNumber); // creates a Multi Value hash table
status destroyMultiValueHashTable(MultiValueHashTable); // destroys multi value hash table
status addToMultiValueHashTable(MultiValueHashTable, Element key, Element value); // adds a key and value and maps it to the multi hash table
Element lookupInMultiValueHashTable(MultiValueHashTable, Element key); // searches in multi hash table by key and returns its value
status removeFromMultiValueHashTable(MultiValueHashTable, Element key, Element value); // removes a given key and value from table
status displayMultiValueHashElementsByKey(MultiValueHashTable, Element key); // displays the value mapped to the given key

#endif