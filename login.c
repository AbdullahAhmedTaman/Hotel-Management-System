#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Headers/structs.h"


// Open files and pass file pointers by reference
int open_files(FILE **res, FILE **room, FILE **user) {
    *res = fopen("Files\\Reservation.txt", "r+");
    if (!*res) {
        perror("Error opening Reservation file");
        return 0;
    }

    *room = fopen("Files\\Room.txt", "r+");
    if (!*room) {
        perror("Error opening Room file");
        fclose(*res); // Close the previously opened file
        return 0;
    }

    *user = fopen("Files\\users.txt", "r+");
    if (!*user) {
        perror("Error opening Users file");
        fclose(*res);
        fclose(*room);
        return 0;
    }

    return 1;
}

// Close files safely
void close_files(FILE *res, FILE *room, FILE *user) {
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

int main()

{
    system("color F4");
    FILE *reservation = NULL, *room = NULL, *users = NULL;

    // Open files
    if (!open_files(&reservation, &room, &users)) return 0; // Exit on failure

    login(users);



    close_files(reservation, room, users);


    return 0;
}
