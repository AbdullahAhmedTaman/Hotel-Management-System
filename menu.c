#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Headers/structs.h"
#include "Headers/Operations.h"
#include "Headers/Readings.h"
#include "Headers/Reservation.h"
#include "Headers/Verify.h"

void menu()
{


    system("color 06");

    FILE *reservation = NULL, *room = NULL, *users = NULL;

    // Open files
    if (!open_files(&reservation, &room, &users)) return; // Exit on failure

    login(users);

    Reservation res_arr[100] = {0}; // Initialize array
    Room room_arr[100] = {0};

    // Read reservations from file
    read_Reservation(res_arr, 100, reservation);

    // Read rooms from file
    int n = 0;
    Date d;

    read_Rooms(room_arr, &n, room);

    char choice_str[15];
    int choice;

    do {
        system("color 06");
        system("cls");
        printf("_________________:Main Menu:_________________\n");
        printf("1. Reserve a Room\n");
        printf("2. Check-in\n");
        printf("3. Cancel Reservation\n");
        printf("4. Check-out\n");
        printf("5. Check Room Availability\n");
        printf("6. View Customer Details\n");
        printf("7. Edit Reservation Details\n");
        printf("8. Query(search)\n");
        printf("9. Reservation Report\n");
        printf("10. Exit\n");
        printf("---------------------------------------------\n");
        printf("Choose a number from (1-10): ");
        fgets(choice_str, sizeof(choice_str), stdin); // Read input as string
        choice = atoi(choice_str); // Convert string to integer

        switch (choice) {
            case 1:
                system("cls");
                system("color E0");
                input_reservation(&reservation, &room, res_arr, room_arr, 100, 100);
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
                check_out(100, res_arr, room_arr, &reservation, &room);
                break;
            case 5:
                system("cls");
                system("color E0");
                check_room_availability(room_arr, 100);
                break;
            case 6: {
                system("cls");
                system("color E0");
                char tmp[MAX_STRING_LENGTH], name[MAX_STRING_LENGTH] = "", id[MAX_STRING_LENGTH] = "";
                printf("Please enter the ID or the name: ");
                gets(tmp);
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
                printf("Enter the date(DD MM YYYY): ");
                read_date(&d);
                printf("\n");
                report(d, res_arr, 100);
                break;
            case 10:
                system("cls");
                system("color 06");
                exit_Program();
                break;
            default:
                system("color 06");
                printf("Invalid choice. Please try again.\n");
                break;
        }

        if (choice != 10) {
            printf("\nPress Enter to return to the menu...");
            getchar(); // Wait for user to press Enter
        }

    } while (choice != 10);
    close_files(reservation, room, users);
}

int main()
{



    menu();












    return 0;





}
