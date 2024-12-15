#ifndef STRUCTS_H
#define STRUCTS_H

typedef struct
{
    char username[100];
    char password[100];
}USER;

typedef struct 
{
    int number;
    char status[10];     /* Available-Reserved */
    char category[11];   /* SeaView-LakeView-GardenView */
    int ppn;             /* Price per night */
}ROOM;

typedef struct 
{
    char email[100];
    int number;
    int id;
}CONTACTINFO;

typedef struct 
{
    char name[100];
    CONTACTINFO contact;
}CUSTOMER;

typedef struct 
{
    CUSTOMER customer;
    char cid[100];      /* Check-in date */
    int non;            /* Number of nights */
    ROOM room;          /* Might only use room category */
    int id;             /* Reservation ID */
}RESERVATION;

#endif




