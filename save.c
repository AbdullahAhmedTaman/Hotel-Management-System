#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../Users/LENOVO/Downloads/structs.h"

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
int main()
{
    int x = saveChanges();
    printf("%d", x);
    return 0;
}
