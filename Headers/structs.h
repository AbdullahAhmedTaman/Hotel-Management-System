#ifndef STRUCTS_H
#define STRUCTS_H

#define MAX_STRING_LENGTH 100
#define SHORT_LENGTH 11 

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
    char name[MAX_STRING_LENGTH];
    char email[MAX_STRING_LENGTH];
    char phone_number[MAX_STRING_LENGTH];
    char id[MAX_STRING_LENGTH];
} CustomerInfo;

typedef struct 
{
    unsigned int day;
    unsigned int month;
    unsigned int year;
}Date;


typedef struct {
    CustomerInfo customer;
    Date check_in_date; /* Check-in date in format DD-MM-YYYY */
    int num_nights;                  /* Number of nights */
    Room room;                       /* Room information */
    int reservation_id;              /* Unique reservation ID */
    char status[SHORT_LENGTH];
} Reservation;

#endif