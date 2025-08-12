#include "HashTable.h"
#include "LinkedList.h"
#include "KeyValuePair.h"

status displayKeyValuePair(Element keyValuePair); //helper function to adjust (combine) free function given to LinkedList
bool isEqualKeyWrapper(Element pair, Element key); // generic wrapper used to pass to every linked list inside table, given by user

struct hashTable_s {
    int hashTableSize; //size of hash table given by user
    LinkedList* index_table; //array of pointers to linked lists which will represent the array of cells of Hash Table
    FreeFunction freeKey; //free function given by the user
    CopyFunction copyKey; //copy function given by the user
    PrintFunction printKey; // print function given by the user
    EqualFunction equalKey; // is equal function given by the user
    FreeFunction freeValue; //free function given by the user
    CopyFunction copyValue; //copy function given by the user
    PrintFunction printValue; // print function given by the user
    TransformIntoNumberFunction transformIntoNumber; //function given by the user
};

hashTable createHashTable(CopyFunction copyKey, FreeFunction freeKey, PrintFunction printKey, CopyFunction copyValue, FreeFunction freeValue, PrintFunction printValue, EqualFunction equalKey, TransformIntoNumberFunction transformIntoNumber, int hashNumber) {
    if (copyKey == NULL || freeKey == NULL || printKey == NULL || copyValue == NULL  || printValue == NULL || equalKey == NULL || transformIntoNumber == NULL || hashNumber == 0) { //freeValue can be null, holds pointer to other values cant free them
        return NULL;
    }

    hashTable hashTable = malloc(sizeof(struct hashTable_s)); //allocate new Hash Table pointer
    if(hashTable == NULL) { //failed allocation
        return NULL;
    }

    hashTable -> hashTableSize = hashNumber; // assign hash table size
    hashTable -> index_table = malloc(sizeof(LinkedList) * hashNumber); // allocate memory space for new table according to size entered
    if (hashTable -> index_table == NULL) { // allocation failed
        free(hashTable); // free the allocated hash table
        return NULL;
    }
    status failed_allocation = false; //allocation failure check
    // loop based on hash table size, initiate empty lists for every spot in the table
    for(int i = 0; i < hashNumber; i++) {
        hashTable -> index_table[i] = createLinkedList((CopyFunction)copyKeyValuePair, (FreeFunction)destroyKeyValuePair, displayKeyValuePair, isEqualKeyWrapper); //each array cell is a  linked list with KeyValuePair functions
        if (hashTable -> index_table[i] == NULL) {
            //allocation failed
            failed_allocation = true;
            for (int j = i-1; j >= 0; j--) { // clean all hash table allocation until failure
                destroyList(hashTable -> index_table[j]);
            }
            break; // finished deallocating, exit loop
        }
    }
    if (failed_allocation) { // failed allocation one of the lists
        free(hashTable -> index_table); // free the table containing the list
        free(hashTable); // free the structure itself
        return NULL;
    }

    hashTable -> copyKey = copyKey; //assign fitting copyKey function to structure's function
    hashTable -> freeKey = freeKey; //assign fitting freeKey function to structure's function
    hashTable -> equalKey = equalKey; //assign fitting equalKey function to structure's function
    hashTable -> printKey = printKey; //assign fitting printKey function to structure's function
    hashTable -> copyValue = copyValue; //assign fitting copyValue function to structure's function
    hashTable -> freeValue = freeValue; //assign fitting freeValue function to structure's function
    hashTable -> printValue = printValue; //assign fitting printValue function to structure's function
    hashTable -> transformIntoNumber = transformIntoNumber; //assign fitting transformToInt function to structure's function
    return hashTable;
}

status addToHashTable(hashTable hash_table, Element key, Element value) {
    if (hash_table == NULL || key == NULL || value == NULL) { //null input
        return failure;
    }
    KeyValuePair newKeyValuePair = createKeyValuePair(hash_table -> copyKey, hash_table -> freeKey, hash_table -> printKey, hash_table -> copyValue, hash_table -> freeValue, hash_table -> printValue, hash_table -> equalKey, key, value);
    if (newKeyValuePair == NULL) { //failed allocation
        return failure;
    }
    int transformed_key_number = hash_table -> transformIntoNumber(key); // perform calculations on key based on given transformation function
    int pair_location = (transformed_key_number) % hash_table -> hashTableSize; // find the pair designated location (bucket) in the hash table using modulo hash function
    if (searchByKeyInList(hash_table -> index_table[pair_location], key) != NULL) { //key already exists in list
        return failure;
    }
    // key isn't in list
    return appendNode(hash_table -> index_table[pair_location], (Element) newKeyValuePair); //append and then return status

}


status destroyHashTable(hashTable hash_table) {
    if (hash_table == NULL) { // null input
        return failure;
    }
    for (int i = 0; i < hash_table -> hashTableSize; i++) { // iterate the array of Linked List pointers
        LinkedList currentList = hash_table -> index_table[i];
        if (currentList != NULL) {// destroy if valid list
            destroyList(currentList);
        }
        }
    free(hash_table -> index_table); //deallocate memory of pointer to pointer array
    free(hash_table); //eventually, free the object itself
    return success;
}

status displayHashElements(hashTable hash_table) {
    if (hash_table == NULL) { // null input
        return failure;
    }
    for (int i = 0; i < hash_table -> hashTableSize; i++) { //iterate the index_table
        if (hash_table -> index_table[i] == NULL) {
            return failure;
        }
        displayList(hash_table -> index_table[i]); //current list != null
    }
    return success;
}

Element lookupInHashTable(hashTable hash_table, Element key) {
    if (hash_table == NULL || key == NULL) { // null inputs
        return NULL;
    }
    //find the key value pair cell in array
    int transformed_key_number = hash_table -> transformIntoNumber(key);
    int pair_location = (transformed_key_number) % hash_table -> hashTableSize; //minus one for zero indexed
    // find pair in the cell's linked list, if exists
    KeyValuePair desired_pair = (KeyValuePair) searchByKeyInList(hash_table -> index_table[pair_location], key);
    if (desired_pair == NULL) {
        return NULL;
    }
    return getValue(desired_pair); // returned value of fitting key
}

status removeFromHashTable(hashTable hash_table, Element key) {
    if (hash_table == NULL || key == NULL) { //null input
        return failure;
    }
    int transformed_key_number = hash_table -> transformIntoNumber(key); // key transformation
    int pair_location = (transformed_key_number) % hash_table -> hashTableSize; //minus one for zero indexed
    return deleteNode(hash_table -> index_table[pair_location], key); //return status of removal
}

status displayKeyValuePair(Element keyValuePair) { //function that combines both keyValuePair print functions to one function
    if (keyValuePair == NULL) { //null input
        return failure;
    }

    displayKey((KeyValuePair)keyValuePair); //cast to keyValuePair type and print
    displayValue((KeyValuePair)keyValuePair); //cast to keyValuePair type and print
    return success;
    }

bool isEqualKeyWrapper(Element pair, Element key) {
    return (bool)isEqualKey((KeyValuePair)pair, key); //returns a generic version of isEqualKey
}