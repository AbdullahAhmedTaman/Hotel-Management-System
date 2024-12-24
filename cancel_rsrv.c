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
            //printf("Skipping invalid reservation: %s", string_line);
            continue;
        }

        i++;
    }
}





void update_Reservation(Reservation r[], int n, FILE **reservation) {
    *reservation = freopen("Files\\Reservation.txt", "w+", *reservation); // Clear file contents before updating it.

    for (int i = 0; i < n; i++) {
        // Write each reservation to the file without an extra newline at the end
        if(r[i].room.number == 0) continue;
        fprintf(*reservation, "%d,%d,%s,%s,%s,%d,%02d-%02d-%d,%s,%s",
                r[i].reservation_id, r[i].room.number, r[i].status,
                r[i].customer.name, r[i].customer.id, r[i].num_nights,
                r[i].check_in_date.day, r[i].check_in_date.month,
                r[i].check_in_date.year, r[i].customer.email,
                r[i].customer.phone_number);
    }
}


void read_Rooms(Room r[], int *count, FILE *room) {
    char line[200];
    int i = 0;

    while (fgets(line, sizeof(line), room)) {
        if (sscanf(line, "%d %s %s %d",
                   &r[i].number, r[i].status, r[i].category, &r[i].ppn) == 4) {
            i++;
        } else {
           // printf("Skipping invalid room line: %s", line);
        }
    }
    *count = i; // Set count to the number of valid rooms read
    //printf("Total rooms read: %d\n", *count);
}

// Update Room information in file
void update_Room(Room r[], int n, FILE **room) {
    *room = freopen("Files\\Room.txt", "w+", *room); // Clear file contents before updating
    if (!*room) {
        printf("Error reopening Room file for writing");
        return;
    }

    for (int i = 0; i < n; i++) {
        if (r[i].number > 0 && strlen(r[i].status) > 0 && strlen(r[i].category) > 0) {
            fprintf(*room, "%d %s %s %d\n",
                    r[i].number, r[i].status, r[i].category, r[i].ppn);
        } else {
            //printf("Skipping invalid room data at index %d\n", i);
        }
    }
}


Room find_room(Room room[], int n, char *category) {
    for (int i = 0; i < n; i++) {
        if (strcmp(room[i].category, category) == 0 && strcmp(room[i].status, "Available") == 0) {
            return room[i];
        }
    }
    Room r = {0}; // Default empty room if no match is found
    return r;
}



// Update room status
void update_room_status(int room_number, int room_count, Room rooms[], FILE **room_file) {
    int flag=1;
    for (int i = 0; i < room_count; i++) {
        if (rooms[i].number == room_number) {
            if (strcmp(rooms[i].status, "Available") == 0)
                {
                strcpy(rooms[i].status, "Reserved");
                printf("THE ROOM STATUS IS UPDATED SUCCSEFULLY\n");
                flag=0;
                }
            else if (strcmp(rooms[i].status, "Reserved") == 0)
                {
                strcpy(rooms[i].status, "Available");
                printf("THE ROOM STATUS IS UPDATED SUCCSEFULLY\n");
                flag=0;
                }
        }
    }
    if(flag)
    printf("THE ROOM IS NOT FOUND\n");
    update_Room(rooms, room_count, room_file);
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

int saveChanges()
{
    char input[10];
    char * endptr;
    int choice;

    printf("\aAre you sure you want to save changes? (1: save, 0: discard) ");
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


void remove_spaces(char* str) {
    char* d = str;
    do {
        while (*d == ' ') {
            ++d;
        }
    } while (*str++ = *d++);
}

void trim(char *str) {
    int i = 0, j = 0;

    // Skip leading spaces
    while (str[i] == ' ') i++;

    // Shift the characters of string to remove leading spaces
    while (str[j++] = str[i++]);
}

int isLeap(int year) {
    return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

void deleteReservation(int room_num, Reservation res[], int n)
{
    int i, newCount = 0;
    for (i = 0; i < n; i++)
    {
        if (res[i].room.number != room_num)
        {
            res[newCount++] = res[i];
        }
    }

}


void cancel_Reservation(Reservation r[],Room room_arr[], int n, FILE **reservation,FILE **room_file)
{
    //validate id and room num don't forget
    int  res_id = 0, room_number = 0,old_room_num=0, found = 0,i=0; //found flag as indication the resrv was found
    char res_id_str[MAX_STRING_LENGTH],room_number_str[MAX_STRING_LENGTH];

    char choice[MAX_STRING_LENGTH];
    int j=0;

    // Ask the user to search by reservation ID or room number
    printf("Delete reservation by:\n");
    printf("1. Reservation ID\n");
    printf("2. Room Number\n");
    rescanchoice:
    printf("Enter your choice: ");

    fgets(choice,MAX_STRING_LENGTH,stdin);
    choice[strcspn(choice, "\n")] = '\0';
    remove_spaces(choice);
    int temp_n = strlen(choice);
    int flag = 1;


    for(j=0;j<temp_n;j++)
        if(!isdigit(choice[j])&&temp_n>1)
            {
                printf("Invalid choice\n");
                 flag =0;
                break;
            }

    if(!flag)
        goto rescanchoice;
    // Search for reservation
    if (atoi(choice) == 1) {
        printf("Enter Reservation ID: ");
        fgets(res_id_str, MAX_STRING_LENGTH, stdin);
        res_id_str[strcspn(res_id_str, "\n")] = '\0';
        remove_spaces(res_id_str);
        res_id = atoi(res_id_str);
    } else if (atoi(choice) == 2) {
        printf("Enter Room Number: ");
        fgets(room_number_str, MAX_STRING_LENGTH, stdin);
        room_number_str[strcspn(room_number_str, "\n")] = '\0';
        remove_spaces(room_number_str);
        room_number = atoi(room_number_str);
    } else {
        printf("Invalid choice\n");
        goto rescanchoice;

    }
     for (i = 0; i < n; i++) {
        if ((atoi(choice) == 1 && r[i].reservation_id == res_id) ||
            (atoi(choice) == 2 && r[i].room.number == room_number)) {

            found = 1; //the resrv was found


            printf("\nReservation found. Current details:\n");
            printf(" ID: %d\n Room: %d\n Status: %s\n Name: %s\n ID: %s\n Nights: %d\n Check-in: %02d-%02d-%d\n Email: %s\n Phone: %s\n",
                   r[i].reservation_id, r[i].room.number, r[i].status,
                   r[i].customer.name, r[i].customer.id, r[i].num_nights,
                   r[i].check_in_date.day, r[i].check_in_date.month,
                   r[i].check_in_date.year, r[i].customer.email,
                   r[i].customer.phone_number);



                   //Deleting reservation
                   if(strcmp(r[i].status,"confirmed") == 0)
                    {
                        printf("\aCan not delete reservation as it is already confirmed.\n");
                        return;

                    }

                     old_room_num = r[i].room.number;


                   printf("Are you sure you want to delete this reservation ? \n\n");



                   deleteReservation(r[i].room.number,r,n);

                    break; //exit loop

             }
            }

     if (!found)
        {
        printf("Reservation not found.\n");
        }
    else {
        if(saveChanges()){
        // Save updates to files


        update_room_status(old_room_num,n,room_arr,room_file);

        update_Reservation(r, n-1, reservation);

        printf("\nReservation was deleted successfully.\n");
                        }

    }
}




int main() {
    FILE *reservation = NULL, *room = NULL, *users = NULL;

    // Open files
    if (!open_files(&reservation, &room, &users)) return 0; // Exit on failure

    Reservation res_arr[5] = {0}; // Initialize array
    Room room_arr[5] = {0};



    // Read reservations from file
    read_Reservation(res_arr, 5, reservation);

    // Read rooms from file
    int n = 0;

    read_Rooms(room_arr,&n,room);

    // Cancel a reservation
    cancel_Reservation(res_arr,room_arr,5, &reservation,&room);




    close_files(reservation, room, users);
    return 0;
}
