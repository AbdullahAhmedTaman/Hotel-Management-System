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
    char choice_str[15];
    int choice;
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
        case 1: {
            input_reservation()
            break;
        }
        case 2: {
            
            break;
        }
        case 3: {
            
            break;
        }
        case 4: {

            break;
        }
        case 5: {
            
            break;
        }
        case 6: {
            
            break;
        }
        case 7: {
            
            break;
        }
        case 8: {

            break;
        }
        case 9: {

            break;
        }
        case 10: {

            break;
        }
        default:
            printf("Invalid choice.\n");
            break;
    }
}

int main()
{
    FILE
    printf("Here is login: "); int n;

    scanf("%d", &n);
    system("cls");
    menu();
    return 0;
}
