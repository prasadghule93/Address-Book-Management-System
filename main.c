#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include"header.h"

int main()
{
    struct addressbook var;
    var.contact_count = 0;
    backup(&var,"contact.csv");

    int choice;
    while(1)
    {
    printf("\n>->->->->->->->->->->->->->->Addressbook<-<-<-<-<-<-<-<-<-<-<-<-<-<-<\n\n");
    printf("[1].Add contact\n[2].Display contact\n[3].search contact\n[4].Edit contact\n[5].Delete contact\n[6].save contact\n[7].exit\n\n");
    
    printf("Enter your choice :");
    scanf("%d",&choice);
    switch(choice)
    {
        case 1:
            create_contact(&var);
            break;
          
        case 2:
            display_contact(&var);
            break;

        case 3:
            search_contact(&var);
            break;
         
        case 4:
            edit_contact(&var);
            break;
         
        case 5:
            delete_contact(&var);
            break;
          
        case 6:
            save_contact(&var);
            break;

         case 7:
            break;

        default :
        {
            printf("You Enter invalid choice..\n");
        }

    }
    if(choice == 7)
    {
        printf("\n>->->->->->->->->->->->->->->->Thank You<-<-<-<-<-<-<-<-<-<-<-<-<-<-<-<\n\n");
        break;
    }   
}
return 0;
}