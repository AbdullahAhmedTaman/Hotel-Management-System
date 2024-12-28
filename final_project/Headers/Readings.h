
#if !defined(READINGS_H)
#define READINGS_H

#include "structs.h"
#include <stdio.h>
#include "Verify.h"
#include <string.h>
#include <ctype.h>

int read_Reservation(Reservation r[], int n, FILE *Reserve);
int read_name(CustomerInfo *c);
int read_NID(CustomerInfo *c);
int verify_email(char str[]);
int read_email(CustomerInfo *c);
int read_phone_number(CustomerInfo *c);
int read_date(Date *d);
int read_non(Reservation *r);
int read_room_category(char *category);
void read_Rooms(Room r[], int *count, FILE *room);


#endif // READINGS_H
