#include "structs.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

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

int verify_email(char str[])
{
    int n = strlen(str), foundAt=0, foundDot=0;
    for (int i=0; i<n; i++)
    {
        if(str[i]=='@' && str[i+1]!='.') foundAt=1;
        else if(str[i]=='.' && foundAt==1 && str[i+1]!='\0') foundDot=1;
    }
    if(foundAt && foundDot) return 1;
    return 0;
}

int isLeap(int year) {
    return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

int random_is_present(int num, Reservation r[], int size) {
    for (int i = 0; i < size; i++) {
        if (r[i].reservation_id == num) {
            return 1;
        }
    }
    return 0;
}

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

int get_valid_choice(int min, int max)
{
    char input[15];
    int choice;

    while (1)
    {
        printf("Choose a number from (%d-%d): ", min, max);
        fgets(input, sizeof(input), stdin);
        remove_spaces(input);

        // Check if input is numeric
        int valid = 1;
        for (size_t i = 0; i < strlen(input) - 1; i++)   // Exclude newline
        {
            if (!isdigit(input[i]))
            {
                valid = 0;
                break;
            }
        }

        if (valid)
        {
            choice = atoi(input);
            if (choice >= min && choice <= max)
            {
                return choice; // Valid choice
            }
        }

        printf("Invalid input. Please enter a number between %d and %d.\n", min, max);
    }
}
