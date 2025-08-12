#include "MultiValueHashTable.h"
#include "HashTable.h"
#include "LinkedList.h"

struct MultiValueHashTable {
    int hashTableSize;
    hashTable hash_table;
    FreeFunction freeKey; //free function given by the user
    CopyFunction copyKey; //copy function given by the user
    PrintFunction printKey; // print function given by the user
    EqualFunction equalKey; // is equal function given by the user
    FreeFunction freeValue; //free function given by the user
    CopyFunction copyValue; //copy function given by the user
    PrintFunction printValue; // print function given by the user
    EqualFunction equalValue; // equal value function given by the user
    FreeFunction freeNestedElement; // function that frees the value elements in key value pairs of multi hash table, given by user
    TransformIntoNumberFunction transformIntoNumber; //function given by the user
};

MultiValueHashTable createMultiValueHashTable(CopyFunction copyKey, FreeFunction freeKey, PrintFunction printKey, CopyFunction copyValue, FreeFunction freeValue, FreeFunction freeNestedElement, PrintFunction printValue, EqualFunction equalKey, EqualFunction equalValue, TransformIntoNumberFunction transformIntoNumber, int hashNumber) {
    if (copyKey == NULL || freeKey == NULL || printKey == NULL || copyValue == NULL || freeValue == NULL || freeNestedElement == NULL || printValue == NULL || equalKey == NULL || equalValue == NULL || transformIntoNumber == NULL || hashNumber == 0) {
        // null inputs
        return NULL;
    }

    MultiValueHashTable multi_value_hash_table = malloc(sizeof(struct MultiValueHashTable)); // allocate space in memory for multi hash table
    if (multi_value_hash_table == NULL) {
        return NULL; //allocation failed
    }

    multi_value_hash_table -> hashTableSize = hashNumber; // assign user given hash table size
    // initialize hash table with fitting functions, will use freeNestedElements for freeing its values
    multi_value_hash_table -> hash_table = createHashTable(copyKey, freeKey, printKey, copyValue, freeNestedElement, printValue, equalKey, transformIntoNumber, multi_value_hash_table->hashTableSize);
    if (multi_value_hash_table -> hash_table == NULL) { // failed allocation
        free(multi_value_hash_table); // free the multi table itself
        return NULL;
    }
    multi_value_hash_table -> copyKey = copyKey; //assign fitting copyKey function to structure's function
    multi_value_hash_table -> freeKey = freeKey; //assign fitting freeKey function to structure's function
    multi_value_hash_table -> equalKey = equalKey; //assign fitting equalKey function to structure's function
    multi_value_hash_table -> printKey = printKey; //assign fitting printKey function to structure's function
    multi_value_hash_table -> copyValue = copyValue; //assign fitting copyValue function to structure's function
    multi_value_hash_table -> freeValue = freeValue; //assign fitting freeValue function to structure's function
    multi_value_hash_table -> printValue = printValue; //assign fitting printValue function to structure's function
    multi_value_hash_table -> equalValue = equalValue; // assign fitting equalValue function given by the user
    multi_value_hash_table -> freeNestedElement = freeNestedElement; // assign fitting freeNestedElement function given by the user
    multi_value_hash_table -> transformIntoNumber = transformIntoNumber; //assign fitting transformToInt function to structure's function
    return multi_value_hash_table;
}

status destroyMultiValueHashTable(MultiValueHashTable multi_value_hash_table) {
    if (multi_value_hash_table == NULL) { // null inputs
        return failure;
    }
    if (destroyHashTable(multi_value_hash_table->hash_table) == failure) { //destroy hash table returned failure
        return failure;
    }
    //destroy hash table successfully destroyed
    free(multi_value_hash_table); // free the object itself
    return success;
}

status addToMultiValueHashTable(MultiValueHashTable multi_value_hash_table, Element key, Element value) {
    if(multi_value_hash_table == NULL|| key == NULL || value == NULL) { // null inputs
        return failure;
    }

    LinkedList key_values_list = (LinkedList) lookupInHashTable(multi_value_hash_table->hash_table, key); // look for key's mapped value (linked list)
    if (key_values_list == NULL) {
        // key doesn't exist in hash table, create a list (mapped value) for the given key
        key_values_list = createLinkedList(multi_value_hash_table -> copyValue, multi_value_hash_table -> freeValue, multi_value_hash_table -> printValue, multi_value_hash_table -> equalValue); // pass all value functions to the list
        if (key_values_list == NULL) { // failed allocation
            return failure;
        }
        status add_hash_status = addToHashTable(multi_value_hash_table ->hash_table, multi_value_hash_table -> copyKey(key), key_values_list); //every KeyValuePair will have linked list values
        if (add_hash_status == failure) { //one of the actions failed
            return failure;
        }
    }
    //key already has a list with values
    return appendNode(key_values_list, value); //append given value to all values mapped to the key, and return append status
}


status displayMultiValueHashElementsByKey(MultiValueHashTable multi_value_hash_table, Element key){
    if (multi_value_hash_table == NULL || key == NULL) { //null inputs
        return failure;
    }

    LinkedList key_values_list = lookupInHashTable(multi_value_hash_table -> hash_table, key); // look for key's mapped value (linked list)
    if (key_values_list == NULL) { // no value mapped to this key
       return failure;
    }
    if (multi_value_hash_table -> printKey == NULL) { // received null print function from user
        return failure;
    }
    multi_value_hash_table -> printKey(key); // print key using user given function
    return displayList(key_values_list); // display the list value mapped to the given key
}

Element lookupInMultiValueHashTable(MultiValueHashTable multi_value_hash_table, Element key) {
    if (multi_value_hash_table == NULL || key == NULL) { // null inputs
        return NULL;
    }

    return lookupInHashTable(multi_value_hash_table -> hash_table, key); // use hash table's lookup function to find value mapped to key
}

status removeFromMultiValueHashTable(MultiValueHashTable multi_value_hash_table, Element key, Element value) {
    if (multi_value_hash_table == NULL || key == NULL || value == NULL) { // null inputs
        return failure;
    }

    LinkedList key_values_list = (LinkedList) lookupInHashTable(multi_value_hash_table -> hash_table, key); // look
    if (key_values_list == NULL) { //key doesn't exist in multi hash table
        return failure;
    }
    //key exists in multi hash table
    if (deleteNode(key_values_list, value) == failure) { //value doesn't appear in key's values list
        return failure;
    }
    if (getLengthList(key_values_list) == 0) { //no more values left in the current key's list
        if (removeFromHashTable(multi_value_hash_table -> hash_table, key) == failure) {
            return failure;
        }
    }
    return success;
}