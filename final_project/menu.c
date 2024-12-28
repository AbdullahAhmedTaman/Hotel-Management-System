#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include "Headers/structs.h"
#include "Headers/Operations.h"
#include "Headers/Readings.h"
#include "Headers/Reservation.h"
#include "Headers/Verify.h"

void menu()
{
    system("color 06");   // gold-font  black-background

    FILE *reservation = NULL, *room = NULL, *users = NULL;

    // Open files
    if (!open_files(&reservation, &room, &users)) return; // Exit on failure

    printf("_________________:Hotel Management System:_________________\n");
    printf("1. Login\n");
    printf("2. Exit\n");
    printf("-----------------------------------------------------------\n");







    int n = 100;
    Reservation res_arr[100] = {0}; // Initialize array
    Room room_arr[100] = {0};

    int res_count=0, room_count=0;

    // Read reservations from file
    res_count = read_Reservation(res_arr, 100, reservation);

    // Read rooms from file
    Date d;

    read_Rooms(room_arr, &room_count, room);

    //login & exit menu

    int login_choice = get_valid_choice(1, 2);

    switch (login_choice)
    {
        case 1:
            system("cls");
            system("color 06");
            login(users);
        break;

        case 2:
            system("cls");
            system("color 06");
            sort_by_date(res_arr,100,&reservation);
            close_files(reservation, room, users);
            exit_Program(); //edit to exit only
            return;


    }

    int choice;

    do
    {
        system("color 06");
        system("cls");
        printf("_________________:Main Menu:_________________\n");
        printf("1.  Reserve a Room\n");
        printf("2.  Check-in\n");
        printf("3.  Cancel Reservation\n");
        printf("4.  Check-out\n");
        printf("5.  Check Room Availability\n");
        printf("6.  View Customer Details\n");
        printf("7.  Edit Reservation Details\n");
        printf("8.  Query(search)\n");
        printf("9.  Reservation Report\n");
        printf("10. Exit\n");
        printf("---------------------------------------------\n");

        // Get a valid choice
        choice = get_valid_choice(1, 10);

        switch (choice)
        {
        case 1:
            system("cls");
            system("color E0");
            input_reservation(&reservation, &room, res_arr, room_arr, n, room_count, &res_count);
            break;
        case 2:
            system("cls");
            system("color E0");
            check_in(res_arr, 100, &reservation, room_arr, 100, &room);
            break;
        case 3:
            system("cls");
            system("color E0");
            cancel_Reservation(res_arr, room_arr, 100, &reservation, &room);
            break;
        case 4:
            system("cls");
            system("color E0");
            check_out(100, res_arr, room_arr, &reservation, &room); //fix price issue
            break;
        case 5:
            system("cls");
            system("color E0");
            check_room_availability(room_arr, 100);
            break;
        case 6:
        {
            system("cls");
            system("color E0");
            char tmp[MAX_STRING_LENGTH], name[MAX_STRING_LENGTH] = "", id[MAX_STRING_LENGTH] = "";
            printf("_________________:Customer Details:_________________\n");
            printf("Please enter the ID or the name: ");
            fgets(tmp, sizeof(tmp), stdin);
            tmp[strcspn(tmp, "\n")] = '\0'; // Remove trailing newline
            strcpy(name, tmp);
            strcpy(id, tmp);
            view_coustmer_details(name, id, res_arr, 100);
            break;
        }
        case 7:
            system("cls");
            system("color E0");
            edit_Reservation(res_arr, room_arr, 100, &reservation, &room);
            break;
        case 8:
            system("cls");
            system("color E0");
            query(res_arr, 100, room_arr, 100);
            break;
        case 9:
            system("cls");
            system("color E0");
            printf("_________________:Report:_________________\n");
            printf("Enter the date(DD MM YYYY): ");
            read_date(&d);
            printf("\n");
            report(d, res_arr, 100);
            break;
        case 10:
            system("cls");
            system("color 06");
            sort_by_date(res_arr,100,&reservation);
            close_files(reservation, room, users);
            exit_Program(); //edit to exit only
            return; // Exit the function
        default:
            printf("Invalid choice. Please try again.\n");
            break;
        }

        char return_choice[50]; // Allow for longer input
        int valid_choice = 0;

        do
        {
            printf("\nWould you like to return to the menu or exit? (Any key for Menu, E/e for Exit): ");
            fgets(return_choice, sizeof(return_choice), stdin); // Read the input as a string
            remove_spaces(return_choice); // Remove all spaces from the input
            if(return_choice[0]=='\n');

            else
            return_choice[strcspn(return_choice, "\n")] = '\0'; // Remove trailing newline

            if (strlen(return_choice) == 1)
            {
                valid_choice = 1; // Input is valid
                if (tolower(return_choice[0]) == 'e')
                {
                    system("cls");
                    printf("Exiting program...");
                    sleep(2);
                    sort_by_date(res_arr,100,&reservation);
                    close_files(reservation, room, users);
                    return;
                }
            }
            else
            {
                printf("Invalid input. Please enter a single character.\n");
            }
        }
        while (!valid_choice);

    }
    while (1);
    sort_by_date(res_arr,100,&reservation);
    close_files(reservation, room, users);
}

int main()
{
    menu();
    return 0;
}
