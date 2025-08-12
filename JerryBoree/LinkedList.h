#ifndef LINKEDLIST_H
#define LINKEDLIST_H
#include "Defs.h"

typedef struct LinkedList* LinkedList;

LinkedList createLinkedList(CopyFunction copyFunction, FreeFunction freeFunction, PrintFunction printFunction, EqualFunction equalFunction); //creates Linked List
status destroyList(LinkedList); //destroys Linked List
status appendNode(LinkedList, Element node); // Adds a node to Linked List
status deleteNode(LinkedList, Element node); // Deletes a node from Linked List
status displayList(LinkedList); // Displays Linked List
Element getDataByIndex(LinkedList, int nodeIndex); // Returns given node index's data
int getLengthList(LinkedList); // Returns length of Linked List
Element searchByKeyInList(LinkedList, Element node_key); // returns value of given Element, if exists

#endif










