#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "header.h"

// functions

// check name is valid or not
int valid_name(const char *name)
{
    for (int i = 0; name[i] != '\0'; i++) // check name from 0 index to null char
    {
        if (!isalpha(name[i]) && name[i] != ' ') // if name is not alphabet then return 0;
        {
            return 0;
        }
    }
    return 1; // if name is valid then return 1
}

// check mobile is valid or not
int valid_mob(const char *mobile, struct addressbook *var)
{
    int len = strlen(mobile); // usng strlen() function we calculate length of string

    if (len != 10) // if length of mob. is not 10 then it return 0
        return 0;

    // check mobile no. is digits or not
    for (int i = 0; i < len; i++)
    {
        if (!isdigit(mobile[i])) // if mob. is not digit then this returns 0;
            return 0;
    }

    // check mobile no is already link to any contact or not
    for (int i = 0; i < var->contact_count; i++)
    {
        if (strcmp(var->arr[i].mob, mobile) == 0) // if new mob no. is same to previous one then it return true
        {
            printf("MobileNo already registered..\n"); // if mobile no. already exist then print msg. and return 0;
            return 0;
        }
    }
    return 1; // return 1 when mobile no.is correct
}

// check mail is valid or not
int valid_mail(const char *mail, struct addressbook *var, int skip_index)
{
    const char *at = strchr(mail, '@');   // first occurance of character
    const char *dot = strrchr(mail, '.'); // lst occurance of character

    if (!at || !dot || at >= dot || at == mail || strchr(mail, ' '))
        return 0;

    if (strlen(at + 1) < 3 || (dot - at) < 2) //(before @ min 3 chars || between @ and . req min 1 char)
        return 0;

    for (int i = 0; i < var->contact_count; i++)
    {
        if (i == skip_index) // it skip the current index when we are editing mail
            continue;

        if (strcmp(var->arr[i].mail, mail) == 0) // compare new with old mail
        {
            printf("Mail already registered..\n\n"); // if found returns 0
            return 0;
        }
    }
    return 1;
}

// create new contact
void create_contact(struct addressbook *var)
{
    while (1)
    {
        printf("\nEnter Name : ");
        scanf(" %[^\n]", var->arr[var->contact_count].name); // take name ip from user

        if (valid_name(var->arr[var->contact_count].name))   // calling function valid name
        {
            break; // if the condition is true (name is valid)-> break
        }
        else
        {
            printf("InValid Name..\n ");
        }
    }

    while (1)
    {
        printf("Enter MobileNumber : "); // mobile ip from user
        scanf(" %[^\n]", var->arr[var->contact_count].mob);

        if (valid_mob(var->arr[var->contact_count].mob, var)) // using valid mob function validate mail is correct or not
            break;
        else
            printf("\nInvalid MobileNumber..\n");
    }

    while (1)
    {
        printf("Enter Mail : ");
        scanf(" %[^\n]", var->arr[var->contact_count].mail);

        if (valid_mail(var->arr[var->contact_count].mail, var, -1)) // check mail is valid or not
            break;
        else
            printf("\nInvalid Mail..\n");
    }
    var->contact_count++; // increase count by 1
    printf("\nContact Added Successfully..\n\n");
}

// display contacts
void display_contact(struct addressbook *var)
{
    if (var->contact_count == 0)
    {
        printf("No Contacts to display..\n\n");
        return;
    }
    printf("\n");
    printf("---------------------------------------------------------------------\n");
    printf("%-15s %-15s %-30s\n", "Name", "MobileNo", "Mail");
    printf("---------------------------------------------------------------------\n");
    for (int i = 0; i < var->contact_count; i++)
    {
        printf("Contact Index : %d\n", i + 1);

        printf("%-15s %-15s %-30s\n\n", var->arr[i].name, var->arr[i].mob, var->arr[i].mail);
    }
    printf("---------------------------------------------------------------------\n");
}

// search contacts
void search_contact(struct addressbook *var)
{
    int ch;

    printf("which way you want to search : \n");
    printf("[1].Name  \n");
    printf("[2].MobileNo  \n");
    printf("[3].Mail  \n");
    printf("[4].Exit \n");

    while (1)
    {
        printf("Enter your choice : ");
        scanf(" %d", &ch);
        printf("\n");

        if (ch < 1 || ch > 4)
        {
            printf("Invalid Choice..\n");
        }
        else
        {
            break;
        }
    }
    switch (ch)
    {
    case 1:
    {
        char search_name[50];
        printf("Enter Name : ");
        scanf(" %[^\n]", search_name);

        int found = 0;
        for (int i = 0; i < var->contact_count; i++)
        {
            if (strcmp(var->arr[i].name, search_name) == 0) // check name is matching with stored contacts or not
            {
                printf("Contact Found..\n");
                printf("---------------------------------------------------------------------\n");
                printf("%-15s  %-15s  %-30s \n", "Name", "MobileNo", "Mail");
                printf("---------------------------------------------------------------------\n");
                printf("%-15s  %-15s  %-30s \n", var->arr[i].name, var->arr[i].mob, var->arr[i].mail);
                printf("---------------------------------------------------------------------\n");
                found = 1;
            }
        }
        if (!found)
        {
            printf("Contact Not Found..\n");
        }
        return;
    }

    case 2:
    {
        char search_mob[11];
        printf("Enter MobileNumber : ");
        scanf(" %[^\n]", search_mob);

        int found = 0;
        for (int i = 0; i < var->contact_count; i++)
        {
            if (strcmp(var->arr[i].mob, search_mob) == 0) // check mobile is matching with stored contacts or not
            {
                printf("Contact Found..\n");
                printf("---------------------------------------------------------------------\n");
                printf("%-15s  %-15s  %-30s \n", "Name", "MobileNo", "Mail");
                printf("---------------------------------------------------------------------\n");
                printf("%-15s  %-15s  %-30s \n", var->arr[i].name, var->arr[i].mob, var->arr[i].mail);
                printf("---------------------------------------------------------------------\n");
                found = 1;
            }
        }
        if (!found)
        {
            printf("Contact Not Found..\n");
        }
        return;
    }

    case 3:
    {
        char search_mail[30];
        printf("Enter Mail : ");
        scanf(" %[^\n]", search_mail);

        int found = 0;
        for (int i = 0; i < var->contact_count; i++)
        {
            if (strcmp(var->arr[i].mail, search_mail) == 0) // check mail is matching with stored contacts or not
            {
                printf("Contact Found..\n");
                printf("---------------------------------------------------------------------\n");
                printf("%-15s  %-15s  %-30s \n", "Name", "MobileNo", "Mail");
                printf("---------------------------------------------------------------------\n");
                printf("%-15s  %-15s  %-30s \n", var->arr[i].name, var->arr[i].mob, var->arr[i].mail);
                printf("---------------------------------------------------------------------\n");
                found = 1;
            }
        }
        if (!found)
        {
            printf("Contact Not Found..\n");
        }
        return;
    }

    case 4:
    {
        return;
    }
    }
    return;
}

// edit contact
void edit_contact(struct addressbook *var)
{
    char newname[20];
    char newmob[11];
    char newmail[30];
    int choice;
    int index;

    while (1)
    {
        printf("Enter contact Index that you want to edit (1 to %d): ", var->contact_count);
        scanf("%d", &index);
        if (index < 1 || index > var->contact_count)
        {
            printf("Invalid Contact Index..\n");
        }
        else
        {
            index--;
            break;
        }
    }

    printf("What you want to edit\n");
    printf("[1].Name  \n");
    printf("[2].MobileNo  \n");
    printf("[3].Mail  \n");
    printf("[4].Exit \n");

    while (1)
    {
        printf("Enter Your choice : ");
        scanf("%d", &choice);

        if (choice < 1 || choice > 4) // check choice is valid or not
        {
            printf("Invalid Choice..\n");
        }
        else
        {
            break;
        }
    }

    switch (choice)
    {
    case 1:
    {
        while (1)
        {
            printf("Enter New name : ");
            scanf(" %[^\n]", newname); // take New Name ip from user
            if (valid_name(newname))   // check name is valid or not using fun
            {
                strcpy(var->arr[index].name, newname); // copy new name to the specific index
                break;
            }
            else
            {
                printf("Invalid Name..\n");
            }
        }
        return;
    }

    case 2:
    {
        while (1)
        {
            printf("Enter New MobileNo : ");
            scanf(" %[^\n]", newmob);
            if (valid_mob(newmob, var)) // check mobile is valid or it is already present in contacts or not
            {
                strcpy(var->arr[index].mob, newmob); // copy new mobile to the specific index
                break;
            }
            else
            {
                printf("Invalid MobileNo..\n");
            }
        }
        return;
    }

    case 3:
    {
        while (1)
        {
            printf("Enter New Mail : ");
            scanf(" %[^\n]", newmail);
            if (valid_mail(newmail, var, index)) // check mail is valid or it is already present in contacts or not
            {
                strcpy(var->arr[index].mail, newmail); // copy new mail to the specific index
                break;
            }
            else
            {
                printf("Invalid mail..\n");
            }
        }
        return;
    }
    case 4:
    {
        return;
    }
    }
}

// delete contacts
void delete_contact(struct addressbook *var)
{
    if (var->contact_count == 0)
    {
        printf("No contacts found\n");
        return;
    }
    int index;

    printf("Enter contact index number that you want to delete : ");
    scanf("%d", &index);

    if (index > var->contact_count || index < 1)
    {
        printf("contacts Not found..\n");
        return;
    }
    index--;

    for (int i = index; i < var->contact_count - 1; i++)
    {
        var->arr[i] = var->arr[i + 1]; // copy next contact with previous one
    }

    var->contact_count--; // contact_count reduce by 1
    printf("Contact Deleted Successfully..\n\n");
    return;
}

// save contacts
void save_contact(struct addressbook *var)
{
    FILE *fp;          // file pointer
    fp = fopen("contact.csv", "w"); // open file in write mode

    if (fp == NULL)
    {
        perror("ERROR : ");
        return;
    }
    for (int i = 0; i < var->contact_count; i++)
    {
        fprintf(fp, "%s,%s,%s\n", var->arr[i].name, var->arr[i].mob, var->arr[i].mail);
    }
    fclose(fp);
    printf("File Saved Successfully..\n\n");
    return;
}

// restore data
void backup(struct addressbook *var, const char *fileName)
{
    FILE *fp = fopen(fileName, "r");
    if (fp == NULL)
    {
        printf("Error: contacts not found..\n");
        return;
    }

    int count = 0;
    while (fscanf(fp, "%[^,],%[^,],%[^\n]\n", var->arr[count].name, var->arr[count].mob, var->arr[count].mail) == 3)
    {
        count++;
    }

    var->contact_count = count;
    printf("\nData Restored Successfully..\n");
    fclose(fp);
}