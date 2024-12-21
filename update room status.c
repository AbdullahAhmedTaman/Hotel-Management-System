#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Headers/structs.h"

// Open files and pass file pointers by reference
int open_files(FILE **res, FILE **room, FILE **user) {
    *res = fopen("Reservation.txt", "r+");
    if (!*res) {
        perror("Error opening Reservation file");
        return 0;
    }

    *room = fopen("Room.txt", "r+");
    if (!*room) {
        perror("Error opening Room file");
        fclose(*res); // Close the previously opened file
        return 0;
    }

    *user = fopen("users.txt", "r+");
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
                case 0: r[i].reservation_id = atoi(token); break;
                case 1: r[i].room.number = atoi(token); break;
                case 2: strcpy(r[i].status, token); break;
                case 3: strcpy(r[i].customer.name, token); break;
                case 4: strcpy(r[i].customer.id, token); break;
                case 5: r[i].num_nights = atoi(token); break;
                case 6: strcpy(date, token); break;
                case 7: strcpy(r[i].customer.email, token); break;
                case 8: strcpy(r[i].customer.phone_number, token); break;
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

// Function to trim leading and trailing spaces
void trim(char *str) {
    int i = 0, j = strlen(str) - 1;

    // Trim leading spaces
    while (isspace((unsigned char)str[i])) i++;

    // Trim trailing spaces
    while (j >= 0 && isspace((unsigned char)str[j])) j--;

    // Shift and null-terminate
    memmove(str, str + i, j - i + 1);
    str[j - i + 1] = '\0';
}

// Read rooms from Room.txt
void read_Rooms(Room r[], int *count, FILE *room) {
    char line[200];
    int i = 0;

    while (fgets(line, sizeof(line), room)) {
        sscanf(line, "%d %s %s %d",
               &r[i].number, r[i].status, r[i].category, &r[i].ppn);
        i++;
    }
    *count = i;
}

// Update Room information in file
void update_Room(Room r[], int n, FILE **room) {
    *room = freopen("Room.txt", "w+", *room); // Clear file contents before updating

    for (int i = 0; i < n; i++) {
        fprintf(*room, "%d %s %s %d\n",
                r[i].number, r[i].status, r[i].category, r[i].ppn);
    }
}

// Update room status
void update_room_status(char room_n[], int room_count, Room rooms[], FILE **room_file) {
    int room_number = atoi(room_n),flag=1;
    for (int i = 0; i < room_count; i++) {
        if (rooms[i].number == room_number) {
            if (strcmp(rooms[i].status, "Available") == 0)
                {
                strcpy(rooms[i].status, "Reserved");
                printf("THE STATUS UPDATED SUCCSEFULLY");
                flag=0;
                }
            else if (strcmp(rooms[i].status, "Reserved") == 0)
                {
                strcpy(rooms[i].status, "Available");
                printf("THE STATUS UPDATED SUCCSEFULLY");
                flag=0;
                }
        }
    }
    if(flag)
    printf("THE ROOM IS NOT FOUND");
    update_Room(rooms, room_count, room_file);
}

// Main function
int main() {
    Reservation reservations[100];
    Room rooms[100];
    int room_count = 0;
    char room_number[100];
    FILE *reservation_file = NULL, *room_file = NULL, *users_file = NULL;

    if (!open_files(&reservation_file, &room_file, &users_file)) {
        return 1; // Exit if files can't be opened
    }

    read_Rooms(rooms, &room_count, room_file);

    printf("Enter the room number: ");
    if (fgets(room_number, sizeof(room_number), stdin)) {
        trim(room_number);
        update_room_status(room_number, room_count, rooms, &room_file);
    } else {
        printf("Invalid input.\n");
    }

    close_files(reservation_file, room_file, users_file);
    return 0;
}
