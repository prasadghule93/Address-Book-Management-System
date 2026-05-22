#ifndef HEADER_H
#define HEADER_H

#define MAX 100

struct contact
{
    char name[20];
    char mob[11];
    char mail[30];
};

struct addressbook
{
    struct contact arr[MAX];
    int contact_count;
};

//functions
int valid_name(const char *name);
int valid_mob(const char *mobile, struct addressbook *var);
int valid_mail(const char *mail, struct addressbook *var, int skip_index);

void edit_contact(struct addressbook *var);
void display_contact(struct addressbook *var);
void delete_contact(struct addressbook *var);
void create_contact(struct addressbook *var);
void search_contact(struct addressbook *var);
void save_contact(struct addressbook *var);
void backup(struct addressbook *var, const char *fileName);
#endif