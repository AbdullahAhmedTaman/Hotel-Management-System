#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
// Exit function
void exit_Program()
{
    char exit_value[10];
    label:
    printf("Do you want to exit the program (press 1 for YES or 0 for NO): ");
     if (fgets(exit_value,sizeof(exit_value),stdin) != NULL)
     {
         // Remove trailing newline character
         exit_value[strcspn(exit_value, "\n")] = '\0';

         if(strcmp(exit_value,"1")==0)
            {
                printf("\aYou have exited the program.\n");
                exit(0);
            }
         else if (strcmp(exit_value,"0")==0)
         {
              printf("\aReturning to the main Menu...\n");
              return;

         }
         else
            {
                printf("Invalid input, please try again.\n");
                goto label;

            }


}
}

int main()
{
   // printf("Welcome to the hotel management system!\n");

    exit_Program();

    return 0;
}
