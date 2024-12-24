#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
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

void update_Reservation(Reservation r[], int n, FILE **reservation) {
    *reservation = freopen("Files\\Reservation.txt", "w+", *reservation); // Clear file contents before updating it.

    for (int i = 0; i < n; i++) {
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
        else if(str[i]=='.' && foundAt==1 && str[i+1]!='\0') foundDot=1;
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

int isLeap(int year) {
    return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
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

int random_is_present(int num, Reservation r[], int size) {
    for (int i = 0; i < size; i++) {
        if (r[i].reservation_id == num) {
            return 1;
        }
    }
    return 0;
}

int generate_unique_Randoms(Reservation r[], int n) {
    
    int min = 140000, max = 150000, random;
    
    // Setting seed for the rand() function
    srand(time(0));
  
    do {
        random = rand() % (max - min + 1) + min;  // generate a random number and check if it is unique
    } while (random_is_present(random, r, n));

    return random;
}

Room find_room(Room room[], int n, char *category)
{
    for(int i=0; i<n; i++)
    {
        if(strcmp(room[i].category, category)==0 && strcmp(room[i].status, "Available")==0)
            return room[i];
    }
    Room r={0};
    return r;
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

int add_reservation(FILE **reservation, Reservation new_res)
{
    // Open the file in append mode only if not already open
    if (*reservation == NULL)
    {
        *reservation = fopen("Files\\Reservation.txt", "a+");
        if (*reservation == NULL)
        {
            printf("File Error!\n");
            return 0;
        }
    }

    // Validate the reservation ID
    if (new_res.reservation_id == 0)
    {
        return 0;
    }

    // Write the reservation to the file
    if (fprintf(*reservation, "%d,%d,%s,%s,%s,%d,%02d-%02d-%d,%s,%s\n",
                new_res.reservation_id, new_res.room.number, new_res.status,
                new_res.customer.name, new_res.customer.id, new_res.num_nights,
                new_res.check_in_date.day, new_res.check_in_date.month,
                new_res.check_in_date.year, new_res.customer.email,
                new_res.customer.phone_number) < 0)
    {
        printf("Failed to write reservation to the file.\n");
        return 0;
    }

    // Ensure the data is flushed to the file
    fflush(*reservation);

    return 1;
}

void input_reservation(FILE **reservation, FILE **room, Reservation res_arr[], Room room_arr[], int n, int rooms_number)
{
    Reservation new_res; CustomerInfo c; Date d;
    char date[15], *datetoken, category[15];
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

    printf("check-in Date: ");
    int verifyDate = read_date(&d);
    if(verifyDate==0 || verifyDate==5)
    {
        printf("Invalid Date!\nMake sure the date follows this format (DD MM YYYY)");
        return;  // change it to ask the user if he wants to try again!!!
    }
    if(!read_non(&new_res))
    {
        printf("Invalid Number of Nights!\n");
        return;  // change it to ask the user if he wants to try again!!!
    }
    int verifyCat = read_room_category(category);
    if(verifyCat==0 || verifyCat==5)
    {
        printf("Invalid Room category!\nYou can choose a category from (SeaView-LakeView-GardenView)");
        return;  // change it to ask the user if he wants to try again!!!
    }
    
    new_res.check_in_date = d;
    new_res.customer = c;
    strcpy_s(new_res.status, 15, "unconfirmed");

    new_res.room = find_room(room_arr, n, category);
    if(new_res.room.number==0)
    {
        printf("Coudn't find a Room!");
        return;
    }

    update_room_status(new_res.room.number, rooms_number, room_arr, &*room);

    new_res.reservation_id = generate_unique_Randoms(res_arr, n);

    printf("Reservation is done succesfully!\nThe Reservation ID is: %d\n", new_res.reservation_id);
    printf("--------------------------------------------------\n");
    printf("Reservation ID: %d\n", new_res.reservation_id);
    printf("Room number: %d\n", new_res.room.number);
    printf("Reservation status: %s\n", new_res.status);
    printf("Customer name: %s\n", new_res.customer.name);
    printf("Customer ID: %s\n", new_res.customer.id);
    printf("Number of nights: %d\n", new_res.num_nights);
    printf("Check-in date: %02d-%02d-%d\n",
            new_res.check_in_date.day, new_res.check_in_date.month,
            new_res.check_in_date.year);
    printf("Email: %s\n", new_res.customer.email);
    printf("Phone number: %s\n", new_res.customer.phone_number);
    printf("--------------------------------------------------\n");

    if(saveChanges())
    {
        if(!add_reservation(&*reservation, new_res))
        {
            printf("Reservation Failed!");
            return;  // yous should ask the user wether to make a new reservation or back to menu
        }
    }
    else
    {
        printf("Reservation cancelled!");
        return;
    }
}

void query(Reservation reservations[], int res_count, Room rooms[], int room_count) {
    char choice_str[10]; // Buffer for choice input
    int choice; 
    CustomerInfo c = {0};

    printf("Select query type:\n");
    printf("1. Search by customer name\n");
    printf("2. Search by room number\n");
    printf("3. Search by room status\n");
    printf("Enter your choice: ");
    fgets(choice_str, sizeof(choice_str), stdin); // Read input as string
    choice = atoi(choice_str); // Convert string to integer

    switch (choice) {
        case 1: {
            char search_name[100];
            if (!read_name(&c)) {
                printf("Invalid Name!\n");
                break;
            } else {
                strcpy(search_name, c.name);

                int found = 0;
                for (int i = 0; i < res_count; i++) {
                    if (strcmp(reservations[i].customer.name, search_name) == 0) {
                        found = 1;
                        printf("Reservation Details:\n");
                        printf("Reservation ID: %d\n", reservations[i].reservation_id);
                        printf("Room Number: %d\n", reservations[i].room.number);
                        printf("Status: %s\n", reservations[i].status);
                        printf("Customer Name: %s\n", reservations[i].customer.name);
                        printf("Customer ID: %s\n", reservations[i].customer.id);
                        printf("Email: %s\n", reservations[i].customer.email);
                        printf("Phone Number: %s\n", reservations[i].customer.phone_number);
                        printf("Number of Nights: %d\n", reservations[i].num_nights);
                        printf("Check-in Date: %02d-%02d-%04d\n\n", 
                               reservations[i].check_in_date.day, 
                               reservations[i].check_in_date.month, 
                               reservations[i].check_in_date.year);
                    }
                }
                if (!found) {
                    printf("No reservations found for customer name: %s\n", search_name);
                }
                break;
            }
        }
        case 2: {
            char room_number_str[10];
            int room_number;
            printf("Enter room number: ");
            fgets(room_number_str, sizeof(room_number_str), stdin);
            room_number = atoi(room_number_str);

            int found = 0;
            for (int i = 0; i < res_count; i++) {
                if (reservations[i].room.number == room_number) {
                    found = 1;
                    printf("Room Details:\n");
                    printf("Room Number: %d\n", reservations[i].room.number);
                    printf("Status: %s\n", reservations[i].status);
                    printf("Assigned Guest: %s\n", reservations[i].customer.name);
                    printf("Guest ID: %s\n", reservations[i].customer.id);
                    printf("Email: %s\n", reservations[i].customer.email);
                    printf("Phone Number: %s\n", reservations[i].customer.phone_number);
                    break;
                }
            }
            if (!found) {
                printf("No reservations found for room number: %d\n", room_number);
            }
            break;
        }
        case 3: {
            char status_choice_str[10];
            int status_choice;
            printf("Enter room status:\n");
            printf("1. Available\n");
            printf("2. Occupied\n");
            printf("Enter your choice: ");
            fgets(status_choice_str, sizeof(status_choice_str), stdin);
            status_choice = atoi(status_choice_str);

            // Validate user input
            if (status_choice != 1 && status_choice != 2) {
                printf("Invalid choice. Please enter 1 for Available or 2 for Occupied.\n");
                break;
            }

            // Map choice to status
            char room_status[20];
            if (status_choice == 1) {
                strcpy(room_status, "Available");
            } else if (status_choice == 2) {
                strcpy(room_status, "Occupied");
            }

            int found = 0;
            printf("Rooms with status '%s':\n", room_status);
            for (int i = 0; i < room_count; i++) {
                if (strcmp(rooms[i].status, room_status) == 0) {
                    found = 1;
                    printf("Room Number: %d (%s)\n", rooms[i].number, rooms[i].category);
                }
            }
            if (!found) {
                printf("No rooms found with status: %s\n", room_status);
            }
            break;
        }
        default:
            printf("Invalid choice.\n");
            break;
    }
}


int main() {
    FILE *reservation = NULL, *room = NULL, *users = NULL;

    // Open files
    if (!open_files(&reservation, &room, &users)) return 0; // Exit on failure

    int n=100, room_num=0, reservation_count=0;
    Reservation res_arr[n] = {0}; // Initialize array
    Room room_arr[n] = {0};

    // Read reservations from file
    reservation_count= read_Reservation(res_arr, n, reservation);
    read_Rooms(room_arr, &room_num, room);
    
    // Sort reservations by date
    sort_by_date(res_arr, n, &reservation);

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
    query(res_arr, n, room_arr, n);
    //input_reservation(&reservation, &room, res_arr, room_arr, n, room_num);
    close_files(reservation, room, users);
    return 0;
}
