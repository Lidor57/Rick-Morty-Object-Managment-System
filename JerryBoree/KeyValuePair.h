#ifndef KEYVALUEPAIR_H
#define KEYVALUEPAIR_H
#include "Defs.h"

typedef struct KeyValuePair* KeyValuePair;

KeyValuePair createKeyValuePair(CopyFunction copyKey, FreeFunction freeKey, PrintFunction printKey, CopyFunction copyValue, FreeFunction freeValue, PrintFunction printValue, EqualFunction equalKey, Element key, Element value); //creates a KeyValue Pair
status destroyKeyValuePair(KeyValuePair); //destroys a KeyValue pair
status displayValue(KeyValuePair); //prints value of the value of the pair
status displayKey(KeyValuePair); //prints value of key of the pair
Element getValue(KeyValuePair); //returns the value of the pair
Element getKey(KeyValuePair); //returns the key of the pair
bool isEqualKey(KeyValuePair, Element key); // checks equality with given key equals given KeyValuePair's key
KeyValuePair copyKeyValuePair(KeyValuePair); // copies the KeyValue pair and returns the copy

#endif