#if !defined(VERIFY_H)
#define VERIFY_H

#include "structs.h"
#include <stdio.h>

void formatString(char *str);
void trim(char *str);
void remove_spaces(char* str);
int verify_email(char str[]);
int isLeap(int year);
int random_is_present(int num, Reservation r[], int size);
int verify_Check_in_Date(Date current_date, Date check_in_date);
int verify_Reservation(int reservation_id, Reservation r[], int n);
int daysInMonth(int month, int year);
Date addingDays(Date date, int num_nights);
int dateToDays(Date date);
int get_valid_choice(int min, int max);

#endif // VERIFY_H
