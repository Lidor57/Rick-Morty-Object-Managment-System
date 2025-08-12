#include "LinkedList.h"

/* Implementation of a generic doubly linked list.
 * The structure includes operations such as:
 * Creating and destroying linked list.
 * Adding and deleting elements (by value).
 * Searching for elements in the list.
 * Displaying the list.
 */

typedef struct Node {
    Element data; //data stored in each node
    struct Node *next; //pointer to the next node in the linked list
    struct Node *prev; //pointer ot the previous node in the linked list
    // add if neccesary - int data_size; //size of each node in memory
} Node;


Node* findNodeInList(LinkedList linkedList, Element node_data); //helper function that finds node given its data

struct LinkedList {
    int currListSize; // list's current size (number of elements in it)
    Node* head; //pointer to the first node in the linked list
    Node* tail; // index of the last element currently in the linked list
    CopyFunction copyFunc; //copy function given by the user
    FreeFunction freeFunc; //free function given by the user
    PrintFunction printFunc; // print function given by the user
    EqualFunction equalFunc; // is equal function given by the user
};

LinkedList createLinkedList (CopyFunction copyFunction, FreeFunction freeFunction, PrintFunction printFunction, EqualFunction equalFunction) {
    if (copyFunction == NULL || printFunction == NULL || equalFunction == NULL || freeFunction == NULL) { // null input
        return NULL;
    }
    LinkedList linkedlist = (LinkedList) malloc(sizeof(struct LinkedList)); //allocate memory space for linked list
    if (linkedlist == NULL) { // allocation failed
        return NULL;
    }
    linkedlist -> head = NULL; // initialize linked list's head to null
    linkedlist -> tail = NULL; // initialize linked list's tail to null
    linkedlist -> currListSize = 0; //initialize current linked list size to 0
    linkedlist -> copyFunc = copyFunction; //assign fitting copyFunction to structure's function
    linkedlist -> freeFunc = freeFunction; //assign fitting freeFunction to structure's function
    linkedlist -> printFunc = printFunction; //assign fitting printFunction to structure's function
    linkedlist -> equalFunc = equalFunction; //assign fitting equalFunction to structure's function
    return linkedlist;
}

status destroyList(LinkedList linkedlist) {
    if (linkedlist == NULL) { // null input
        return failure;
    }

    Node* currentNode = linkedlist -> head; //start looping from head of list
    while (currentNode != NULL) { //until end of list
        Node *nextNode = currentNode->next; //save next node before freeing
        if (linkedlist -> freeFunc != NULL) { //checks if free function given to list is NULL
            if (currentNode -> data != NULL) { //checks if node's data is NULL
                linkedlist -> freeFunc(currentNode -> data); //frees the node's data using the given free function
            }
        }
        free(currentNode); //free the node itself
        currentNode = nextNode; // next node in iteration
    }
    free(linkedlist); // all nodes freed, only list left
    return success;
}

status appendNode(LinkedList linkedList, Element node) {
    if (linkedList == NULL || node == NULL) { // null input
        return failure;
    }

    Node * newNode = (Node*)malloc(sizeof(Node)); //allocate memory for new node
    if (!newNode) { //failed node malloc
        return failure;
    }
    newNode -> data = node; //attach data to the new node
    newNode -> next = NULL; //last node in linked list
    if (linkedList -> head == NULL) { //empty linked list
        newNode -> prev = NULL;
        linkedList -> head = newNode;
        linkedList -> tail = newNode;
        linkedList -> currListSize++; //size increases to 1
        return success;
    }
    // linked list isnt empty
    newNode -> prev = linkedList -> tail; // newNode previous node in the current list tail
    linkedList -> tail -> next = newNode; // previously last node points to newNode
    linkedList -> tail = newNode; //newNode is the new tail
    linkedList -> currListSize++; //list size increases
    return success;
}

status deleteNode(LinkedList linkedList, Element node_data) {
    if (linkedList == NULL || node_data == NULL) { //null input
        return failure;
    }
    if (linkedList -> head == NULL) { //empty list
        return failure;
    }

    Node* node_to_delete = findNodeInList(linkedList, node_data); //find node wanted for deletion
    if (node_to_delete == NULL) { //node wasn't found
        return failure;
    }
    //node exists
    if (node_to_delete == linkedList->head) { //node is the head
        linkedList->head = node_to_delete -> next; //update head to next node
        if (linkedList->head != NULL) {
            linkedList->head->prev = NULL; // new head's prev should be null
        } else { //list only had one node
            linkedList->tail = NULL; // List becomes empty
        }
    }

    else if (node_to_delete == linkedList -> tail) { //node is the tail
        linkedList -> tail = node_to_delete -> prev; // update tail to previous node
        if (linkedList -> tail != NULL) {
            if (getLengthList(linkedList) == 2) {
                //list had 2 nodes before deletion
                linkedList -> head = linkedList -> tail;
            }
            linkedList -> tail -> next = NULL; // new tail's next should be null
        }
    }
    //node is in the middle
    else {
        node_to_delete -> prev -> next = node_to_delete -> next; //link previous node to next node
        node_to_delete -> next -> prev = node_to_delete -> prev; //link next node to previous node
    }

    //free the node's data and the node itself
    linkedList->freeFunc(node_to_delete -> data); //free the Element stored in the node
    free(node_to_delete); //free the Node structure
    //update list size
    linkedList->currListSize--;

    return success;
}

status displayList(LinkedList linkedList) {
    if (linkedList == NULL) { // null input
        return failure;
    }
    Node* current_node = linkedList -> head; //start printing from head of list
    while (current_node != NULL) {
        //loop until the end of list
        //stop when reached the end of the list
        if (linkedList -> printFunc(current_node -> data) == failure) { //use print func given, if failure return it
            return failure;
        }
        current_node = current_node -> next;
    }
    return success;
}


int getLengthList (LinkedList linkedlist) {
    return linkedlist -> currListSize;
}

Element getDataByIndex(LinkedList linkedList, int nodeIndex) {
    if (linkedList == NULL || nodeIndex < 1 || linkedList -> head == NULL) { //invalid index/null list/empty list
        return NULL;
    }
    Node* current_node = linkedList -> head;
    for (int i = 0; i < nodeIndex - 1; i++) { // loop until reached the desired node's index
        if (current_node -> next == NULL) { // reached end of list and index wasn't found
            return NULL;
        }
        current_node = current_node -> next; // next node in loop iteration
    }
    return current_node -> data; //return the copy of node wanted
}


Element searchByKeyInList(LinkedList linkedList, Element node_key) {
    if (linkedList == NULL || node_key == NULL) { // null input
        return NULL;
    }
    Node* current_node = findNodeInList(linkedList, node_key);
    if (current_node == NULL) { // node wasn't found
        return NULL;
    }
    return current_node -> data;
}

Node* findNodeInList(LinkedList linkedList, Element node_data) { // helper function that returns the node if exists in linked list
    if (linkedList == NULL || node_data == NULL) {
        return NULL;
    }
    Node* current_node = linkedList -> head;
    while (current_node != NULL) {
        if (linkedList -> equalFunc(current_node ->data,node_data)) { // found node in linked list
            return current_node;
        }
        current_node = current_node -> next; //go to next node in iteration
    }
    return NULL; // node not found in linked list
}