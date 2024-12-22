#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Headers\structs.h"

int saveChanges()
{
    char input[10];
    char * endptr;
    int choice;

    printf("\aare you sure you want to save changes? (1: save, 0: discard) ");
    while(1)
    {
        if (fgets(input,sizeof(input),stdin) != NULL)
        {
            // converts input string into a long integer, to the base 10 for the decimal number system
            choice = strtol(input,&endptr,10);

            // ensures that the input was successfully converted and is either 1 or 0
            if (endptr!=input && *endptr=='\n' && (choice == 1 || choice == 0))
            {
                break;
            }

            printf("\aplease enter valid response! (1: save, 0: discard) ");

        }
    }

    return choice;
}
// Placeholder for saving data
void saveData()
{
    printf("Saving data...\n");
    printf("Data saved successfully.\n");
    printf("\a");
}

// Exit function
void exitProgram()
{
    int choice = saveChanges(); // Ask the user whether to save changes
    if (choice == 1)
    {
        saveData(); // Save changes
    }
    else
    {
        printf("Changes discarded.\n");
    }

    printf("Exiting the hotel management system. Goodbye!\n");
    exit(0); // Exit the program
}

int main()
{
    printf("Welcome to the hotel management system!\n");

    // Call exit function when ready to close the program
    exitProgram();

    return 0;
}
