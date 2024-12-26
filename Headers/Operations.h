#if !defined(OPERATION_H)
#define OPERATION_H

#include "structs.h"
#include <stdio.h>
#include <stdlib.h>

int open_files(FILE **res, FILE **room, FILE **user);
void close_files(FILE *res, FILE *room, FILE *user);
int saveChanges();
void login(FILE *users);
void exit_Program();

#endif // OPERATION_H
