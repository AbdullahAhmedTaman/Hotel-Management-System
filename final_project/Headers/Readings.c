#include "structs.h"
#include <stdio.h>
#include "Verify.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

int read_Reservation(Reservation r[], int n, FILE *Reserve) {
    char string_line[200], date[15], *datetoken;
    int count = 0; // Count of successfully read reservations
    while (fgets(string_line, sizeof(string_line), Reserve) && count < n) {
        char *token;
        char tmpstr[200];
        strcpy(tmpstr, string_line);

        token = strtok(tmpstr, ",");
        int k = 0;

        while (token != NULL) {
            switch (k) {
                case 0:
                    r[count].reservation_id = atoi(token);
                    break;
                case 1:
                    r[count].room.number = atoi(token);
                    break;
                case 2:
                    strcpy(r[count].status, token);
                    break;
                case 3:
                    strcpy(r[count].customer.name, token);
                    break;
                case 4:
                    strcpy(r[count].customer.id, token);
                    break;
                case 5:
                    r[count].num_nights = atoi(token);
                    break;
                case 6:
                    strcpy(date, token);
                    break;
                case 7:
                    strcpy(r[count].customer.email, token);
                    break;
                case 8:
                    strcpy(r[count].customer.phone_number, token);
                    r[count].customer.phone_number[strcspn(r[count].customer.phone_number, "\n")] = '\0';
                    break;
            }
            token = strtok(NULL, ",");
            k++;
        }

        datetoken = strtok(date, "-");
        int j = 0;
        while (datetoken != NULL) {
            if (j == 0)
                r[count].check_in_date.day = atoi(datetoken);
            else if (j == 1)
                r[count].check_in_date.month = atoi(datetoken);
            else if (j == 2)
                r[count].check_in_date.year = atoi(datetoken);

            datetoken = strtok(NULL, "-");
            j++;
        }

        // Check if all fields are parsed correctly; skip if any field is invalid
        if (k < 9 || r[count].check_in_date.day == 0 || r[count].check_in_date.month == 0 || r[count].check_in_date.year == 0) {
            //printf("Skipping invalid reservation: %s", string_line);
            continue;
        }
        count++;
    }

    return count; // Return the actual count of successfully read reservations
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
    remove_spaces(number);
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

int read_date(Date *d)
{
    char date[100], tmpdate[100], *token;
    int i=0, day, month, year;
    fgets(date, 100, stdin);
    if(date[0]=='\n') return 5;  // i just like number 5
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

int read_room_category(char *category)
{
    char input[15];
    int choice;
    printf("Choose Room Category Number:\n1: SeaView\n2: LakeView\n3: GardenView\n");

    while (1)
    {
        printf("Enter your choice (1, 2, or 3): ");
        fgets(input, sizeof(input), stdin);
        if(input[0]=='\n') return 5;

        // Remove newline character from input
        input[strcspn(input, "\n")] = '\0';

        // Try converting to an integer
        char *endptr;
        choice = strtol(input, &endptr, 10);

        // Validate if the input is a number and within the range
        if (endptr != input && *endptr == '\0' && (choice >= 1 && choice <= 3))
        {
            break; // Valid input
        }
        else
        {
            printf("Invalid input. Please enter a valid number (1, 2, or 3).\n");
        }
    }

    // Map choice to category
    switch (choice)
    {
    case 1:
        strcpy(category, "SeaView");
        break;
    case 2:
        strcpy(category, "LakeView");
        break;
    case 3:
        strcpy(category, "GardenView");
        break;
    }

    printf("The category you chose: %s\n", category);
    return 1; // Successfully read category
}
