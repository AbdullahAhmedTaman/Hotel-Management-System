#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Headers/structs.h"

// Open files and pass file pointers by reference
int open_files(FILE **res, FILE **room, FILE **user)
{
    *res = fopen("Files\\Reservation.txt", "r+");
    if (!*res)
    {
        perror("Error opening Reservation file");
        return 0;
    }

    *room = fopen("Files\\Room.txt", "r+");
    if (!*room)
    {
        perror("Error opening Room file");
        fclose(*res); // Close the previously opened file
        return 0;
    }

    *user = fopen("Files\\users.txt", "r+");
    if (!*user)
    {
        perror("Error opening Users file");
        fclose(*res);
        fclose(*room);
        return 0;
    }

    return 1;
}

// Close files safely
void close_files(FILE *res, FILE *room, FILE *user)
{
    /* NULL check to prevent segmentation errors */
    if (res) fclose(res);
    if (room) fclose(room);
    if (user) fclose(user);
}

// Function to read reservations from file
void read_Reservation(Reservation r[], int n, FILE *Reserve)
{
    char string_line[200];
    int i = 0;
    while (fgets(string_line, sizeof(string_line), Reserve) && i < n)
    {
        char *token, *datetoken, date[15];
        char tmpstr[200];
        strcpy(tmpstr, string_line);

        token = strtok(tmpstr, ",");
        int k = 0;

        while (token != NULL)
        {
            switch (k)
            {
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
        while (datetoken != NULL)
        {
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
        if (k < 9 || r[i].check_in_date.day == 0 || r[i].check_in_date.month == 0 || r[i].check_in_date.year == 0)
        {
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
        if (r[i].reservation_id==0)
        continue;
        fprintf(*reservation, "%d,%d,%s,%s,%s,%d,%02d-%02d-%d,%s,%s",
                r[i].reservation_id, r[i].room.number, r[i].status,
                r[i].customer.name, r[i].customer.id, r[i].num_nights,
                r[i].check_in_date.day, r[i].check_in_date.month,
                r[i].check_in_date.year, r[i].customer.email,
                r[i].customer.phone_number);
    }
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

int read_date(Date *d)
{
    char date[100], tmpdate[100], *token;
    int i=0, day, month, year;
    fgets(date, 100, stdin);
    trim(date);
    strcpy_s(tmpdate, 100, date);
    int n = strlen(date);
    for(i; i<n; i++)
    {
        if(isspace(date[i]) || date[i]=='/' || date[i]=='-') continue;

        else if(!isdigit(date[i])) return 0;
    }
    token = strtok(tmpdate, " /-"); // tokinize on different types of date formats
    int j = 0;
    while (token != NULL) {
        if (j == 0)
            day = atoi(token);
        else if (j == 1)
            month = atoi(token);
        else if (j == 2)
            year = atoi(token);

        token = strtok(NULL, " /-");
        j++;
    }

    /* Various checks for invalid date input */
    if(j>3) return 0; // This means that the user have exceeded the 3-field format spacified (dd mm yyyy)
    if(year<2024 || year>2030) return 0; // This is the range of years that you are allowed to reserve in
    if(month>12 || month<1) return 0;
    if((day>31 || day<1) && (month==1 || month==3 || month==5 || month==7 || month==8 || month==10 || month==12)) return 0;
    if((day>30 || day<1) &&(month==4 || month==6 || month==9 || month==11)) return 0;
    if((day>29 || day<1) && month==2 && isLeap(year)) return 0;
    if((day>28 || day<1) && month==2 && !isLeap(year)) return 0;

    d->year=year;
    d->month=month;
    d->day=day;
    return 1;
}
void read_Room(Room room[], int n, FILE *Reserve)
{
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
                    room[i].number = atoi(token);
                    break;
                case 1:
                    strcpy_s(room[i].status, 15,token);
                    break;
                case 2:
                    strcpy_s(room[i].category, 15,token);
                    break;
                case 3:
                    room[i].ppn = atoi(token);
                    break;
            }
            token = strtok(NULL, " ");
            k++;
        }
        // Check if all fields are parsed correctly; skip if any field is invalid
        if (k < 4 || room[i].number == 0) {
           // printf("Skipping invalid room: %s", string_line);
            continue;
        }
        i++;
    }
}
// Update Room information in file
void update_Room(Room r[], int n, FILE **room) {
    *room = freopen("Files\\Room.txt", "w+", *room); // Clear file contents before updating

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
    printf("THE ROOM IS NOT FOUND\n");
    update_Room(rooms, room_count, room_file);
}

// verification of Check in date
int verify_Check_in_Date(Date current_date, Date check_in_date)
{
    if (current_date.year < check_in_date.year ||
            (current_date.year == check_in_date.year &&
             (current_date.month < check_in_date.month ||
              (current_date.month == check_in_date.month && current_date.day < check_in_date.day))))
    {
        printf("The current date is before check-in date.\n");
        return 0; // Current date is before check-in date
    }
    return 1; // Check-in allowed
}
// verification of Reservation ID function
int verify_Reservation(int reservation_id, Reservation r[], int n)
{
    for (int i = 0; i < n; i++)
    {
        if (r[i].reservation_id == reservation_id)
        {
            printf("Reservation found:\n");
            printf("Room number: %d\n", r[i].room.number);
            printf("Check-in date: %02d-%02d-%d\n",
                   r[i].check_in_date.day, r[i].check_in_date.month,
                   r[i].check_in_date.year);
            return 1; // Found
        }
    }
    printf("Reservation ID %d not found.\n", reservation_id);
    return 0; // Not found
}


// Check-in function
// Check-in function with room status update
int check_in(Reservation res_arr[], int n, FILE **reservation, Room rooms[], int room_count, FILE **room_file)
{
    char input[100];
    int reservation_id;
    Date current_date;

    // Rewind the file pointer to the beginning and read reservations from the file
    rewind(*reservation);
    read_Reservation(res_arr, n, *reservation);
    while (1)
    {
        printf("Enter the reservation ID: ");
        if (!fgets(input, sizeof(input), stdin))
        {
            printf("Error reading input.");
            continue;
        }
        trim(input);
        reservation_id = atoi(input);

        if (reservation_id == 0)
        {
            printf("Invalid reservation ID. Please try again.\n");
            continue;
        }
        printf("Check-in Date: ");

        if (!read_date(&current_date))
        {
            printf("Invalid date format. Please try again.\n");
            continue;
        }

        for (int i = 0; i < n; i++)
        {
            if (res_arr[i].reservation_id == reservation_id)
            {
                printf("Reservation found:\n");
                printf("Room number: %d\n", res_arr[i].room.number);

                if (verify_Check_in_Date(current_date, res_arr[i].check_in_date))
                {
                    if (strcmp(res_arr[i].status, "confirmed") == 0)
                    {
                        printf("The reservation is already confirmed.\n");
                    }
                    else
                    {
                        strcpy(res_arr[i].status, "confirmed");
                        printf("Reservation status updated to 'Confirmed'.\n");

                        // Update room status to "Reserved"
                        char room_number_str[10];
                        sprintf(room_number_str, "%d", res_arr[i].room.number);
                        update_room_status(room_number_str, 100, rooms, room_file);
                    }

                    // Update the reservation in the file
                    update_Reservation(res_arr, n, reservation);
                    return 1; // Success
                }
                else
                {
                    printf("Check-in date is invalid. Cannot proceed with check-in.\n");
                    return 0; // Failure due to invalid date
                }
            }
        }

        printf("The Reservation ID not found. Please try again.\n");
    }
}


int main()
{
    FILE *reservation = NULL, *room = NULL, *users = NULL;
    Room rooms[100];

    // Open files
    if (!open_files(&reservation, &room, &users))
        return 0; // Exit on failure

    Reservation res_arr[5] = {0}; // Initialize array

    // Read reservations and rooms from files
    read_Reservation(res_arr, 5, reservation);
    read_Room(rooms, 100, room); // Ensure room count is passed

    if (check_in(res_arr, 5, &reservation, rooms, 100, &room))
    {
        printf("Check-in process completed successfully.\n");
    }
    else
    {
        printf("Check-in process failed.\n");
    }

    close_files(reservation, room, users);
    return 0;
}
