
#if !defined(RESERVATION_H)
#define RESERVATION_H

#include "structs.h"
#include <stdio.h>
#include "Verify.h"
#include "Readings.h"
#include "Operations.h"

void update_Room(Room r[], int n, FILE **room);
void update_room_status(int room_n, int room_count, Room rooms[], FILE **room_file);
void update_Reservation(Reservation r[], int n, FILE **reservation);
void sort_by_date(Reservation r[], int n, FILE **reservation);
int generate_unique_Randoms(Reservation r[], int n);
Room find_room(Room room[], int n, char *category);
int add_reservation(FILE **reservation, Reservation new_res, Reservation res_arr[], int n, int res_count);
void input_reservation(FILE **reservation, FILE **room, Reservation res_arr[], Room room_arr[], int n, int rooms_number, int *res_count);
void query(Reservation reservations[], int res_count, Room rooms[], int room_count);
void edit_Reservation(Reservation r[],Room room_arr[], int n, FILE **reservation,FILE **room_file);
void deleteReservation(int room_num, Reservation res[], int n);
void cancel_Reservation(Reservation r[],Room room_arr[], int n, FILE **reservation,FILE **room_file);
void report(Date d,Reservation r[],int number);
void view_coustmer_details(char name[], char id[], Reservation r[], int n);
int check_in(Reservation res_arr[], int n, FILE **reservation, Room rooms[], int room_count, FILE **room_file);
int checkout_bill(Date check_in, Date checkout, int price_per_night, int *nights_stayed);
int check_out(int n, Reservation r[], Room rooms[], FILE **reservation, FILE **room);
void check_room_availability(Room room[], int n);

#endif // RESERVATION_H
