#include "structs.h"
#include <stdio.h>
#include "Verify.h"
#include "Readings.h"
#include "Operations.h"
#include <time.h>

void update_Room(Room r[], int n, FILE **room) {    //done
    fclose(*room);
    *room = fopen("Files\\Room.txt", "w+"); // Clear file contents before updating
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
    fclose(*room);
    *room = fopen("Files\\Reservation.txt", "r+"); //reopen the file with the required mode .
    if (!*room) {
        printf("Error opening Reservation file");
        return;
    }
}

void update_room_status(int room_n, int room_count, Room rooms[], FILE **room_file) {   //done
    //int room_number = atoi(room_n)//
    int flag=1;
    for (int i = 0; i < room_count; i++) {
        if (rooms[i].number == room_n) {
            if (strcmp(rooms[i].status, "Available") == 0)
                {
                strcpy(rooms[i].status, "Reserved");
                //printf("THE STATUS UPDATED SUCCSEFULLY\n");
                flag=0;
                }
            else if (strcmp(rooms[i].status, "Reserved") == 0)
                {
                strcpy(rooms[i].status, "Available");
                //printf("THE STATUS UPDATED SUCCSEFULLY\n");
                flag=0;
                }
        }
    }
    if(flag)
    printf("THE ROOM IS NOT FOUND\n");
    update_Room(rooms, room_count, room_file);
}

void update_Reservation(Reservation r[], int n, FILE **reservation) {   //done
    fclose(*reservation); // close the file to change the mode
    *reservation = fopen("Files\\Reservation.txt", "w+"); // Clear file contents before updating it.
    if (!*reservation) {
        printf("Error opening Reservation file");
        return;
    }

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
    fclose(*reservation);
    *reservation = fopen("Files\\Reservation.txt", "r+"); //reopen the file with the required mode .
    if (!*reservation) {
        printf("Error opening Reservation file");
        return;
    }
    read_Reservation(r, n, *reservation);

}

void sort_by_date(Reservation r[], int n, FILE **reservation) { //done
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

int generate_unique_Randoms(Reservation r[], int n) {   //done

    int min = 140000, max = 150000, random;

    // Setting seed for the rand() function
    srand(time(0));

    do {
        random = rand() % (max - min + 1) + min;  // generate a random number and check if it is unique
    } while (random_is_present(random, r, n));

    return random;
}

Room find_room(Room room[], int n, char *category)  //done
{
    for(int i=0; i<n; i++)
    {
        if(strcmp(room[i].category, category)==0 && strcmp(room[i].status, "Available")==0)
            return room[i];
    }
    Room r={0};
    return r;
}

int add_reservation(FILE **reservation, Reservation new_res, Reservation res_arr[], int n, int res_count)    //done
{

    if (new_res.reservation_id == 0)
    {
        return 0;
    }

    res_arr[res_count] = new_res;
    update_Reservation(res_arr, n, &*reservation);

    return 1;
}

void input_reservation(FILE **reservation, FILE **room, Reservation res_arr[], Room room_arr[], int n, int rooms_number, int *res_count)
{
    Reservation new_res;
    CustomerInfo c;
    Date d;
    char date[15], *datetoken, category[15];
    printf("_________________:Reserve a Room:_________________\n");
    printf("Please provide the following details:\n");

    // Repeatedly ask for a valid name
    while (!read_name(&c))
    {
        printf("Invalid name!\nName should only contain alphabet characters. Please try again:\n");
    }

    // Repeatedly ask for a valid National ID
    while (!read_NID(&c))
    {
        printf("Invalid National ID!\nID should only contain digits. Please try again:\n");
    }

    // Repeatedly ask for a valid email
    while (!read_email(&c))
    {
        printf("Invalid Email! Please try again:\n");
    }

    // Repeatedly ask for a valid phone number
    while (!read_phone_number(&c))
    {
        printf("Invalid Phone number!\nMake sure the number doesn't contain spaces. Please try again:\n");
    }

    // Repeatedly ask for a valid date
    int verify_date;
    do
    {
        printf("Check-in Date: ");
        verify_date = read_date(&d);
        if(verify_date == 0 || verify_date == 5)
        {
            printf("Invalid Date!\nMake sure the date follows this format (DD MM YYYY). Please try again:\n");
        }
    } while (verify_date == 0 || verify_date == 5);

    // Repeatedly ask for a valid number of nights
    while (!read_non(&new_res))
    {
        printf("Invalid Number of Nights! Please try again:\n");
    }

    // Repeatedly ask for a valid room category
    int verifyCat;
    do
    {
        verifyCat = read_room_category(category);
        if (verifyCat == 0 || verifyCat == 5)
        {
            printf("Invalid Room category!\nYou can choose a category from (SeaView-LakeView-GardenView). Please try again:\n");
        }
    } while (verifyCat == 0 || verifyCat == 5);

    new_res.check_in_date = d;
    new_res.customer = c;
    strcpy_s(new_res.status, 15, "unconfirmed");

    new_res.room = find_room(room_arr, rooms_number, category);
    if (new_res.room.number == 0)
    {
        printf("Couldn't find a Room!\n");
        return;
    }

    update_room_status(new_res.room.number, rooms_number, room_arr, &*room);

    new_res.reservation_id = generate_unique_Randoms(res_arr, n);

    printf("Reservation is done successfully!\nThe Reservation ID is: %d\n", new_res.reservation_id);
    printf("-------------------Reservation Details------------------------\n");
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
    printf("--------------------------------------------------------------\n");

    if (saveChanges())
    {
        if (!add_reservation(&*reservation, new_res, res_arr, n, *res_count))
        {
            printf("Reservation Failed!\nWould you like to make a new reservation or return to the menu? (Enter '1' for new reservation, '2' for menu):\n");
            int choice;
            scanf("%d", &choice);
            if (choice == 1)
            {
                input_reservation(reservation, room, res_arr, room_arr, n, rooms_number, res_count);
            }
            return;
        }
        *res_count = *res_count + 1;
    }
    else
    {
        printf("Reservation cancelled!\n");
        return;
    }
}

void edit_Reservation(Reservation r[],Room room_arr[], int n, FILE **reservation,FILE **room_file)
{
    //validate id and room num don't forget
    int  res_id = 0, room_number = 0,old_room_num=0, found = 0,i=0; //found flag as indication the resrv was found
    char res_id_str[MAX_STRING_LENGTH],room_number_str[MAX_STRING_LENGTH];
    int is_confirmed = 0;
    char choice[MAX_STRING_LENGTH];
    int j=0;

    // Ask the user to search by reservation ID or room number
    printf("_________________:Reservation Edit:_________________\n");
    printf("Search reservation by:\n");
    printf("1. Reservation ID\n");
    printf("2. Room Number\n");
    printf("----------------------------------------------------\n");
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

            // Edit fields one by one
            printf("\nModify fields (press Enter on keyboard to skip):\n");

            // Modify Name
            //validation is done

            //getchar(); // Clear newline from previous input --> safety check
            char input[MAX_STRING_LENGTH];
            re_enter_name:
            printf("Enter new customer name (current: %s): ", r[i].customer.name);
            fgets(input, MAX_STRING_LENGTH, stdin);
            j=0,flag=1;

            char tempname[MAX_STRING_LENGTH];
            strcpy(tempname,input);
            remove_spaces(tempname);
            temp_n = strlen(tempname);
            for(j;j<temp_n-1;j++) //as last char will be \n
            if((!isalpha(tempname[j])&&temp_n>1)||temp_n<4)
            {
                printf("Invalid name\n");
                 flag =0;
                break;
            }
            if(!flag)
                goto re_enter_name;

            if (strlen(input) > 1) { // Avoid empty input
                input[strcspn(input, "\n")] = '\0';
                // strcspn is for removing \n after getting input by fgets ex: "hello\n\0" --> "hello\0"
                strcpy(r[i].customer.name, input);
                formatString(r[i].customer.name); // modifying name to right punctuation
            }

            // Modify Mobile
            //validation is done
            //tmp string was created to print the phone number without \n
            char tmp_phone_num[MAX_STRING_LENGTH];
            strcpy(tmp_phone_num,r[i].customer.phone_number);
            tmp_phone_num[strcspn(tmp_phone_num, "\n")] = '\0';
            re_enter_phone:
            printf("Enter new mobile current: %s: ", tmp_phone_num);
            fgets(input, MAX_STRING_LENGTH, stdin);
            input[strcspn(input, "\n")] = '\0';
            remove_spaces(input);
            j=0,flag=1;

            temp_n = strlen(input);

            if(input[j]=='+')
                j++;

            for(j;j<temp_n-1;j++) //as last char will be \n
            if((!isdigit(input[j])&&temp_n>1))
            {
                printf("Invalid phone number\n");
                 flag =0;
                break;
            }
            if(!flag)
                goto re_enter_phone;

            if (strlen(input) > 1) {
                strcpy(r[i].customer.phone_number, input);
            }



            // Modify Email
            check_email: //validation is done
            printf("Enter new email (current: %s): ", r[i].customer.email);
            fgets(input, MAX_STRING_LENGTH, stdin);
            remove_spaces(input);
            if (strlen(input) > 1) {
                input[strcspn(input, "\n")] = '\0';
                if(verify_email(input))
                strcpy(r[i].customer.email, input);
                else {printf("invalid email\n"); goto check_email; }
            }

            // Modify Check-in Date
            // validation is done
            rescan_date:
            printf("Enter new check-in date (DD-MM-YYYY, current: %02d-%02d-%d): ",
                   r[i].check_in_date.day, r[i].check_in_date.month, r[i].check_in_date.year);


             if(!(read_date(&r[i].check_in_date)))
               {
                printf("Invalid date\n");
                goto rescan_date;
               }



            // Modify Number of Nights
            // validation is done
            rescan_non:
            printf("Enter new number of nights (current: %d): ", r[i].num_nights);
            fgets(input, MAX_STRING_LENGTH, stdin);
            remove_spaces(input);
            int temp_n = strlen(input);
            flag = 1;

            for(j=0;j<temp_n-1;j++)
                if((!isdigit(input[j])&&temp_n>1)||atoi(input)==0)
                    {

                         flag =0;
                        break;
                    }

            if(!flag){
                    printf("Invalid number\n");
                    goto rescan_non;
                    }

            if (strlen(input) > 1) {
                input[strcspn(input, "\n")] = '\0';
                r[i].num_nights = atoi(input);
            }

             //Modify Room category



            old_room_num = r[i].room.number;

            char category[SHORT_LENGTH];


            if (read_room_category(category)==5)
                break; //leave blank in choosing category



            r[i].room = find_room(room_arr,n,category);



            if(r[i].room.number==0)
                {
                printf("This category is not available\n");

                }

                    break; //exit loop

             }
            }

     if (!found) {
        printf("Reservation not found.\n");
    } else {
        if(saveChanges()){
        // Save updates to file


        update_room_status(old_room_num,n,room_arr,room_file);
        update_room_status(r[i].room.number,n,room_arr,room_file);

        update_Reservation(r, n, reservation);
        printf("\nReservation updated successfully.\n");
                        }

    }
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
    printf("_________________:Reservation Canceling:_________________\n");
    printf("Cancel reservation by:\n");
    printf("1. Reservation ID\n");
    printf("2. Room Number\n");
    printf("---------------------------------------------------------\n");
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

void view_coustmer_details(char name[], char id[], Reservation r[], int n)
{

    int m=strlen(name),i=0;
    formatString(name);
    int flag=0,res_id = atoi(id);
    for (int i = 0; i < n; i++) { // if input is \n
        if(m<1)
        {flag=0;
        break;}
        else if (strcmp(name, r[i].customer.name) == 0 || (r[i].reservation_id == res_id&&r[i].reservation_id!=0)) {
            printf("Name: %s\n", r[i].customer.name);
            printf("Reservation ID: %d\n", r[i].reservation_id);
            printf("National ID: %s\n", r[i].customer.id);
            printf("Email: %s\n", r[i].customer.email);
            printf("Phone Number: %s\n", r[i].customer.phone_number);
            flag =1;
            break;
        }

    }
    if(!flag)
        printf("customer not found");
}

void query(Reservation reservations[], int res_count, Room rooms[], int room_count) {   //done

    printf("_________________:Query:_________________\n");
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
            printf("2. Reserved\n");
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
                strcpy(room_status, "Reserved");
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

int check_in(Reservation res_arr[], int n, FILE **reservation, Room rooms[], int room_count, FILE **room_file)
{
    char input[100];
    int reservation_id;
    Date current_date;

    // Rewind the file pointer to the beginning and read reservations from the file
    //rewind(*reservation);
    //read_Reservation(res_arr, n, *reservation);

    printf("_________________:Check In:_________________\n");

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
                        // Update reservation status
                        strcpy(res_arr[i].status, "confirmed");
                        printf("Reservation status updated to 'Confirmed'.\n");

                        // Update room status to "Reserved"
                        //printf("Triggering update_room_status for room %d\n", res_arr[i].room.number);
                        update_room_status(res_arr[i].room.number, room_count, rooms, room_file);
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
    printf("_________________:Check Out:_________________\n");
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

    if (strcmp(r[i].status, "unconfirmed")==0)
    {
        printf("Reservation is not confirmed!\nPlease check-in first.\n");
        return 1;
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

    int j=0;
    for(j; j<n; j++)
    {
        if(rooms[j].number == room_num)
        {
            break;
        }
    }

    // Calculate the checkout bill based on actual nights stayed
    bill = checkout_bill(r[i].check_in_date, checkout_d, rooms[j].ppn, &nights_stayed);
    if (bill < 0)
    {
        return 3; // Error in bill calculation
    }

    printf("PRICE PER NIGHT: %d\nNUMBER OF NIGHTS STAYED: %d\nTOTAL COST: %d\n",
           rooms[j].ppn, nights_stayed, bill);

    // Update room status and reservation file
    update_room_status(room_num, n, rooms, &*room);
    deleteReservation(room_num, r, n);
    update_Reservation(r, n - 1, reservation);
    printf("Checkout completed for room %d.\n", room_num);

    return 0; // Success
}

void check_room_availability(Room room[], int n) {
    int room_num;
    char input[15];
    printf("_________________:Room Availability:_________________\n");
    // Get the room number from the user
    printf("Enter room number to check availability: ");
    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Error reading input.\n");
        return;
    }

    // Remove trailing newline character, if present
    input[strcspn(input, "\n")] = 0;

    // Validate input: ensure it's entirely numeric
    for (size_t i = 0; i < strlen(input); i++) {
        if (!isdigit(input[i])) {
            printf("Invalid input. Please enter a valid room number.\n");
            return;
        }
    }

    // Convert to integer
    room_num = atoi(input);

    // Check if the room exists and print its status
    for (int i = 0; i < n; i++) {
        if (room[i].number == room_num) {
            printf("Room %d is %s.\n", room_num, room[i].status);
            return;
        }
    }

    // If no room found
    printf("Room %d does not exist.\n", room_num);
}
