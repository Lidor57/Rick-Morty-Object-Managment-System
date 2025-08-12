cmake_minimum_required(VERSION 3.28)
project(Assignment_3 C)

set(CMAKE_C_STANDARD 11)

add_executable(Assignment_3
        HashTable.c
        LinkedList.h
        LinkedList.c
        Jerry.h
        Jerry.c
        HashTable.h
        KeyValuePair.h
        KeyValuePair.c
        MultiValueHashTable.c
        MultiValueHashTable.h
        JerryBoreeMain.c)
