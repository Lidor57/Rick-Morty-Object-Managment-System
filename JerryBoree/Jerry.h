#ifndef JERRY_H
#define JERRY_H

#include "Defs.h"

typedef struct Planet { //Planet object
    char *planet_name; //Planet's name
    float x, y, z; //Planet's coordinates - x,y,z
} Planet;

typedef struct Origin { //Origin object
    Planet* origin_planet; //Origin's Planet
    char *origin_name; //Origin's name
} Origin;

typedef struct PhysicalCharacteristics { //Physical Characteristics object
    char *character_name; //Physical Characteristic's name
    float character_value; //Physical Characteristic's value
} PhysicalCharacteristics;

typedef struct Jerry { //Jerry object
    char *jerry_id; //Jerry's ID
    int happiness_level; //Jerry's Happiness Level
    Origin* jerry_origin; //Jerry's Origin
    PhysicalCharacteristics** character_list; //Jerry's physical characteristics list
    int num_of_characteristics; //Jerry's number of characteristic 
} Jerry;

Jerry* Create_Jerry(char *jerry_id, int happiness_level, Planet* jerry_origin_planet, char* jerry_origin_name); //Creates a jerry object
Planet* Create_Planet(char *planet_name, float x, float y, float z); //Creates a planet object function
bool Check_Characteristic(Jerry* jerry1, char* character_name); //Checks if jerry has the specified physical characteristic
status Add_PhysicalCharacteristics(Jerry* jerry1,char* character_name, float value); //adds a physical characteristic to a given jerry
status Delete_PhysicalCharacteristics(Jerry* jerry1,char* character_name); //deletes a physical characteristic from a given jerry
status Print_Jerry(Jerry* jerry1); //prints a given jerry object
status Print_Planet(Planet* planet1); //prints a given planet object
status Destroy_Jerry(Jerry* jerry1); //destroys a given jerry object, cleans all memory related to it
status Destroy_Planet(Planet* planet1); //destroys a given planet object, cleans all memory related to it

#endif