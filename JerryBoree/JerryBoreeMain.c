#include "LinkedList.h"
#include "KeyValuePair.h"
#include "HashTable.h"
#include "MultiValueHashTable.h"
#include "Jerry.h"

void DestroyAllPlanets(Planet* all_planets_array[], int num_of_planets); //helper function to destroy all planets
Planet* FindPlanet(char* planet_name, int numberOfPlanets, Planet* all_planets_array[]); //helper function that finds planet by given name
int transformKeyIntoNumber (Element string_elem); // key transformation function
Jerry* copyJerry (Jerry* jerry); // copy function for jerry object
bool isEqualJerry (Jerry* jerry1, Jerry* jerry2);
bool isEqualPlanet(Planet* planet1, Planet* planet2);
bool isEqualOrigin (Origin* origin1, Origin* origin2);
bool isEqualCharacteristic(PhysicalCharacteristics* character1, PhysicalCharacteristics* character2);
// different cleaning function for different phases of the program
status CleanAll (Planet* all_planets_array[], int num_of_planets, LinkedList jerries_list, hashTable jerriesID_table, MultiValueHashTable jerriesChar_table);
status CleanPlanetsJerries (Planet* all_planets_array[], int num_of_planets, LinkedList jerries_list);

//functions passed to data structures
Element copyJerryWrapper (Element elem); //transform jerry copy function to generic
status destroyJerryDummyWrapper(Element elem); //dummy generic destroy function that only assigns null and returns success
status destroyActualJerryWrapper(Element elem);
status destroyNestedWrapper(Element elem); // function for destroying values of multi hash table
status printJerryWrapper(Element elem); //transform jerry print function to generic
bool isEqualJerryWrapper (Element elem1, Element elem2); //transform jerry is_equal function to generic
char* copyKeyString (char* key_string); // performs a deep copy of given string
status freeKeyString (char* key_string); // frees string
status printKeyString (char* key_string); // prints string
bool isEqualKeyStrings (char* key_string1, char* key_string2); // checks strings equality
Element copyKeyStringWrapper (Element elem); //turns copy string generic
status freeKeyStringWrapper (Element elem);  //turns free string generic
status printKeyStringWrapper (Element elem);  //turns print string generic
bool isEqualKeyStringsWrapper (Element elem1, Element elem2);  //turns equal string generic

// rest of helper functions
bool isPrime(int num); //helper function to check if a number is prime
int computeHashSize(int num); //function to find the next prime number greater than a given number
int numOfTotalCharacteristics(LinkedList jerries_list); // finds total number of characteristics in the system
float valueOfPC(Jerry* jerry1, char* characteristic_name); // finds the value of Jerry's given characteristic
float absoluteValue (float num); // finds absolute value of floating number



int main(int argc, char *argv[]) {
    int numberOfPlanets = atoi(argv[1]); // first argument, number of planets
    char* filePath = argv[2]; // second argument, configuration file
    Planet* all_planets[numberOfPlanets]; //array with pointers to planets
    LinkedList all_jerries_list = createLinkedList(copyJerryWrapper, destroyActualJerryWrapper, printJerryWrapper, isEqualJerryWrapper); // linked list to hold all jerries in the system
    if (all_jerries_list == NULL) {
        printf("A memory problem has been detected in the program \n");
        return 1;
    }

    // reading from configuration file
    FILE *file = fopen(filePath, "r");
    if (file == NULL) { //invalid file path
        return 1;
    }
    bool planets_paragraph = false; // checks if reached planets paragraph in file
    char line[301] = {0};
    int curr_num_of_planets = 0;
    Jerry* curr_jerry = NULL; //temp jerry that will hold the information until added
    while(fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = 0; //remove \n at the end of string when reading
        if (strcmp(line, "Planets") == 0) { //reached the planets paragraph in the file
            planets_paragraph = true;
            continue;
        }
        if (strcmp(line, "Jerries") == 0) { //reached the jerries paragraph in the file
            planets_paragraph = false;
            continue;
        }
        if (planets_paragraph) {
            //reached planets paragraph in the file
            char curr_planet_name[301];
            float x, y, z;
            //parsing and handling given planets information
            if (sscanf(line, "%300[^,],%f,%f,%f", curr_planet_name, &x, &y, &z) == 4) { //scan and add only if given planets fit the format
                all_planets[curr_num_of_planets] = Create_Planet(curr_planet_name, x, y, z); //append new planet to all_planets array
                if (all_planets[curr_num_of_planets] == NULL) { //allocation failed, clean and exit program
                    printf("A memory problem has been detected in the program \n");
                    CleanPlanetsJerries(all_planets, numberOfPlanets, all_jerries_list);
                    return 1; //exit program
                }
                curr_num_of_planets++; //current number of planets scanned increases by 1
            }
        }
        if(!planets_paragraph) {
            char curr_jerry_id[301]; //temp variable to store Jerry's id until we find the fitting planet to it
            char curr_jerry_origin_name[301]; //temp variable to store the origin name until we find the fitting planet to it
            char temp_jerry_planet[301]; //temp variable to store the planet name until we find the fitting planet to it
            int curr_jerry_happiness_level = 0; //temp variable to store the happiness level until we find the fitting planet to it
            char curr_characteristic_name[301]; //variable to store input characteristic name, maximum 301 chars
            float curr_characteristic_value = 0; //variable to store input characteristic value
            if (sscanf(line, "%300[^,],%300[^,],%300[^,],%d", curr_jerry_id, curr_jerry_origin_name, temp_jerry_planet
                                    , &curr_jerry_happiness_level) == 4) {
                //jerry section
                if (curr_jerry != NULL) { //finished processing previous jerry info, add it. won't happen the first time
                    if (appendNode(all_jerries_list, curr_jerry) == failure) { // append, if fails clean and exit
                        printf("A memory problem has been detected in the program \n");
                        CleanPlanetsJerries(all_planets, numberOfPlanets, all_jerries_list);
                    }
                }
                Planet* curr_jerry_planet = FindPlanet(temp_jerry_planet, numberOfPlanets, all_planets); //find the matching planet, input was promised valid so jerry must have a matching planet
                curr_jerry = Create_Jerry(curr_jerry_id, curr_jerry_happiness_level, curr_jerry_planet, curr_jerry_origin_name); //create the current jerry
                if (curr_jerry == NULL) { //allocation failed, clean and exit program
                    printf("A memory problem has been detected in the program \n");
                    CleanPlanetsJerries(all_planets, numberOfPlanets, all_jerries_list);
                    return 1; //exit program
                }
                                    }
            if (sscanf(line,"\t%300[^:]:%f", curr_characteristic_name, &curr_characteristic_value) == 2) {
                //reached characteristics section
                Add_PhysicalCharacteristics(curr_jerry, curr_characteristic_name, curr_characteristic_value); //add the current characteristic to current jerry
                if (curr_jerry == NULL) { //allocation failed, clean and exit program
                    printf("A memory problem has been detected in the program \n");
                    CleanPlanetsJerries(all_planets, numberOfPlanets, all_jerries_list);
                    return 0;
                }
            }
        }
    }
    appendNode(all_jerries_list, curr_jerry); //ensure last jerry is added
    curr_jerry = NULL; // reset curr_jerry
    fclose(file);

    //finished reading the file, now fill the structures with the information

    //first, a hash table based on jerry ID
    int hash_table_size = computeHashSize(getLengthList(all_jerries_list)); //hash table size will be the closest prime number bigger than all jerries number
    hashTable jerryIdhashTable = createHashTable(copyKeyStringWrapper, freeKeyStringWrapper, printKeyStringWrapper, copyJerryWrapper, destroyJerryDummyWrapper, printJerryWrapper, isEqualKeyStringsWrapper, transformKeyIntoNumber, hash_table_size);
    if (jerryIdhashTable == NULL) {
        printf("A memory problem has been detected in the program \n");
        CleanAll(all_planets, numberOfPlanets, all_jerries_list, NULL, NULL);
        return 1;
    }
    for (int i = 1; i<= getLengthList(all_jerries_list); i++) { //add all jerries to hash table by ID
        Jerry* jerry_to_add = (Jerry*) getDataByIndex(all_jerries_list, i); // find jerry needed to add
        if (addToHashTable(jerryIdhashTable, copyKeyStringWrapper(jerry_to_add -> jerry_id), jerry_to_add) == failure) {
            // add jerry to hash table, key (id) is added as deep copy, check status too
            printf("A memory problem has been detected in the program \n");
            CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, NULL);
            return 1;
        }
        }
    //second, a multi value hash table based on characteristics
    int multi_hash_size = numOfTotalCharacteristics(all_jerries_list); // size of multi table is based on characteristics number
    // initialize multi table, keys are characteristic names and values are linked lists with related jerry pointers in them
    MultiValueHashTable jerry_Characteristics_HashTable = createMultiValueHashTable(copyKeyStringWrapper, freeKeyStringWrapper,
                                                                                        printKeyStringWrapper, copyJerryWrapper,
                                                                                        destroyJerryDummyWrapper, destroyNestedWrapper, printJerryWrapper,
                                                                                        isEqualKeyStringsWrapper, isEqualJerryWrapper,
                                                                                                  transformKeyIntoNumber,multi_hash_size);
    if (jerry_Characteristics_HashTable == NULL) {
        printf("A memory problem has been detected in the program \n");
        CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, NULL);
        return 1;
    }
    // add jerries to multi table, add all of its characteristics
    for (int i = 1; i <= getLengthList(all_jerries_list); i++) {
        Jerry* jerry = getDataByIndex(all_jerries_list, i);
        for (int j = 0; j < jerry -> num_of_characteristics; j++) {
            if (addToMultiValueHashTable(jerry_Characteristics_HashTable, jerry -> character_list[j] -> character_name, jerry) == failure) {
                // adding failed, clean and exit
                printf("A memory problem has been detected in the program \n");
                CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                return 1;
            }
        }
    }

    // Menu
    char input_choice[301] = {0}; //intialize choice for max 301 chars and empty the junk it had before in memory
    char input_jerry_id[301] = {0}; //intialize input_jerry for max 301 chars and empty the junk it had before in memory
    char input_planet_name[301] = {0}; //variable to store input planet name from user, without junk from the memory
    char input_characteristic_name[301] = {0}; //intialize choice for max 301 chars and empty the junk it had before in memory
    char inside_menu_user_choice[301] = {0}; // variable for inside menus in option 7 and 8
    float input_character_value = 0; // variable used to store user given character value
    Jerry* current_jerry = NULL; // variable used to store temp jerry in menu
    Jerry* wanted_jerry = NULL; // temp variable to store jerry
    bool exit_menu = false; // checks when user decided to exit menu
    // Display interactive menu
    while(!exit_menu) {
        printf("Welcome Rick, what are your Jerry's needs today ? \n"
                    "1 : Take this Jerry away from me \n"
                    "2 : I think I remember something about my Jerry \n"
                    "3 : Oh wait. That can't be right \n"
                    "4 : I guess I will take back my Jerry now \n"
                    "5 : I can't find my Jerry. Just give me a similar one \n"
                    "6 : I lost a bet. Give me your saddest Jerry \n"
                    "7 : Show me what you got \n"
                    "8 : Let the Jerries play \n"
                    "9 : I had enough. Close this place \n");
        scanf("%300s", input_choice);  //get input from user
        if(strcmp(input_choice, "1") != 0 && strcmp(input_choice, "2") != 0 &&
                 strcmp(input_choice, "3") != 0 && strcmp(input_choice, "4") != 0 &&
                 strcmp(input_choice, "5") != 0 && strcmp(input_choice, "6") != 0 &&
                 strcmp(input_choice, "7") != 0 && strcmp(input_choice, "8") != 0 && strcmp(input_choice, "9") != 0) {
            //input validation - not between 1-9 or has more than 1 character
            printf("Rick this option is not known to the daycare ! \n");
            continue; //ask for input again
                 }

        switch (input_choice[0]) {
            case '1': //user chose option 1 - add a new Jerry to daycare
                bool found_planet = false; // bool variable checks if wanted planet had been found
            char input_origin_name[301] = {0}; //intialize choice for max 301 chars and empty the junk it had before in memory
            int input_happiness_level = 0;
            printf("What is your Jerry's ID ? \n");
            scanf("%300s", input_jerry_id); // receive input jerry id from user
            if (lookupInHashTable(jerryIdhashTable, input_jerry_id) != NULL) { // search for jerry in ID hash table, O(1) average
                //input jerry already exists in daycare
                printf("Rick did you forgot ? you already left him here ! \n");
                continue; //back to main menu
            }
            printf("What planet is your Jerry from ? \n");
            scanf(" %300s", input_planet_name); //receive input planet name from user
            Planet* planet_found = FindPlanet(input_planet_name, numberOfPlanets, all_planets); // find planet in all planets
            if (planet_found != NULL) { // planet was found in all planets
                found_planet = true;
            }

            if (found_planet) { //found planet in all planets
                printf("What is your Jerry's dimension ? \n");
                scanf(" %300s", input_origin_name);
                printf("How happy is your Jerry now ? \n");
                scanf("%d", &input_happiness_level);
                Jerry* new_jerry = Create_Jerry(input_jerry_id, input_happiness_level, planet_found, input_origin_name); // new jerry creation
                if (new_jerry == NULL) { // failed allocation of new jerry, clean and exit
                    printf("A memory problem has been detected in the program \n");
                    CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                    return 1;
                }
                if (appendNode(all_jerries_list, new_jerry) == failure) { // add jerry to all jerries list, check status, clean and exit if failed
                    printf("A memory problem has been detected in the program \n");
                    CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                    return 1;
                }
                if (addToHashTable(jerryIdhashTable, copyKeyString(input_jerry_id), new_jerry) == failure) {// add jerry to ID hash table, check status
                    printf("A memory problem has been detected in the program \n");
                    CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                    return 1;
                }

                Print_Jerry(new_jerry); // print the new added jerry
                continue;
            }
            // planet wasn't found in all planets
            printf("%s is not a known planet ! \n", input_planet_name);
            continue;

            case '2':
                wanted_jerry = NULL; // temp variable to store jerry
            input_character_value = 0; // reset input character value
            printf("What is your Jerry's ID ? \n");
            scanf(" %300s", input_jerry_id);
            wanted_jerry = lookupInHashTable(jerryIdhashTable, input_jerry_id);
            if (wanted_jerry == NULL) { // jerry wasn't found
                //input jerry doesn't exist in daycare
                printf("Rick this Jerry is not in the daycare ! \n");
                continue; //back to main menu
            }
            printf("What physical characteristic can you add to Jerry - %s ? \n", input_jerry_id);
            scanf(" %s", input_characteristic_name);
            if (Check_Characteristic(wanted_jerry, input_characteristic_name) == true) { // check if jerry has characteristic
                printf("The information about his %s already available to the daycare ! \n", input_characteristic_name);
                continue;
            }
            printf("What is the value of his %s ? \n", input_characteristic_name);
            scanf(" %f", &input_character_value);
            status add_status = addToMultiValueHashTable(jerry_Characteristics_HashTable, input_characteristic_name, wanted_jerry); // map jerry to the given characteristic in multi table
            if (add_status == failure) { // failed allocation, clean and exit
                printf("A memory problem has been detected in the program \n");
                CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                return 1;
            }

            if (Add_PhysicalCharacteristics(wanted_jerry, input_characteristic_name, input_character_value) == failure) { // add characteristic to jerry, if failed clean and exiy
                printf("A memory problem has been detected in the program \n");
                CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                return 1;
            }

            if (displayMultiValueHashElementsByKey(jerry_Characteristics_HashTable, input_characteristic_name) == failure) { // display given characteristic's related jerries, if fails clean and exit
                printf("A memory problem has been detected in the program \n");
                CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                return 1;
            }
            continue;

            case '3':
                wanted_jerry = NULL; // reset temp jerry
            printf("What is your Jerry's ID ? \n");
            scanf(" %300s", input_jerry_id);
            wanted_jerry = lookupInHashTable(jerryIdhashTable, input_jerry_id); // search for jerry
            if (wanted_jerry == NULL) {
                //input jerry doesn't exist in daycare
                printf("Rick this Jerry is not in the daycare ! \n");
                continue; //back to main menu
            }
            printf("What physical characteristic do you want to remove from Jerry - %s ? \n", input_jerry_id);
            scanf(" %s", input_characteristic_name);
            if (Check_Characteristic(wanted_jerry, input_characteristic_name) == false) { // check if jerry has characteristic
                printf("The information about his %s not available to the daycare ! \n", input_characteristic_name);
                continue;
            }
            //Jerry has the characteristic, remove his mapping from multi hash table, if fails clean and exit
            if (removeFromMultiValueHashTable(jerry_Characteristics_HashTable, input_characteristic_name, wanted_jerry) == failure) {
                printf("A memory problem has been detected in the program \n");
                CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                return 1;
            }
           if (Delete_PhysicalCharacteristics(wanted_jerry, input_characteristic_name) == failure) { // remove characteristic from jerry, if fails clean and exit
               printf("A memory problem has been detected in the program \n");
               CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
               return 1;
           }

            Print_Jerry(wanted_jerry); // print jerry
            continue;

            case '4':
                wanted_jerry = NULL; // reset temp jerry
            printf("What is your Jerry's ID ? \n");
            scanf(" %300s", input_jerry_id);
            wanted_jerry = lookupInHashTable(jerryIdhashTable, input_jerry_id); // search for jerry in ID table
            if (wanted_jerry == NULL) {
                //input jerry doesn't exist in daycare
                printf("Rick this Jerry is not in the daycare ! \n");
                continue; //back to main menu
            }
            // jerry exists, remove it from system
            // first, loop over Jerry's characteristics, and remove them from multi characteristic table. If fails, clean and exit
            for (int i = 0; i < wanted_jerry -> num_of_characteristics; i++) {
                if (removeFromMultiValueHashTable(jerry_Characteristics_HashTable, wanted_jerry -> character_list[i] -> character_name, wanted_jerry) == failure) {
                    printf("A memory problem has been detected in the program \n");
                    CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                    return 1;
                }

            }
            // after removing from multi, remove jerry from ID hash table. if fails exit
            if (removeFromHashTable(jerryIdhashTable, input_jerry_id) == failure) {
                printf("A memory problem has been detected in the program \n");
                CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                return 1;
            }
            // finally, remove jerry from all jerries list. if fails clean what's left and exit
            if (deleteNode(all_jerries_list, wanted_jerry) == failure) {
                printf("A memory problem has been detected in the program \n");
                CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                return 1;
            }
            printf("Rick thank you for using our daycare service ! Your Jerry awaits ! \n");
            continue;

            case '5':
                // helper variables initialization
                wanted_jerry = NULL;
            input_character_value = 0;
            float current_jerry_value_diff = 0;
            Jerry* closest_jerry = NULL;
            current_jerry = NULL;
            printf("What do you remember about your Jerry ? \n");
            scanf(" %s", input_characteristic_name);
            LinkedList jerries_with_char_list = lookupInMultiValueHashTable(jerry_Characteristics_HashTable, input_characteristic_name); // search for characteristic's list in multi table
            if (jerries_with_char_list == NULL) { // no jerries mapped to given characteristic
                printf("Rick we can not help you - we do not know any Jerry's %s ! \n", input_characteristic_name);
                continue;
            }
            printf("What do you remember about the value of his %s ? \n", input_characteristic_name);
            scanf(" %f", &input_character_value);
            float closest_characteristic_value = 0;
            // find the closest jerry in value using math calculations on values of jerry, and using absolute values
            for (int i = 1; i <= getLengthList(jerries_with_char_list); i++) {
                if (i == 1) { // first iteration, first jerry is the closest jerry
                    current_jerry = getDataByIndex(jerries_with_char_list, i);
                    closest_characteristic_value = absoluteValue(input_character_value - valueOfPC(current_jerry, input_characteristic_name));
                    closest_jerry = current_jerry;
                    continue;
                }
                current_jerry = getDataByIndex(jerries_with_char_list, i); // find jerry in list
                current_jerry_value_diff = absoluteValue(input_character_value - valueOfPC(current_jerry, input_characteristic_name));
                if (current_jerry_value_diff < closest_characteristic_value) { // found a closer in value jerry
                    closest_characteristic_value = current_jerry_value_diff;
                    closest_jerry = current_jerry;
                }
            }
            printf("Rick this is the most suitable Jerry we found : \n");
            Print_Jerry(closest_jerry); // print closest jerry
            // return closest jerry to user, meaning remove it from the system by using same procedure as before
            for (int i = 0; i < closest_jerry -> num_of_characteristics; i++) {
                if (removeFromMultiValueHashTable(jerry_Characteristics_HashTable, closest_jerry -> character_list[i] -> character_name, closest_jerry) == failure){
                    printf("A memory problem has been detected in the program \n");
                    CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                    return 1;
                }
            }
            if (removeFromHashTable(jerryIdhashTable, closest_jerry -> jerry_id) == failure) {
                printf("A memory problem has been detected in the program \n");
                CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                return 1;
            }
            if (deleteNode(all_jerries_list, closest_jerry) == failure) {
                printf("A memory problem has been detected in the program \n");
                CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                return 1;
            }
            printf("Rick thank you for using our daycare service ! Your Jerry awaits ! \n");
            continue;

            case '6':
                // find the saddest jerry in the system by comparing all happiness levels of jerries
                current_jerry = NULL;
            if (getLengthList(all_jerries_list) == 0) {
                printf("Rick we can not help you - we currently have no Jerries in the daycare ! \n");
                continue;
            }
            Jerry* saddest_jerry = getDataByIndex(all_jerries_list, 1);
            int saddest_level = saddest_jerry -> happiness_level;
            if (getLengthList(all_jerries_list) > 1) {
                saddest_jerry = getDataByIndex(all_jerries_list, 1);
                for (int i = 2; i <= getLengthList(all_jerries_list); i++) { // start from second jerry, first has been assigned
                    current_jerry = getDataByIndex(all_jerries_list, i);
                    if (current_jerry ->happiness_level < saddest_level) {
                        saddest_jerry = current_jerry;
                        saddest_level = current_jerry ->happiness_level;
                    }
                }
            }
            printf("Rick this is the most suitable Jerry we found : \n");
            Print_Jerry(saddest_jerry);
            // remove jerry procedure
            for (int i = 0; i < saddest_jerry -> num_of_characteristics; i++) {
                if (removeFromMultiValueHashTable(jerry_Characteristics_HashTable, saddest_jerry -> character_list[i] -> character_name, saddest_jerry) == failure){
                    printf("A memory problem has been detected in the program \n");
                    CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                    return 1;
                }
            }
            if (removeFromHashTable(jerryIdhashTable, saddest_jerry -> jerry_id) == failure) {
                printf("A memory problem has been detected in the program \n");
                CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                return 1;
            }
            if (deleteNode(all_jerries_list, saddest_jerry) == failure) {
                printf("A memory problem has been detected in the program \n");
                CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                return 1;
            }
            printf("Rick thank you for using our daycare service ! Your Jerry awaits ! \n");
            continue;

            case '7':
            printf("What information do you want to know ? \n"
                       "1 : All Jerries \n"
                       "2 : All Jerries by physical characteristics \n"
                       "3 : All known planets \n");
            scanf("%300s", inside_menu_user_choice);  //get input from user
            if(strcmp(inside_menu_user_choice, "1") != 0 && strcmp(inside_menu_user_choice, "2") != 0 &&
                 strcmp(inside_menu_user_choice, "3") != 0) { // bad input
                printf("Rick this option is not known to the daycare ! \n");
                continue; //ask for input in main menu again
                 }
            switch (inside_menu_user_choice[0]) { // entering option 7's mini menu
                case '1':
                    if (getLengthList(all_jerries_list) == 0) {
                        printf("Rick we can not help you - we currently have no Jerries in the daycare ! \n");
                        continue;
                    }
                for (int i = 1; i <= getLengthList(all_jerries_list); i++) { // print all jerries in system
                    Print_Jerry(getDataByIndex(all_jerries_list, i));
                }
                continue;
                case '2':
                    printf("What physical characteristics ? \n");
                scanf("%300s", input_characteristic_name);
                LinkedList all_related_jerries = lookupInMultiValueHashTable(jerry_Characteristics_HashTable, input_characteristic_name); // find characteristic mapped jerries list
                if (all_related_jerries == NULL) { // couldn't find mapped jerries
                    printf("Rick we can not help you - we do not know any Jerry's %s ! \n", input_characteristic_name);
                    continue;
                }
                // display characteristic's related jerries
                if (displayMultiValueHashElementsByKey(jerry_Characteristics_HashTable, input_characteristic_name) == failure) {
                    printf("A memory problem has been detected in the program \n");
                    CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
                    return 1;
                }
                continue;
                case '3':
                    for (int i = 0; i < numberOfPlanets; i++) { //prints all planets
                        Print_Planet(all_planets[i]);
                    }
                default: ;
            }
            continue;

            case '8': // entering option 8's mini menu
                if (getLengthList(all_jerries_list) == 0) {
                    printf("Rick we can not help you - we currently have no Jerries in the daycare ! \n");
                    continue;
                }
            printf("What activity do you want the Jerries to partake in ? \n"
                       "1 : Interact with fake Beth \n"
                       "2 : Play golf \n"
                       "3 : Adjust the picture settings on the TV \n");
            scanf("%300s", inside_menu_user_choice);  //get input from user
            if(strcmp(inside_menu_user_choice, "1") != 0 && strcmp(inside_menu_user_choice, "2") != 0 &&
                 strcmp(inside_menu_user_choice, "3") != 0) { // bad input
                printf("Rick this option is not known to the daycare ! \n");
                continue; //ask for input in main menu again
                 }
            switch (inside_menu_user_choice[0]) {
                // update happiness levels according to instructions
                case '1':
                    for (int i = 1; i <= getLengthList(all_jerries_list); i++) {
                        current_jerry = getDataByIndex(all_jerries_list, i); // find jerry
                        if (current_jerry -> happiness_level >= 20) {
                            if (current_jerry -> happiness_level > 85) {
                                current_jerry -> happiness_level = 100;
                            }
                            else {
                                current_jerry -> happiness_level += 15;
                            }
                            continue;
                        }
                        if (current_jerry -> happiness_level <= 19) {
                            if (current_jerry -> happiness_level < 5) {
                                current_jerry -> happiness_level = 0;
                            }
                            else {
                                current_jerry -> happiness_level -= 5;
                            }
                        }
                    }
                break;

                case '2':
                    for (int i = 1; i <= getLengthList(all_jerries_list); i++) {
                        current_jerry = getDataByIndex(all_jerries_list, i); // find jerry
                        if (current_jerry -> happiness_level >= 50) {
                            if (current_jerry -> happiness_level > 90) {
                                current_jerry -> happiness_level = 100;
                            }
                            else {
                                current_jerry -> happiness_level += 10;
                            }
                            continue;
                        }
                        if (current_jerry -> happiness_level < 10) {
                            current_jerry -> happiness_level = 0;
                        }
                        else {
                            current_jerry -> happiness_level -= 10;
                        }
                    }
                break;

                case '3':
                    for (int i = 1; i <= getLengthList(all_jerries_list); i++) {
                        current_jerry = getDataByIndex(all_jerries_list, i); // find jerry
                        if (current_jerry -> happiness_level > 80) {
                            current_jerry -> happiness_level = 100;
                        }
                        else {
                            current_jerry -> happiness_level += 20;
                        }
                    }
                default: ;
            }
            printf("The activity is now over ! \n");
            for (int i = 1; i <= getLengthList(all_jerries_list); i++) {
                current_jerry = getDataByIndex(all_jerries_list, i); // find jerry
                Print_Jerry(current_jerry);
            }
            continue;

            case '9':
                //Clean all system memory and exit
                   CleanAll(all_planets, numberOfPlanets, all_jerries_list, jerryIdhashTable, jerry_Characteristics_HashTable);
            printf("The daycare is now clean and close ! \n");
            exit_menu = true; // exit menu
            default: ;
        }
    }
    return 0;
}


//helper functions implementation section

//all structures argument functions:


Jerry* copyJerry (Jerry* jerry) {
    if (jerry == NULL) {
        return NULL;
    }

    Jerry* new_jerry = (Jerry*) malloc(sizeof(Jerry));
    if (new_jerry == NULL) {
        printf("A memory problem has been detected in the program \n");
        return NULL;
    }
    new_jerry ->jerry_id = jerry -> jerry_id;
    new_jerry -> happiness_level = jerry -> happiness_level;
    new_jerry -> jerry_origin = jerry -> jerry_origin;
    new_jerry -> character_list = jerry -> character_list;
    new_jerry -> num_of_characteristics = jerry -> num_of_characteristics;
    return new_jerry;
}

bool isEqualJerry(Jerry* jerry1, Jerry* jerry2) {
    if (jerry1 == NULL || jerry2 == NULL) {
        return false; // Null objects can't be equal
    }


    // Compare Jerry IDs (assumed to be unique identifiers)
    if (strcmp(jerry1->jerry_id, jerry2->jerry_id) != 0) {
        return false;
    }

    // Compare other attributes if necessary
    if (jerry1->happiness_level != jerry2->happiness_level) {
        return false;
    }

    if (jerry1->num_of_characteristics != jerry2->num_of_characteristics) {
        return false;
    }

    // Optionally, compare nested objects like `Origin` or `character_list`
    if (!isEqualOrigin(jerry1->jerry_origin, jerry2->jerry_origin)) {
        return false;
    }

    return true; // All checks passed
}

bool isEqualOrigin(Origin* origin1, Origin* origin2) {
    if (origin1 == NULL || origin2 == NULL) {
        return false; // null origins can't be equal
    }
    if (strcmp(origin1->origin_name, origin2->origin_name) != 0) {
        return false;
    }
    if (!isEqualPlanet(origin1->origin_planet, origin2->origin_planet)) {
        return false;
    }
    return true;
}

bool isEqualPlanet(Planet* planet1, Planet* planet2) {
    if (planet1 == NULL || planet2 == NULL) {
        return false; // null planets can't be equal
    }
    if (strcmp(planet1->planet_name, planet2->planet_name) != 0) {
        return false;
    }
    if (planet1->x != planet2->x || planet1->y != planet2->y || planet1->z != planet2->z) {
        return false;
    }
    return true;
}

//wrappers for functions
Element copyJerryWrapper (Element elem) {
    return (Element)copyJerry((Jerry*)elem);
}

status destroyJerryDummyWrapper(Element elem) {
    elem = NULL;
    return success;
}

status destroyNestedWrapper(Element elem) {
    return (status)destroyList((LinkedList)elem);
}

status destroyActualJerryWrapper(Element elem) {
    return (status)Destroy_Jerry((Jerry*)elem);
}

status printJerryWrapper(Element elem) {
    return (status)Print_Jerry((Jerry*)elem);
}

bool isEqualJerryWrapper (Element elem1, Element elem2) {
    return (bool)isEqualJerry((Jerry*)elem1, (Jerry*)elem2);
}


// argument functions and wrappers for keys of ID hash table & characteristic multi hash table

char* copyKeyString (char* key_string) { //deep copy, will be used for ID hash table on key and Characteristics Multi Hash table on key
    if (key_string == NULL) {
        return NULL;
    }
    char* key = (char*)malloc(strlen(key_string) + 1);
    strcpy(key, key_string);
    return key;
}

status freeKeyString (char* key_string) { // frees the deep copied string (key)
    if (key_string == NULL) {
        return failure;
    }
    free(key_string);
    return success;
}

status printKeyString(char* key_string) { // simple print format for key string
    if (key_string == NULL) {
        return failure;
    }
    printf("%s : \n", key_string);
    return success;
}

bool isEqualKeyStrings (char* key_string1, char* key_string2) {
    if (key_string1 == NULL || key_string2 == NULL) {
        return false;
    }
    if (strcmp(key_string1, key_string2) != 0) {
        return false;
    }
    return true;
}

Element copyKeyStringWrapper (Element elem) { // will be used in both ID hash table and characteristic multi hash table
    return (Element)copyKeyString((char*)elem);
}

status freeKeyStringWrapper (Element elem) {
    return (status)freeKeyString((char*)elem);
}

status printKeyStringWrapper (Element elem) {
    return (status)printKeyString((char*)elem);
}

bool isEqualKeyStringsWrapper (Element elem1, Element elem2) {
    return (bool)isEqualKeyStrings((char*)elem1, (char*)elem2);
}


// rest of helper functions
bool isPrime(int num) { //helper function to check if a number is prime
    if (num <= 1) {
        return false; // 0 and 1 are not prime numbers
    }
    for (int i = 2; i <= num / 2; i++) {
        if (num % i == 0) {
            return false; //not a prime number if divisible by any number <= num / 2
        }
    }
    return true;
}

int computeHashSize(int num) { //function to find the next prime number greater than a given number
    int is_prime = num + 1; //start checking from the next number
    while (!isPrime(is_prime)) {
        is_prime++; //increment until a prime number is found
    }
    return is_prime;
}

int numOfTotalCharacteristics(LinkedList jerries_list) {
    int number_of_characteristics = 0;
    for (int i = 1; i <= getLengthList(jerries_list); i++) {
        Jerry* curr_jerry = getDataByIndex(jerries_list, i);
        number_of_characteristics += curr_jerry ->  num_of_characteristics;
    }
    return number_of_characteristics;
}

void DestroyAllPlanets(Planet* all_planets_array[], int num_of_planets) {
    for (int i=0; i<num_of_planets; i++) {
        if (all_planets_array != NULL) { //could be a null planet
            Destroy_Planet(all_planets_array[i]); //use helper function
            all_planets_array[i] = NULL;
        }
    }
}

int transformKeyIntoNumber (Element string_elem) {
    int sum = 0;
    char* string = (char*) string_elem; //cast the generic element to char* (calculation occurs on string given)
    if (string == NULL) { //null input
        return 0;
    }
    for (int i=0; i < strlen(string); i++) {
        sum += (unsigned char)string[i]; //add ASCII value of current char
    }
    return sum;
}

Planet* FindPlanet(char* planet_name, int numberOfPlanets, Planet** all_planets_array) {
    for (int i = 0; i < numberOfPlanets; i++){ //find the fitting planet
        if (strcmp(planet_name, all_planets_array[i]->planet_name) == 0) {
            //found the fitting planet object with the name temp, attach the fitting planet to new_origin
            return all_planets_array[i]; //new_origin's planet is the fitting planet found
        }
    }
    return NULL; //planet wasn't found
}

float valueOfPC(Jerry* jerry1, char* characteristic_name) {
    // return value of characteristic in jerry
    for (int i = 0; i < jerry1 -> num_of_characteristics; i++) {
        if (strcmp(jerry1 ->character_list[i] ->character_name, characteristic_name) == 0) {
            return jerry1 ->character_list[i] ->character_value;
        }
    }
    return 0;
}

status CleanAll (Planet* all_planets_array[], int num_of_planets, LinkedList jerries_list, hashTable jerriesID_table, MultiValueHashTable jerriesChar_table) {
    //clean jerriesID hash table
    if (jerriesID_table != NULL) {
        if (destroyHashTable(jerriesID_table) == failure) {
            return failure;
        }
    }

    //clean jerries character multi value hash table
    if (jerriesChar_table != NULL) {
        if (destroyMultiValueHashTable(jerriesChar_table) == failure) {
            return failure;
        }
    }

    //clean all jerries linked list and all planets
    if (CleanPlanetsJerries(all_planets_array, num_of_planets, jerries_list) == failure) {
        return failure;
    }
    return success;
}

status CleanPlanetsJerries (Planet* all_planets_array[], int num_of_planets, LinkedList jerries_list) {
    //clean all planets
    for (int i=0; i<num_of_planets; i++) {
        if (all_planets_array != NULL) { //could be a null planet
            status destroy_status = Destroy_Planet(all_planets_array[i]); //use helper function
            if (destroy_status == failure) {
                return failure;
            }
            all_planets_array[i] = NULL;
        }
    }
    // clean jerries linked list
    if (destroyList(jerries_list) == failure) {
        return failure;
    }
    return success;
}

float absoluteValue (float num) { // simple abs function
    if (num < 0) {
        num = -num;
        return num;
    }
    return num;
}