#include "Jerry.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Origin* Create_Origin(Planet* planet1, char* origin_name); // helper function for creating an Origin object
status Destroy_Origin(Origin* origin1); //helper function for destroying an Origin object
// helper function to destroy a single characteristic when there's only one in the list
void Destroy_only_characteristic(Jerry* jerry1,PhysicalCharacteristics* characteristic1);
PhysicalCharacteristics* Create_Physical_Characteristics(char* character_name, float character_value); // helper function for creating a physical characteristic object
status Destroy_Characteristics(PhysicalCharacteristics* characteristic1); //helper func that destroys a given physical characteristic object, cleans all memory related to it


Jerry* Create_Jerry(char* jerry_id, int happiness_level, Planet* jerry_origin_planet, char* jerry_origin_name) {
    if (jerry_id == NULL || jerry_origin_planet == NULL || jerry_origin_name == NULL) { // empty pointer inputs
        return NULL;
    }
    Jerry* jerry1 = (Jerry*) malloc(sizeof(Jerry)); // allocate memory for a new Jerry object
    if (jerry1 == NULL) { // failed allocation for Jerry object
        return NULL;
    }
    jerry1 -> jerry_id = (char*) malloc(strlen(jerry_id) + 1); // Allocate memory for the jerry_id string
    if (jerry1 -> jerry_id == NULL) { // failed allocation for jerry_id
        free(jerry1);  // free Jerry object because of failed allocation
        return NULL;
    }
    strcpy(jerry1 -> jerry_id, jerry_id); // copy the given jerry_id into the allocated memory
    jerry1 -> happiness_level = happiness_level; // set happiness level
    jerry1 -> jerry_origin = Create_Origin(jerry_origin_planet, jerry_origin_name);; // set origin for Jerry
    if (jerry1 -> jerry_origin == NULL) { //allocation failed
        Destroy_Jerry(jerry1);
        return NULL;
    }
    jerry1 -> num_of_characteristics = 0; // initialize number of characteristics to 0
    jerry1 -> character_list = NULL; // no characteristics initially

    return jerry1; // return created Jerry object
}

Planet* Create_Planet(char* planet_name, float x, float y, float z) {
    if (planet_name == NULL) { //checks empty pointer input
        return NULL;
    }
    Planet* planet1 = (Planet*) malloc(sizeof(Planet)); // allocate memory for a new Planet object
    if (planet1 != NULL) {
        planet1 -> planet_name = (char*) malloc(strlen(planet_name) + 1); // allocate memory for the planet_name string
        if (planet1 -> planet_name == NULL) { // failed allocation for planet_name
            free(planet1); // free Planet object if allocation fails
            return NULL;
        }
        strcpy(planet1->planet_name, planet_name); // copy the planet_name into allocated memory
        planet1-> x = x; // set x coordinate of the planet
        planet1-> y = y; // set y coordinate of the planet
        planet1-> z = z; // set z coordinate of the planet
    }
    return planet1; // return created Planet object
}

PhysicalCharacteristics* Create_Physical_Characteristics(char* character_name, float character_value) {
    if (character_name == NULL) { //checks empty pointer input
        return NULL; //exit the function if empty input
    }
    PhysicalCharacteristics* characteristic1 = (PhysicalCharacteristics*) malloc(sizeof(PhysicalCharacteristics)); // allocate memory for a new characteristic
    if (characteristic1 == NULL) { //allocation for characteristic1 failed
        return NULL;
    }
    characteristic1 -> character_name = (char*) malloc(strlen(character_name) + 1);  // allocate memory for the character_name string
    if (characteristic1 -> character_name == NULL) {  // failed allocation for character_name
        free(characteristic1); // free characteristic object if allocation fails
        return NULL;
    }
    strcpy(characteristic1->character_name, character_name); // copy character_name into allocated memory
    characteristic1->character_value = character_value; // set the character's value
    return characteristic1; // return created characteristic object
}

Origin* Create_Origin(Planet* planet1, char* origin_name) {
    if (planet1 == NULL || origin_name == NULL) { //checks empty pointer inputs
        return NULL;
    }
    Origin* origin1 = (Origin*) malloc(sizeof(Origin));  // allocate memory for a new Origin object
    if (origin1 == NULL) { //allocation failed
        return NULL;
    }
    origin1->origin_name = (char*) malloc(strlen(origin_name) + 1); // allocate memory for the origin_name string
    if (origin1->origin_name == NULL) { // failed allocation for origin_name
        free(origin1); // free Origin object if allocation fails
        return NULL;
    }
    origin1->origin_planet = planet1; // set the planet for the origin
    strcpy(origin1->origin_name, origin_name); // copy origin_name into allocated memory
    return origin1; // return created Origin object
}

bool Check_Characteristic(Jerry* jerry1, char *character_name) {
    if (jerry1 == NULL || character_name == NULL) { //checks empty pointer inputs
        return false;
    }
    for (int i = 0; i < jerry1->num_of_characteristics; i++) { // loop through characteristics list
        if (strcmp(jerry1->character_list[i]->character_name, character_name) == 0) { // check if characteristic matches
            return true; // characteristic found
        }
    }
    return false; // characteristic not found
}

status Add_PhysicalCharacteristics(Jerry* jerry1, char* character_name, float value) {
    if (jerry1 == NULL || character_name == NULL) { //empty pointer inputs
        return failure;
    }
    PhysicalCharacteristics* new_characteristic = Create_Physical_Characteristics(character_name, value);
    if (jerry1 -> num_of_characteristics == 0) { //jerry currently doesn't have any characteristics
        jerry1 -> character_list = (PhysicalCharacteristics **) malloc(sizeof(PhysicalCharacteristics)); //allocate memory place for characteristic list
        if (jerry1 -> character_list == NULL) { //allocation failed
            Destroy_Characteristics(new_characteristic); //deallocate character we just malloc'd
            Destroy_Jerry(jerry1); //deallocate jerry
            return failure;
        }
        else {  //allocation worked
            jerry1->character_list[0] = new_characteristic; // add the first characteristic
            if (jerry1->character_list[0] == NULL) { //allocation failed
                Destroy_Characteristics(new_characteristic); //deallocate character we just malloc'd
                Destroy_Jerry(jerry1);
                return failure;
            }
            jerry1 -> num_of_characteristics = 1; // update the number of characteristics
        }
    }
    else { //jerry already has some characteristics
        // allocate memory for character list
        PhysicalCharacteristics** temp_characteristics_list = (PhysicalCharacteristics **) realloc(jerry1 ->character_list, (jerry1 -> num_of_characteristics + 1) * sizeof(PhysicalCharacteristics));
        if (!temp_characteristics_list) { //allocation failed
            Destroy_Characteristics(new_characteristic); //deallocate character we just malloc'd
           Destroy_Jerry(jerry1); //free Jerry object
            return failure;
        }
        else { //allocation worked
            jerry1-> character_list = temp_characteristics_list; // update the character list pointer
            jerry1-> character_list[jerry1-> num_of_characteristics] = new_characteristic; // add new characteristic
            if (jerry1 -> character_list[jerry1-> num_of_characteristics] == NULL) { //allocation failed
                Destroy_Characteristics(new_characteristic); //deallocate character we just malloc'd
                Destroy_Jerry(jerry1);
                return failure;
            }
            jerry1-> num_of_characteristics++; // update the number of characteristics
        }
    }
    return success;
}

status Delete_PhysicalCharacteristics(Jerry* jerry1, char* character_name) {
    if (jerry1 == NULL || character_name == NULL || jerry1 -> num_of_characteristics == 0) { //checks empty pointer inputs
        return failure;
    }
    if (jerry1 -> num_of_characteristics == 1) { //jerry only has one characteristic
        if (strcmp(jerry1 -> character_list[0]->character_name, character_name) == 0) { //find the character to remove, free all related memory
            Destroy_only_characteristic(jerry1, jerry1 -> character_list[0]); //remove characteristic
            return success; //character has been successfully removed
        }
    }
    if (jerry1 -> num_of_characteristics != 0) { //jerry has moer than one characteristic
        for (int i=0; i < jerry1 -> num_of_characteristics; i++) {
            if (strcmp(jerry1 -> character_list[i]->character_name, character_name) == 0) {
                //find the character to remove
                Destroy_Characteristics(jerry1 ->character_list[i]); //remove characteristic
                jerry1 -> character_list[i] = NULL;

                if (i == jerry1 -> num_of_characteristics - 1) { //deleted last element in characteristics list
                    jerry1 -> num_of_characteristics--;
                    PhysicalCharacteristics** temp_characteristic_list = (PhysicalCharacteristics **) realloc(jerry1 -> character_list, jerry1 -> num_of_characteristics * sizeof(PhysicalCharacteristics));
                    if (!temp_characteristic_list) { //realloc failed
                        Destroy_Jerry(jerry1);
                        return failure;
                    }
                    jerry1 -> character_list = temp_characteristic_list; //realloc succeeded
                    return success;
                }
                //deleting nor the last or the only element in characteristic list
                for (int j=i; j<jerry1 -> num_of_characteristics - 1; j++) {
                    jerry1 -> character_list[j] = jerry1 -> character_list[j + 1]; //shift all characteristics left
                }
                jerry1 ->num_of_characteristics--;
                PhysicalCharacteristics** temp_list = (PhysicalCharacteristics **) realloc(jerry1 -> character_list, jerry1 -> num_of_characteristics * sizeof(PhysicalCharacteristics));
                if (!temp_list){
                    for (int k = 0; k < jerry1->num_of_characteristics; k++) {
                        Destroy_Characteristics(jerry1 ->character_list[k]); // free all characteristics
                    }
                    Destroy_Jerry(jerry1); //free jerry
                    return failure;
                }
                jerry1 -> character_list = temp_list; //realloc worked, point to the new characteristic list
                return success;
            }
        }
        return failure; //couldn't find the given characteristic name in the
    }
    return failure; // none of the cases above passed, return failure
}


status Print_Jerry(Jerry* jerry1) {
    if (jerry1 == NULL) { //null input
        return failure;
    }
    Planet* jerry_planet_copy = jerry1->jerry_origin->origin_planet; //variable for better looking code
    //print commands
    printf("Jerry , ID - %s : \n", jerry1->jerry_id);
    printf("Happiness level : %d \n", jerry1->happiness_level);
    printf("Origin : %s \n", jerry1->jerry_origin->origin_name);
    printf("Planet : %s (%.2f,%.2f,%.2f) \n", jerry_planet_copy->planet_name,
        jerry_planet_copy->x, jerry_planet_copy->y, jerry_planet_copy->z);
    if (jerry1->num_of_characteristics != 0) { //jerry has characteristics
        printf("Jerry's physical Characteristics available : \n\t");
        for (int i=0; i < jerry1->num_of_characteristics; i++) {
            printf("%s : %.2f ", jerry1->character_list[i]->character_name, jerry1->character_list[i]->character_value);
            if (i < jerry1->num_of_characteristics - 1) { //checks if reached the last characteristic yet
                printf(", ");
            }
            else { //last characteristic, next line
                printf("\n");
            }
        }
    }
    return success;
}
status Print_Planet(Planet* planet1) {
        if (planet1 == NULL) {
            return failure;
        }
        printf("Planet : %s (%.2f,%.2f,%.2f) \n", planet1->planet_name, planet1->x, planet1->y, planet1->z);
        return success; //successfully printed planet
}


status Destroy_Planet(Planet* planet1) {
    if (planet1 == NULL) return failure; // received a null pointer
    if (planet1 -> planet_name != NULL) {
        free(planet1 -> planet_name); //first, free the name in planet in memory (array of chars)
        planet1 -> planet_name = NULL;
    }
    free(planet1); //then, free the memory of the rest of the planet object
    planet1 = NULL;
    return success;
}

status Destroy_Origin(Origin* origin1) {
    if (origin1 == NULL) return failure; // received a null pointer
    if (origin1 -> origin_name != NULL) {
        free(origin1 -> origin_name); // free the name in planet in memory (array of chars*)
        origin1 -> origin_name = NULL;
    }
    free(origin1); // free the memory of the rest of the planet object
    origin1 = NULL;
    return success;
}

status Destroy_Jerry(Jerry* jerry1) {
    if (jerry1 == NULL) return failure; // received a null pointer
    if (jerry1 -> jerry_id != NULL) { //only if didnt receive null attribute
        free(jerry1 -> jerry_id); // free Jerry's id in memory (array of chars*)
        jerry1 -> jerry_id = NULL;
    }
    if (jerry1 -> character_list != NULL) { // check if Jerry has characteristics
        for (int i = 0; i < jerry1->num_of_characteristics; i++) { //clean every characteristic of jerry
            Destroy_Characteristics(jerry1->character_list[i]); //destroy the current characteristic
        }
        free(jerry1 ->character_list); // free Jerry's character list in memory (array of PC's)
        jerry1 -> character_list = NULL;
    }
    if (jerry1 -> jerry_origin != NULL) { //free Jerry's origin in memory
        Destroy_Origin(jerry1 ->jerry_origin); //free Jerry's origin
    }
    free(jerry1); // free Jerry in memory (object)
    jerry1 = NULL;
    return success;
}

status Destroy_Characteristics(PhysicalCharacteristics* characteristic1) {
    if (characteristic1 == NULL) return failure; // received a null pointer
    if (characteristic1 ->character_name != NULL) {
        free(characteristic1 -> character_name); //first, free the characteristic name (char*)
        characteristic1 -> character_name = NULL;
    }
    free(characteristic1); // free physical character object
    characteristic1 = NULL;
    return success;
}

void Destroy_only_characteristic(Jerry* jerry1,PhysicalCharacteristics* characteristic1) { //helper function to destroy characteristic when characteristic count is only 1
    Destroy_Characteristics(characteristic1); //free physical character object
    free(jerry1 -> character_list); //free the empty character list
    jerry1 -> character_list = NULL;
    jerry1 -> num_of_characteristics = 0; //no characteristics left
}