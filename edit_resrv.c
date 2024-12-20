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

// Function to read reservations from file
void read_Reservation(Reservation r[], int n, FILE *Reserve) {
    char string_line[200];
    int i = 0;
    while (fgets(string_line, sizeof(string_line), Reserve) && i < n) {
        char *token, *datetoken, date[15];
        char tmpstr[200];
        strcpy(tmpstr, string_line);

        token = strtok(tmpstr, ",");
        int k = 0;

        while (token != NULL) {
            switch (k) {
                case 0:
                    r[i].reservation_id = atoi(token);
                    break;
                case 1:
                    r[i].room.number = atoi(token);
                    break;
                case 2:
                    strcpy(r[i].status, token);
                    break;
                case 3:
                    strcpy(r[i].customer.name, token);
                    break;
                case 4:
                    strcpy(r[i].customer.id, token);
                    break;
                case 5:
                    r[i].num_nights = atoi(token);
                    break;
                case 6:
                    strcpy(date, token);
                    break;
                case 7:
                    strcpy(r[i].customer.email, token);
                    break;
                case 8:
                    strcpy(r[i].customer.phone_number, token);
                    //r[i].customer.phone_number[strcspn(r[i].customer.phone_number, "\n")] = '\0';

                    break;
            }
            token = strtok(NULL, ",");
            k++;
        }

        // Parse the date field
        datetoken = strtok(date, "-");
        int j = 0;
        while (datetoken != NULL) {
            if (j == 0)
                r[i].check_in_date.day = atoi(datetoken);
            else if (j == 1)
                r[i].check_in_date.month = atoi(datetoken);
            else if (j == 2)
                r[i].check_in_date.year = atoi(datetoken);

            datetoken = strtok(NULL, "-");
            j++;
        }

        // Check if all fields are parsed correctly; skip if any field is invalid
        if (k < 9 || r[i].check_in_date.day == 0 || r[i].check_in_date.month == 0 || r[i].check_in_date.year == 0) {
            printf("Skipping invalid reservation: %s", string_line);
            continue;
        }

        i++;
    }
}

void update_Reservation(Reservation r[], int n, FILE **reservation) {
    *reservation = freopen("Files\\Reservation.txt", "w+", *reservation); // Clear file contents before updating it.

    for (int i = 0; i < n; i++) {
        // Write each reservation to the file without an extra newline at the end
        fprintf(*reservation, "%d,%d,%s,%s,%s,%d,%02d-%02d-%d,%s,%s",
                r[i].reservation_id, r[i].room.number, r[i].status,
                r[i].customer.name, r[i].customer.id, r[i].num_nights,
                r[i].check_in_date.day, r[i].check_in_date.month,
                r[i].check_in_date.year, r[i].customer.email,
                r[i].customer.phone_number);
    }
}

void formatString(char *str) {
    int i = 0, j = 0;
    int capitalizeNext = 1;

    while (str[i] != '\0') {
        if (isspace(str[i])) {
            // Skip extra spaces and ensure a single space between words
            if (!isspace(str[i + 1]) && str[i + 1] != '\0' && j > 0) {
                str[j++] = ' '; // Add a single space between words
            }
            i++;
            continue;
        }

        if (capitalizeNext) {
            str[j++] = toupper(str[i]); // Capitalize the first letter
            capitalizeNext = 0;        // Reset flag
        } else {
            str[j++] = tolower(str[i]); // Lowercase for other letters
        }

        // If the next character is a space or end of input, set flag to capitalize
        if (isspace(str[i + 1]) || str[i + 1] == '\0') {
            capitalizeNext = 1;
        }

        i++;
    }

    // Remove trailing space if present
    if (j > 0 && str[j - 1] == ' ') {
        j--;
    }

    str[j] = '\0'; // Null-terminate the string
}

void edit_Reservation(Reservation r[], int n, FILE **reservation)
{
    int choice, res_id = 0, room_number = 0, found = 0; //found flag as indication the resrv was found

    // Ask the user to search by reservation ID or room number
    printf("Search reservation by:\n");
    printf("1. Reservation ID\n");
    printf("2. Room Number\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Search for reservation
    if (choice == 1) {
        printf("Enter Reservation ID: ");
        scanf("%d", &res_id);
    } else if (choice == 2) {
        printf("Enter Room Number: ");
        scanf("%d", &room_number);
    } else {
        printf("Invalid choice\n");
        return;
    }
     for (int i = 0; i < n; i++) {
        if ((choice == 1 && r[i].reservation_id == res_id) ||
            (choice == 2 && r[i].room.number == room_number)) {

            found = 1; //the resrv was found


            printf("\nReservation found. Current details:\n");
            printf(" ID: %d\n Room: %d\n Status: %s\n Name: %s\n ID: %s\n Nights: %d\n Check-in: %02d-%02d-%d\n Email: %s\n Phone: %s\n",
                   r[i].reservation_id, r[i].room.number, r[i].status,
                   r[i].customer.name, r[i].customer.id, r[i].num_nights,
                   r[i].check_in_date.day, r[i].check_in_date.month,
                   r[i].check_in_date.year, r[i].customer.email,
                   r[i].customer.phone_number);

            // Edit fields one by one
            printf("\nModify fields (leave blank to skip):\n");

            // Modify Name

            printf("Enter new customer name (current: %s): ", r[i].customer.name);
            getchar(); // Clear newline from previous input --> safety check
            char input[MAX_STRING_LENGTH];
            fgets(input, MAX_STRING_LENGTH, stdin);

            if (strlen(input) > 1) { // Avoid empty input
                input[strcspn(input, "\n")] = '\0';
                // strcspn is for removing \n after getting input by fgets ex: "hello\n\0" --> "hello\0"
                strcpy(r[i].customer.name, input);
                formatString(r[i].customer.name); // modifying name to right punctuation
            }

            // Modify Mobile
            //tmp string was created to print the phone number without \n
            char tmp_phone_num[MAX_STRING_LENGTH];
            strcpy(tmp_phone_num,r[i].customer.phone_number);
            tmp_phone_num[strcspn(tmp_phone_num, "\n")] = '\0';

            printf("Enter new mobile current: %s: ", tmp_phone_num);
            fgets(input, MAX_STRING_LENGTH, stdin);
            if (strlen(input) > 1) {
                strcpy(r[i].customer.phone_number, input);
            }

            // Modify Email
            printf("Enter new email (current: %s): ", r[i].customer.email);
            fgets(input, MAX_STRING_LENGTH, stdin);
            if (strlen(input) > 1) {
                input[strcspn(input, "\n")] = '\0';
                strcpy(r[i].customer.email, input);
            }

              // Modify Check-in Date
            printf("Enter new check-in date (DD-MM-YYYY, current: %02d-%02d-%d): ",
                   r[i].check_in_date.day, r[i].check_in_date.month, r[i].check_in_date.year);
            fgets(input, MAX_STRING_LENGTH, stdin);
            if (strlen(input) > 1) {
                int day, month, year;
                sscanf(input, "%02d-%02d-%04d", &day, &month, &year); // !!!!!!!!!
                r[i].check_in_date.day = day;
                r[i].check_in_date.month = month;
                r[i].check_in_date.year = year;
            }

            // Modify Number of Nights
            printf("Enter new number of nights (current: %d): ", r[i].num_nights);
            fgets(input, MAX_STRING_LENGTH, stdin);
            if (strlen(input) > 1) {
                r[i].num_nights = atoi(input);
            }

            printf("\nReservation updated successfully.\n");
             break;
             }
            }

     if (!found) {
        printf("Reservation not found.\n");
    } else {
        // Save updates to file
        update_Reservation(r, n, reservation);
    }
}




int main() {
    FILE *reservation = NULL, *room = NULL, *users = NULL;

    // Open files
    if (!open_files(&reservation, &room, &users)) return 0; // Exit on failure

    Reservation res_arr[5] = {0}; // Initialize array

    // Read reservations from file
    read_Reservation(res_arr, 5, reservation);


    // Edit a reservation
    edit_Reservation(res_arr, 5, &reservation);


    close_files(reservation, room, users);
    return 0;
}
