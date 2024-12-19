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

void view_coustmer_details(char name[], char id[], Reservation r[], int n) {
    int m=strlen(name),i=0;
    formatString(name);
    int flag=1,res_id = atoi(id);
    for (int i = 0; i < n; i++) { // if input is \n
        if(m<1)
        {flag=0;
        break;}
        if (strcmp(name, r[i].customer.name) == 0 || (r[i].reservation_id == res_id&&r[i].reservation_id!=0)) {
            printf("Name: %s\n", r[i].customer.name);
            printf("Reservation ID: %d\n", r[i].reservation_id);
            printf("National ID: %s\n", r[i].customer.id);
            printf("Email: %s\n", r[i].customer.email);
            printf("Phone Number: %s\n", r[i].customer.phone_number);
            break;
        }
    else flag=0;
    }
    if(!flag)
        printf("customer not found");
}

int main() {
    system("color b0");
    Reservation r[100];
    FILE*res,*rooms,*users;
    open_files(&res,&rooms,&users);
    read_Reservation(r,100,res);
    char name[100] = "", id[100] = "", tmp[100];

    printf("Please enter the ID or the name: ");
    gets(tmp);
      strcpy(name,tmp);
      strcpy(id,tmp);
    view_coustmer_details(name, id, r, 100);
    close_files(res,rooms,users);
    return 0;
}
