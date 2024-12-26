#include "structs.h"
#include <stdio.h>
#include <stdlib.h>

int open_files(FILE **res, FILE **room, FILE **user) {  //done
    *res = fopen("Files\\Reservation.txt", "r+");
    if (!*res) {
        printf("Error opening Reservation file");
        return 0;
    }

    *room = fopen("Files\\Room.txt", "r+");
    if (!*room) {
        printf("Error opening Room file");
        fclose(*res); // Close the previously opened file
        return 0;
    }

    *user = fopen("Files\\users.txt", "r+");
    if (!*user) {
        printf("Error opening Users file");
        fclose(*res);
        fclose(*room);
        return 0;
    }

    return 1;
}

void close_files(FILE *res, FILE *room, FILE *user) {   //done
    /* NULL check to prevent segmentation errors */
    if (res) fclose(res);
    if (room) fclose(room);
    if (user) fclose(user);
}

void login(FILE *users)
{
    User admin;
    int login_check = 0; // Flag to check if login is successful or not
    char f_username[MAX_STRING_LENGTH];  // In-file username and password
    char f_password[MAX_STRING_LENGTH];

    printf("______________________Login Page______________________\n\n");

    while (!login_check) {
        rewind(users); // Reset file pointer to the beginning

        printf("Enter Username: ");
        fgets(admin.username, MAX_STRING_LENGTH, stdin);
        admin.username[strcspn(admin.username, "\n")] = '\0'; // Remove newline

        printf("Enter Password: ");
        fgets(admin.password, MAX_STRING_LENGTH, stdin);
        admin.password[strcspn(admin.password, "\n")] = '\0'; // Remove newline



        while (fscanf(users, "%s %s", f_username, f_password) == 2) {
            if (strcmp(admin.username, f_username) == 0 &&strcmp(admin.password, f_password) == 0)
                {

                login_check = 1;
                break;
                }
        }

        if (login_check) {
            printf("\nLogged in successfully\nWelcome back, %s!\n", admin.username);
            printf("______________________________________________________\n");
            printf("Press any key to proceed to main menu: ");
            system("pause>0");
        } else {
            system("cls");
            printf("______________________Login Page______________________\n\n");
            printf("\n\aIncorrect username or password. Please try again.\n\n");
        }
    }


}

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

