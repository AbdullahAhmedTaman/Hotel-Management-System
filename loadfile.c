#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Headers/structs.h"

// Open files and pass file pointers by reference
int open_files(FILE **res, FILE **room, FILE **user) {
    *res = fopen("Files\\Reservation.txt", "r+");
    if (!*res) {
        printf("Error opening Reservation file");
        return 0;
    }

    *room = fopen("Files\\Room.txt", "r+");
    if (!*room) {
        printf("Error opening Room file");
        fclose(*res); // Close the previously opened file
        return 0;
    }

    *user = fopen("Files\\users.txt", "r+");
    if (!*user) {
        printf("Error opening Users file");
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
    char string_line[200], date[15], *datetoken;
    int i = 0;
    while (fgets(string_line, sizeof(string_line), Reserve) && i < n) {
        char *token;
        char tmpstr[200];
        strcpy(tmpstr, string_line);

        token = strtok(tmpstr, " ");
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
            printf("Skipping invalid room: %s", string_line);
            continue;
        }
        i++;
    }
}

void update_Reservation(Reservation r[], int n, FILE **reservation) {
    *reservation = freopen("Files\\Reservation.txt", "w+", *reservation); // Clear file contents before updating it.

    for (int i = 0; i < n; i++) {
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

void sort_by_date(Reservation r[], int n, FILE **reservation) {
    int i, j;
    Reservation tmp = {0};

    // Sort by year
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (r[j].check_in_date.year > r[j + 1].check_in_date.year) {
                tmp = r[j];
                r[j] = r[j + 1];
                r[j + 1] = tmp;
            }
        }
    }

    // Sort by month
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (r[j].check_in_date.year == r[j + 1].check_in_date.year &&
                r[j].check_in_date.month > r[j + 1].check_in_date.month) {
                tmp = r[j];
                r[j] = r[j + 1];
                r[j + 1] = tmp;
            }
        }
    }

    // Sort by day
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (r[j].check_in_date.year == r[j + 1].check_in_date.year &&
                r[j].check_in_date.month == r[j + 1].check_in_date.month &&
                r[j].check_in_date.day > r[j + 1].check_in_date.day) {
                tmp = r[j];
                r[j] = r[j + 1];
                r[j + 1] = tmp;
            }
        }
    }

    update_Reservation(r, n, &*reservation);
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

void trim(char *str) {
    int i = 0, j = 0;

    // Skip leading spaces
    while (str[i] == ' ') i++; 

    // Shift the characters of string to remove leading spaces
    while (str[j++] = str[i++]);
}

void remove_spaces(char* str) {
    char* d = str;
    do {
        while (*d == ' ') {
            ++d;
        }
    } while (*str++ = *d++);
}

int read_name(CustomerInfo *c)
{
    char name[100];
    printf("Customer name: ");
    fgets(name, 100, stdin);
    name[strcspn(name, "\n")] = '\0';
    int n = strlen(name);
    for(int i=0; i<n; i++)
    {
        if(isspace(name[i])) continue;  // Skip spaces between names
        else if(!isalpha(name[i])) return 0;   // invalid name
    }
    formatString(name);
    strcpy_s(c->name, 100, name);
    return 1;       // read name successfully
}

int read_NID(CustomerInfo *c)
{
    char id[100];
    printf("Customer national ID: ");
    fgets(id, 100, stdin);
    trim(id);
    id[strcspn(id, "\n")] = '\0';
    int n = strlen(id);
    for (int i=0; i<n; i++)
    {
        if(!isdigit(id[i]))
            return 0;  // Invalid ID
    }
    strcpy_s(c->id, 100, id);
    return 1;
}

int verify_email(char str[])
{
    int n = strlen(str), foundAt=0, foundDot=0;
    for (int i=0; i<n; i++)
    {
        if(str[i]=='@' && str[i+1]!='.') foundAt=1;
        else if(str[i]=='.' && foundAt==1) foundDot=1;
    }
    if(foundAt && foundDot) return 1;
    return 0;
}

int read_email(CustomerInfo *c)
{
    char email[100];
    printf("Customer Email: ");
    fgets(email, 100, stdin);
    trim(email);
    email[strcspn(email, "\n")] = '\0';
    if(!verify_email(email))
        return 0;  // Invalid Email
    strcpy_s(c->email, 100, email);
    return 1;
}

int read_phone_number(CustomerInfo *c)
{
    char number[100], tmpnum[100];
    int i=0;
    printf("Customer Phone number: ");
    fgets(number, 100, stdin);
    trim(number);
    strcpy_s(tmpnum, 100, number);
    tmpnum[strcspn(tmpnum, "\n")] = '\0';
    int n = strlen(tmpnum);
    if(tmpnum[i]=='+') i++;
    for (i; i<n; i++)
    {
        if(!isdigit(tmpnum[i]))
            return 0;  // Invalid number
    }
    strcpy_s(c->phone_number, 100, number);
    return 1;
}

int isLeap(int year) {
    return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

int read_date(Date *d)
{
    char date[100], tmpdate[100], *token;
    int i=0, day, month, year;
    printf("check-in Date: ");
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

int read_non(Reservation *r)
{
    char number[100];
    int i=0;
    printf("Number of nights: ");
    fgets(number, 100, stdin);
    trim(number);
    number[strcspn(number, "\n")] = '\0';
    int n = strlen(number);
    for(i; i<n; i++)
    {
        if(!isdigit(number[i])) return 0;
    }
    r->num_nights = atoi(number);
    return 1;
}

int read_room_category(Room *r)
{
    char category[100];
    printf("Room Category: ");
    fgets(category, 100, stdin);
    category[strcspn(category, "\n")] = '\0';
    formatString(category);
    remove_spaces(category);
    if(strcmp(category, "SeaView") == 0 || strcmp(category, "LakeView") == 0 || strcmp(category, "GardenView") == 0)
    {
        strcpy_s(r->category, 100, category);
        return 1;       // read Category successfully
    }
    else return 0;
}

void input_reservation(FILE **reservation)
{
    Reservation r; CustomerInfo c; Date d; Room room;
    char date[15], *datetoken;
    *reservation = freopen("Files\\Reservation.txt", "a+", *reservation);
    printf("Please the provide the following details:\n");
    if(!read_name(&c))
    {
        printf("Invalid name!\nName should only contain alphabet characters");
        return;   // change it to ask the user if he wants to try again!!!
    }
    if(!read_NID(&c))
    {
        printf("Invalid Ntional ID!\nID should only contain digits");
        return;   // change it to ask the user if he wants to try again!!!
    }
    if(!read_email(&c))
    {
        printf("Invalid Email!\n");
        return;   // change it to ask the user if he wants to try again!!!
    }
    if(!read_phone_number(&c))
    {
        printf("Invalid Phone number!\nMake sure the the number doesn't contain spaces");
        return;   // change it to ask the user if he wants to try again!!!
    }
    if(!read_date(&d))
    {
        printf("Invalid Date!\nMake sure the date follows this format (DD MM YYYY)");
        return;  // change it to ask the user if he wants to try again!!!
    }
    if(!read_non(&r))
    {
        printf("Invalid Number of Nights!\n");
        return;  // change it to ask the user if he wants to try again!!!
    }
    if(!read_room_category(&room))
    {
        printf("Invalid Room category!\nYou can choose a category from (SeaView-LakeView-GardenView)");
        return;  // change it to ask the user if he wants to try again!!!
    }
    
    r.check_in_date = d;
    r.customer = c;
    r.room = room;

    /* Here i will randomize a unique RID */

    printf("Reservation is done succesfully!\nThe Reservation ID is: %d", r.reservation_id);
    printf("--------------------------------------------------\n");
    printf("Reservation ID: %d\n", r.reservation_id);
    printf("Room number: %d\n", r.room.number);
    printf("Reservation status: %s\n", r.status);
    printf("Customer name: %s\n", r.customer.name);
    printf("Customer ID: %s\n", r.customer.id);
    printf("Number of nights: %d\n", r.num_nights);
    printf("Check-in date: %02d-%02d-%d\n",
            r.check_in_date.day, r.check_in_date.month,
            r.check_in_date.year);
    printf("Email: %s\n", r.customer.email);
    printf("Phone number: %s\n", r.customer.phone_number);
    printf("--------------------------------------------------\n");
}

int main() {
    FILE *reservation = NULL, *room = NULL, *users = NULL;

    // Open files
    if (!open_files(&reservation, &room, &users)) return 0; // Exit on failure

    Reservation res_arr[5] = {0}; // Initialize array

    // Read reservations from file
    read_Reservation(res_arr, 5, reservation);
    
    // Sort reservations by date
    //sort_by_date(res_arr, 5, &reservation);

    // Print the reservations
    /*for (int i = 0; i < 5; i++) { // Correct loop range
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
    }*/

    //Reservation r;
    input_reservation(&reservation);
    close_files(reservation, room, users);
    return 0;
}
