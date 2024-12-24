#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Headers/structs.h"

void trim(char *str) {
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

// Update Room information in file
void update_Room(Room r[], int n, FILE **room)
{
    *room = freopen("Room.txt", "w+", *room); // Clear file contents before updating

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
    while (num_nights>0)
    {
        int daysCurrentMonth = daysInMonth(date.month,date.year);
        if (date.day + num_nights <= daysCurrentMonth)
        {
            date.day += num_nights;
            num_nights = 0;
        }
        else
        {
            num_nights -= (daysCurrentMonth - date.day +1);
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

int dateToDays(Date date) // converts date to number of days since a reference
{
    int days = 0;
    for (int y=0; y<date.year; y++)
    {
        days += isLeap(date.year) ? 366 : 365;
    }
    for (int m=1; m<date.month; m++)
    {
        days += daysInMonth(m,date.year);
    }
    days += date.day;

    return days;
}

// Update room status
void update_room_status(int room_number, int room_count, Room rooms[], FILE **room_file)
{
    int flag=1;
    for (int i = 0; i < room_count; i++)
    {
        if (rooms[i].number == room_number)
        {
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
        fprintf(*reservation, "%d,%d,%s,%s,%s,%d,%02d-%02d-%d,%s,%s\n",
                r[i].reservation_id, r[i].room.number, r[i].status,
                r[i].customer.name, r[i].customer.id, r[i].num_nights,
                r[i].check_in_date.day, r[i].check_in_date.month,
                r[i].check_in_date.year, r[i].customer.email,
                r[i].customer.phone_number);
    }
}
void deleteReservation (int room_num, Reservation res[], int n, FILE **Reserve) // di 7owar di
{
    int i, newCount=0;
    for (i=0; i<n; i++) //mabda2eyan
    {
        if (!(res[i].room.number == room_num))
        {
            res[newCount++]=res[i++];
        }
    }
    update_Reservation(res,n,&*Reserve);
}

void check_out(Reservation *r, Room  *rooms, int n, int room_num, int room_count, FILE **room, FILE **reservation)
{
    float bill;
    int valid;
    Date checkout_d;

    for (int i = 0; i<n; i++)
    {
         
        if(strcmp(r[i].status,"confirmed") == 0)
        {
try_again:
            
            printf("enter checkout date: ");
            valid = read_date(&checkout_d);
            Date actualcheckout = addingDays(checkout_d,r[i].num_nights);
            if (!valid)
            {
                printf("invalid date!\ndo you want to try again? (1: yes, 0: no) ");
                char input[10];
                char * endptr;
                int choice;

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

                        printf("\aplease enter valid response! (1: yes, 0: no) ");

                    }
                    if (choice == 0)
                        return;
                    else if (choice == 1) 
                       goto try_again;

                    /* ask user for room number */
                }
            }

            /* for loop to find the room number */

            if (checkout_d.day == actualcheckout.day && checkout_d.month == actualcheckout.month && checkout_d.year == actualcheckout.year)
            {
                bill=(r[i].room.ppn)*(r[i].num_nights);
                printf("PRICE PER NIGHT: %d\nNUMBER OF NIGHTS STAYED: %d\nTOTAL COST: %.2f",r[i].room.ppn,r[i].num_nights,bill);
            }
            else
            {
                //in case of early or late checkout
                int start = dateToDays(r[i].check_in_date);
                int end = dateToDays(checkout_d);
                int actual_nights = end - start;
                bill = (r[i].room.ppn)*actual_nights;
                printf("PRICE PER NIGHT: %d\nNUMBER OF NIGHTS STAYED: %d\nTOTAL COST: %.2f",r[i].room.ppn,actual_nights,bill);
            }
            update_room_status(0, 10, rooms, &*room);
            update_Reservation(r, n, &*reservation);
            deleteReservation (0,r,10,&*reservation);  // modify after finish!!
        }
    }

}

int main()
{
    FILE *reservation = NULL, *room = NULL, *users = NULL;
    
    // Open files
    if (!open_files(&reservation, &room, &users)) {printf("it works"); return 0; }// Exit on failure
    

    int n=10, room_num=0, room_count=0;
    char room_number[100];
    Reservation res_arr[10] = {0}; // Initialize array
    Room room_arr[100] = {0};

    // Read reservations from file
    read_Reservation(res_arr, n, reservation);
    for (int i = 0; i < 5; i++) { // Correct loop range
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
        printf("--------------------------------------------------\n");}
    read_Rooms(room_arr, &room_num, room);

    check_out(res_arr, room_arr, 10, 0, 0, &room, &reservation);
    printf("dfpk");

    close_files(reservation, room, users);
    return 0;
}