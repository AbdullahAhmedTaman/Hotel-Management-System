#ifndef STRUCTS_H
#define STRUCTS_H

#define MAX_STRING_LENGTH 100
#define DATE_LENGTH 11 /* Format: YYYY-MM-DD */

typedef enum { Available, Reserved } RoomStatus;
typedef enum { SeaView, LakeView, GardenView } RoomCategory;

typedef struct {
    char username[MAX_STRING_LENGTH];
    char password[MAX_STRING_LENGTH];
} User;

typedef struct {
    int number;                /* Unique room number */
    RoomStatus status;         /* Room availability status */
    RoomCategory category;     /* Type of room view */
    int ppn;                   /* Price per night */
} Room;

typedef struct {
    char email[MAX_STRING_LENGTH];
    int phone_number;
    int id;                    /* Unique contact ID */
} ContactInfo;

typedef struct {
    char name[MAX_STRING_LENGTH];
    ContactInfo contact;
} Customer;

typedef struct {
    Customer customer;
    char check_in_date[DATE_LENGTH]; /* Check-in date in format YYYY-MM-DD */
    int num_nights;                  /* Number of nights */
    Room room;                       /* Room information */
    int reservation_id;              /* Unique reservation ID */
} Reservation;

#endif
