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
    if (res) fclose(res);
    if (room) fclose(room);
    if (user) fclose(user);
}

// Function to read reservations from file
void read_Res(Reservation r[], int n, FILE *Reserve) {
    char string_line[100];
    int i = 0;
    while (fgets(string_line, sizeof(string_line), Reserve) && i < n) {
        char *token, *datetoken, date[15];
        char tmpstr[100];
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

        i++;
    }
}

int main() {
    FILE *reservation = NULL, *room = NULL, *users = NULL;

    // Open files
    if (!open_files(&reservation, &room, &users)) return 0; // Exit on failure

    Reservation res_arr[2] = {0}; // Initialize array

    // Read reservations from file
    read_Res(res_arr, 2, reservation);

    // Print the reservations
    for (int i = 0; i < 2; i++) {
        printf("Reservation ID: %d\n", res_arr[i].reservation_id);
        printf("Room number: %d\n", res_arr[i].room.number);
        printf("Reservation status: %s\n", res_arr[i].status);
        printf("Customer name: %s\n", res_arr[i].customer.name);
        printf("Customer ID: %s\n", res_arr[i].customer.id);
        printf("Number of nights: %d\n", res_arr[i].num_nights);
        printf("Check-in date: %02d-%02d-%d\n", res_arr[i].check_in_date.day, res_arr[i].check_in_date.month, res_arr[i].check_in_date.year);
        printf("Email: %s\n", res_arr[i].customer.email);
        printf("Phone number: %s\n", res_arr[i].customer.phone_number);
        printf("--------------------------------------------------\n");
    }

    close_files(reservation, room, users);
    return 0;
}
