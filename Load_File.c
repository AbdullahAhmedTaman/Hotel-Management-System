#include <stdio.h>
#include <stdlib.h>
#include "Headers/struct.h"
#include <string.h>
#include <ctype.h>

void read_Res(Reservation r[],int n)
{
    char string_line[n][200];
    FILE* Reserve= fopen("Reservation","r");
    int i=0;
    int k;
    while(!feof(Reserve))
    {
        fgets(string_line[i],200,Reserve);
        i++;
    }
    char* token;
    char arr[200];
    for(int j=0; j<n; j++)
    {
        strcpy(arr,string_line[i][200]);
        token = strtok(arr, ",");
        k=0;
        while (token != NULL)
        {
            token=strtok(NULL, ",");
            if(k==0)
                r[i].reservation_id=atoi(token);
            else if(k==1)
                r[i].room.number=atoi(token);
            else if(k==2)
                strcpy(r[i].status,token);
            else if(k==3)
                strcpy(r[i].customer.name,token);
            else if(k==4)
                r[i].customer.id=atoi(token);
            else if(k==5)
                r[i].num_nights=atoi(token);
            //else if(k==6) do not forget the date
            else if(k==7)
                strcpy(r[i].customer.email,token);
            else if(k==8)
                r[i].customer.phone_number=atoi(token);
            k++;
        }
    }

}
int main()
{
    Reservation res_arr[100];
}
