#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Headers/structs.h"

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
    if (res) fclose(res);
    if (room) fclose(room);
    if (user) fclose(user);
}

void trim(char *str)
{
    int i = 0, j = 0;

    // Skip leading spaces
    while (str[i] == ' ') i++;

    // Shift the characters of string to remove leading spaces
    while (str[j++] = str[i++]);
}

int isLeap(int year)
{
    return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

int read_date(Date *d)
{
    char date[100], tmpdate[100], *token;
    int i=0, day, month, year;
    fgets(date, 100, stdin);
    if(date[0]=='\n') return 5;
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
    while (token != NULL)
    {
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

// Update Room information in file
void update_Room(Room r[], int n, FILE **room)
{
    *room = freopen("Files\\Room.txt", "w+", *room); // Clear file contents before updating

    for (int i = 0; i < n; i++)
    {
        fprintf(*room, "%d %s %s %d\n",
                r[i].number, r[i].status, r[i].category, r[i].ppn);
    }
}

void read_Rooms(Room r[], int *count, FILE *room)
{
    char line[200];
    int i = 0;

    while (fgets(line, sizeof(line), room))
    {
        if (sscanf(line, "%d %s %s %d",
                   &r[i].number, r[i].status, r[i].category, &r[i].ppn) == 4)
        {
            i++;
        }
        else
        {
            // printf("Skipping invalid room line: %s", line);
        }
    }
    *count = i; // Set count to the number of valid rooms read
    //printf("Total rooms read: %d\n", *count);
}

int daysInMonth(int month, int year)
{
    int days[]= {31,28,31,30,31,30,31,31,30,31,30,31};
    if (month == 2 && isLeap(year))
    {
        return 29;
    }
    return days[month-1];
}

Date addingDays(Date date, int num_nights)
{
    while (num_nights > 0)
    {
        int daysCurrentMonth = daysInMonth(date.month, date.year);
        if (date.day + num_nights <= daysCurrentMonth)
        {
            date.day += num_nights;
            num_nights = 0;
        }
        else
        {
            num_nights -= (daysCurrentMonth - date.day);
            date.day = 1;
            date.month++;
            if (date.month > 12)
            {
                date.month = 1;
                date.year++;
            }
        }
    }

    return date;
}

int dateToDays(Date date)
{
    int days = 0;
    for (int y = 1; y < date.year; y++)
    {
        days += isLeap(y) ? 366 : 365;
    }
    for (int m = 1; m < date.month; m++)
    {
        days += daysInMonth(m, date.year);
    }
    days += date.day;

    return days;
}

// Update room status
void update_room_status(int room_n, int room_count, Room rooms[], FILE **room_file) {
    //int room_number = atoi(room_n)//
    int flag=1;
    for (int i = 0; i < room_count; i++) {
        if (rooms[i].number == room_n) {
            if (strcmp(rooms[i].status, "Available") == 0)
                {
                strcpy(rooms[i].status, "Reserved");
                printf("THE STATUS UPDATED SUCCSEFULLY\n");
                flag=0;
                }
            else if (strcmp(rooms[i].status, "Reserved") == 0)
                {
                strcpy(rooms[i].status, "Available");
                printf("THE STATUS UPDATED SUCCSEFULLY\n");
                flag=0;
                }
        }
    }
    if(flag)
    printf("THE ROOM IS NOT FOUND\n");
    update_Room(rooms, room_count, room_file);
}

// Function to read reservations from file
void read_Reservation(Reservation r[], int n, FILE *Reserve)
{
    char string_line[200], date[15], *datetoken;
    int i = 0;
    while (fgets(string_line, sizeof(string_line), Reserve) && i < n)
    {
        char *token;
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
            //printf("Skipping invalid reservation: %s", string_line);
            continue;
        }
        i++;
    }
}

void read_Room(Room room[], int n, FILE *Reserve)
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
        if (k < 4 || room[i].number == 0)
        {
            printf("Skipping invalid room: %s", string_line);
            continue;
        }
        i++;
    }
}

void update_Reservation(Reservation r[], int n, FILE **reservation)
{
    *reservation = freopen("Files\\Reservation.txt", "w+", *reservation); // Clear file contents before updating it.

    for (int i = 0; i < n; i++)
    {
        // Write each reservation to the file without an extra newline at the end
        if(r[i].reservation_id==0) continue;
        fprintf(*reservation, "%d,%d,%s,%s,%s,%d,%02d-%02d-%d,%s,%s",
                r[i].reservation_id, r[i].room.number, r[i].status,
                r[i].customer.name, r[i].customer.id, r[i].num_nights,
                r[i].check_in_date.day, r[i].check_in_date.month,
                r[i].check_in_date.year, r[i].customer.email,
                r[i].customer.phone_number);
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

void deleteReservation (int room_num, Reservation res[], int n) // di 7owar di
{
    int i, newCount=0;
    for (i=0; i<n; i++) //mabda2eyan
    {
        if (!(res[i].room.number == room_num))
        {
            res[newCount++]=res[i];
        }
    }
}

int checkout_bill(Date check_in, Date checkout, int price_per_night, int *nights_stayed)
{
    int check_in_days = dateToDays(check_in);    // Convert check-in date to days
    int checkout_days = dateToDays(checkout);    // Convert checkout date to days
    if (checkout_days <= check_in_days)
    {
        printf("Error: Checkout date must be after check-in date.\n");
        return -1;  // Return error value
    }
    *nights_stayed = checkout_days - check_in_days;  // Calculate the actual nights stayed
    return price_per_night * (*nights_stayed);  // Calculate the total bill
}

int check_out(int n, Reservation r[], Room rooms[], FILE **reservation, FILE **room)
{
    int room_num, valid = 0, i, bill, nights_stayed;
    Date checkout_d;
    char input[20]; // Buffer for user input
    char *endptr;

    // Ask the user for the room number
    printf("Enter the room number to check out: ");
    while (1)
    {
        if (fgets(input, sizeof(input), stdin) != NULL)
        {
            room_num = strtol(input, &endptr, 10);
            if (endptr != input && *endptr == '\n' && room_num > 0) // Ensure valid input
            {
                break;
            }
        }
        printf("Invalid input. Please enter a valid room number: ");
    }

    // Find the reservation for the entered room number
    for (i = 0; i < n; i++)
    {
        if (r[i].room.number == room_num)
        {
            valid = 1; // Found a reservation for this room number
            break;
        }
    }

    if (!valid)
    {
        printf("Room number %d not found in reservations.\n", room_num);
        return 1; // Room not found
    }

    // Check if the reservation status is "confirmed"
    if (strcmp(r[i].status,"unconfirmed")==0) // Replace `CONFIRMED` with the actual value or enum for "confirmed"
    {
        printf("\aThe reservation for room %d is not confirmed.\n**Cannot proceed with checkout**\n", room_num);
        return 2; // Reservation not confirmed
    }

    while (1)
    {
        printf("Enter checkout date (dd mm yyyy): ");
        int date_read_status = read_date(&checkout_d);
        if (date_read_status == 1)
        {
            break; // Valid date
        }
        else
        {
            printf("Invalid date format. Please try again.\n");
        }
    }

    // Calculate the checkout bill based on actual nights stayed
    bill = checkout_bill(r[i].check_in_date, checkout_d, rooms[i].ppn, &nights_stayed);
    if (bill < 0)
    {
        return 3; // Error in bill calculation
    }

    printf("PRICE PER NIGHT: %d\nNUMBER OF NIGHTS STAYED: %d\nTOTAL COST: %d\n",
           rooms[i].ppn, nights_stayed, bill);

    // Update room status and reservation file
    update_room_status(room_num, n, rooms, &*room);
    deleteReservation(room_num, r, n);
    update_Reservation(r, n - 1, reservation);
    printf("Checkout completed for room %d.\n", room_num);

    return 0; // Success
}

int main()
{
    FILE *reservation = NULL, *room = NULL, *users = NULL;

    // Open files
    if (!open_files(&reservation, &room, &users))
    {
        printf("it works");    // Exit on failure
        return 0;
    }


    int n=100, room_num=0, room_count=0;
    char room_number[100];
    Reservation res_arr[100] = {0}; // Initialize array
    Room room_arr[100] = {0};

    // Read reservations from file
    read_Reservation(res_arr, n, reservation);
    for (int i = 0; i < 2; i++)   // Correct loop range
    {
        printf("Reservation ID: %d\n", res_arr[i].reservation_id);
        printf("Room number: %d\n", res_arr[i].room.number);
        printf("Reservation status: %s\n", res_arr[i].status);
        printf("Customer name: %s\n", res_arr[i].customer.name);
        printf("Customer ID: %s\n", res_arr[i].customer.id);
        printf("Number of nights: %d\n", res_arr[i].num_nights);
        printf("Check-in date: %02d-%02d-%d\n",
               res_arr[i].check_in_date.day, res_arr[i].check_in_date.month,
               res_arr[i].check_in_date.year);
        printf("Email: %s\n", res_arr[i].customer.email);
        printf("Phone number: %s\n", res_arr[i].customer.phone_number);
        printf("--------------------------------------------------\n");
    }
    read_Rooms(room_arr, &room_num, room);

    if (!check_out(n, res_arr,room_arr,&reservation,&room))
    {
        printf("Check-out process completed successfully.\n");
    }
    /*else
    {
        printf("Check-out process failed.\n");
    }*/
    close_files(reservation, room, users);
    return 0;
}
