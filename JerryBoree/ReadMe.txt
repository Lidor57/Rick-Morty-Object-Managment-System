Code's structure:
My program includes 4 generic ADT structures that I will use and can be seen in the files. Files:
1. Linked List - .h and .c files. Implements a generic doubly Linked List for dynamic collections of data. 
   Implemented using nodes that will hold pointers to the previous and next nodes, and will also hold the data inside them. 
   Will be used across the whole program.
2. Key Value Pair - .h and .c files. Represents a generic key-value pair, will be used in the hash tables mainly.
   Implemented using key and value attributes.
3. Hash Table - .h and .c files. Generic hash table to support storing the data in a key and mapped value structure.
4. Multi Value Hash Table - .h and .c files. Extended hash table that supports multiple values for a single key.
5. Jerry - .h and .c files. Implements a Jerry object with various attributes.
6. JerryBoreeMain - .c file. Uses all of the files above to create a boree for all the jerries in the system.

My design:
I decided to design the system in a way that allows the user to find his jerry in O(1) average time, and without knowing how the system does it (on the inside). All of the structures are generic ADT that only allow a simple interface. The program will hold a few structures to maintain it:
Linked list containing all the jerries, hash table based on ID as keys and values are pointers to jerries, multi value hash table based on characteristics as key and values are linked lists which hold pointers to jerries that have the characteristic key, and also a planets pointers array.
Both the hash table and multi value hash table perform a deep copy of their keys when storing them in the system, this happens so that when a characteristic is removed, it will not harm the rest of the structures. 
Both the hash table and multi value hash table are given free functions that free the deep copied key strings in them (characteristic name and ID string).

Hash table:
I implemented my hash table using Linked Lists to perform chaining to handle collisions of keys. In every linked list (bucket) there will be key value pairs stored as its elements. At first, the linked lists will be created but will hold nothing in them, then I iterate over the jerries linked list and add them. This way, the user can pull the data quickly using a jerry ID. My hash table size is based on the number of jerries. First I read the file and store all the jerries in linked list, and then find its size and use a helper function I created to find the closest prime number bigger than it, this way it is promised that searching the hash table will occur in O(1) average time. The hash table receives a "dummy" free functions for the jerry pointer values, so that the responsibility for removing the jerries from the system will be the all jerries linked list's responsibility only.

Multi Value Hash Table:
I implemented this extension of hash table mainly using the regular hash table. The structure will hold a hash table as it's way of storing data, but the main difference is that the key value pairs inside the linked lists (buckets) will hold a unique key, but a linked list as its value to support multi values per key. The sturcture will be based on the same hash function provided by the user, and its size will be determined using a helper function that counts all the characteristics given in the file, this way the data is likely to be pulled at a 0(1) average time. Free functions received are a "dummy" free function to release the pointer of the jerry values inside the linked lists (again, to prevent over deleting), and a destroyNested function that will destroy the nested linked lists (values of multi hash table) and free their nodes.

