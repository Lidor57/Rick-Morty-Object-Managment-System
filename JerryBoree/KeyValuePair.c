#include "KeyValuePair.h"

/* Implementation of a generic Key-Value pair.
 * The structure includes operations such as:
 * Create and destroy pair.
 * display key or value of pair
 * return the key or value of the pair
 * compare two pairs
 * copy a pair.
 */


struct KeyValuePair {
    Element key; //pointer to key of pair
    Element value; //pointer to value of pair
    FreeFunction freeKey; //free function given by the user
    CopyFunction copyKey; //copy function given by the user
    PrintFunction printKey; // print function given by the user
    EqualFunction equalKey; // is equal function given by the user
    FreeFunction freeValue; //free function given by the user
    CopyFunction copyValue; //copy function given by the user
    PrintFunction printValue; // print function given by the user
};

KeyValuePair createKeyValuePair(CopyFunction copyKey, FreeFunction freeKey, PrintFunction printKey, CopyFunction copyValue, FreeFunction freeValue, PrintFunction printValue, EqualFunction equalKey, Element key, Element value){
    if (copyKey == NULL || freeKey == NULL || printKey == NULL || copyValue == NULL || freeValue == NULL || printValue == NULL || equalKey == NULL || key == NULL || value == NULL) { //check null inputs
        return NULL;
    }
    KeyValuePair newKeyValuePair = (KeyValuePair) malloc(sizeof(struct KeyValuePair));
    if (newKeyValuePair == NULL) { //failed allocation
        return NULL;
    }
    newKeyValuePair -> freeKey = freeKey; //assign fitting freeKey function to structure's function
    newKeyValuePair -> copyKey = copyKey; //assign fitting copyKey function to structure's function
    newKeyValuePair -> printKey = printKey; //assign fitting printKey function to structure's function
    newKeyValuePair -> equalKey = equalKey; //assign fitting equalKey function to structure's function
    newKeyValuePair -> copyValue = copyValue; //assign fitting copyValue function to structure's function
    newKeyValuePair -> printValue = printValue; //assign fitting printValue function to structure's function
    newKeyValuePair -> freeValue = freeValue; //assign fitting freeValue function to structure's function
    newKeyValuePair -> key = key; //assign given key to structure's key
    newKeyValuePair -> value = value; //assign given value to structure's value
    return newKeyValuePair;
}

status destroyKeyValuePair(KeyValuePair key_value_pair) {
    if (key_value_pair == NULL) { //null check
        return failure;
    }
    if (key_value_pair -> key != NULL) { // checks if key is NULL
        if (key_value_pair -> freeKey != NULL) { // checks if given free function is NULL
            if (key_value_pair -> freeKey(key_value_pair -> key) == failure) { // free key of pair
                return failure; // free function returned failure
            }
            key_value_pair -> key = NULL; // after freeing, set to NULL
        }
    }
    if (key_value_pair -> value != NULL) { // checks if value is NULL
        if (key_value_pair -> freeValue != NULL) { // checks if given free function is NULL
            if (key_value_pair -> freeValue(key_value_pair -> value) == failure) { // free value of pair
                return failure; //free function returned failure
            }
            key_value_pair -> value = NULL; // after freeing, set to NULL
        }
    }
    free(key_value_pair); // free pair itself
    key_value_pair = NULL; // after freeing, set to NULL
    return success;
}

status displayValue(KeyValuePair key_value_pair) {
    if (key_value_pair == NULL) { //given null pair
        return failure;
    }

    return key_value_pair -> printValue(key_value_pair -> value); //print value of pair using user given print function and return status given
}

status displayKey(KeyValuePair key_value_pair) {
    if (key_value_pair == NULL) { // given null pair
        return failure;
    }

    return key_value_pair -> printKey(key_value_pair -> key); // print key of pair using user given print function and return status given
}

Element getValue(KeyValuePair key_value_pair) {
    if (key_value_pair == NULL) { // given null pair
        return NULL;
    }

    return key_value_pair -> value; // returns a copy of value of pair
}

Element getKey(KeyValuePair key_value_pair) {
    if (key_value_pair == NULL) { //given null pair
        return NULL;
    }

    return key_value_pair -> key; // returns a copy of key of pair
}

bool isEqualKey(KeyValuePair key_value_pair, Element key) {
    if (key_value_pair == NULL || key == NULL) { //null input
        return false;
    }

    return key_value_pair -> equalKey(key, key_value_pair -> key); //checks equality of keys using user given is_equal function
}

KeyValuePair copyKeyValuePair(KeyValuePair key_value_pair) { //performs a deeo copy of a Key Value Pair
    if (key_value_pair == NULL) { // null inputs
        return NULL;
    }
    KeyValuePair newKeyValuePair = (KeyValuePair) malloc(sizeof(struct KeyValuePair)); // allocate memory space for new pair
    if (newKeyValuePair == NULL) { // allocation failed
        return NULL;
    }

    // assign fitting functions
    newKeyValuePair -> freeKey = key_value_pair -> freeKey;
    newKeyValuePair -> copyKey = key_value_pair -> copyKey;
    newKeyValuePair -> printKey = key_value_pair -> printKey;
    newKeyValuePair -> equalKey = key_value_pair -> equalKey;
    newKeyValuePair -> copyValue = key_value_pair -> copyValue;
    newKeyValuePair -> printValue = key_value_pair -> printValue;
    newKeyValuePair -> freeValue = key_value_pair -> freeValue;
    newKeyValuePair -> key = key_value_pair ->  copyKey(key_value_pair -> key); // assign a copy of key to new pair
    newKeyValuePair -> value = key_value_pair -> copyValue(key_value_pair -> value); // assign a copy of value to new pair
    return newKeyValuePair;
}