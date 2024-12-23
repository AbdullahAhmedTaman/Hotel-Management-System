#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Headers/structs.h"

int open_files(FILE **res, FILE **room, FILE **user) {
    *res = fopen("Reservation.txt", "r+");
    if (!*res) {
        perror("Error opening Reservation file");
        return 0;
    }

    *room = fopen("Room.txt", "r+");
    if (!*room) {
        perror("Error opening Room file");
        fclose(*res);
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

void close_files(FILE *res, FILE *room, FILE *user) {
    if (res) fclose(res);
    if (room) fclose(room);
    if (user) fclose(user);
}

void read_Reservation(Reservation r[], int n, FILE *Reserve) {
    char string_line[200];
    int i = 0;
    while (fgets(string_line, sizeof(string_line), Reserve) && i < n) {
        char *token, date[15];
        int k = 0;

        token = strtok(string_line, ",");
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
        sscanf(date, "%d-%d-%d", &r[i].check_in_date.day, &r[i].check_in_date.month, &r[i].check_in_date.year);
        i++;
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
    if(date[0]=='\n') return -1;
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
void report(Date d,Reservation r[],int number)
{
 int i=0,flag =0;
 for(i;i<number;i++)
    {
    if ((r[i].check_in_date.day==d.day)&&(r[i].check_in_date.month==d.month)&&(r[i].check_in_date.year==d.year))
        {
            printf("Name: %s\n", r[i].customer.name);
            printf("room number: %d\n", r[i].room.number);
            printf("number of nights: %d\n", r[i].num_nights);
            printf("category: %d\n", r[i].room.category);
            printf("Reservation ID: %d\n", r[i].reservation_id);
            printf("National ID: %s\n", r[i].customer.id);
            printf("Email: %s\n", r[i].customer.email);
            printf("Phone Number: %s\n", r[i].customer.phone_number);
            printf("================================================\n");
            flag=1;
        }
    }
    if(!flag)
        printf("customer not found");
 }
int main()
{
    Reservation reservation[100];
    Date d={0};
    FILE *res = NULL, *room = NULL, *users = NULL;
    open_files(&res,&room,&users);
    read_Reservation(reservation,100,res);
    printf("enter the date(DD MM YYYY): ");
    read_date(&d);
    report(d,reservation,100);
    close_files(res, room, users);
    return 0;
}
