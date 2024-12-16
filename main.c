#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_STRING_LENGTH 100

typedef struct {
    char username[MAX_STRING_LENGTH];
    char password[MAX_STRING_LENGTH];
} User;


void login()
{

    User admin;

    int login_check=0;  //flag to check if login is successful or not
    printf("______________________Login page______________________\n\n");
    Re_login:

    printf("Enter Username: "); //input of the username
    gets(admin.username);
    printf("Enter Password: "); //input of the password
    gets(admin.password);

    FILE *f = fopen("users.txt", "r");
    if(f==NULL)
    {
        printf("\n\aError unable to open the file \"users.txt\"\n");
        return 0;
    }

    char f_username[MAX_STRING_LENGTH];  // in file username and password
    char f_password[MAX_STRING_LENGTH];



    while(!feof(f))
    {
        fscanf(f,"%s %s",f_username,f_password);
        if( (strcmp(admin.username,f_username) == 0) && (strcmp(admin.password,f_password) == 0) )
        {
            login_check = 1;
            break;
        }

    }
    fclose(f);

    if(login_check==1)
        {
            printf("\nLogined successfully\nWelcome back %s ! \n", admin.username);
        }
    else{
        printf("\nIncorrect username or password Please try again. \n\n");
        goto Re_login;
        }

    printf("______________________________________________________");



}


int main()
{
    login();
    return 0;
}
