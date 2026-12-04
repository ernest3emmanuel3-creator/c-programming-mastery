#ifndef CONTACTS_H
#define CONTACTS_H

typedef struct{
    int id;
    char name[50];
    char phone[20];
    char email[50];
}Contact;

int contactExits(int id);
int addContact();
int displayContacts();
int searchContact();
int updateContact();
int deleteContact();

#endif
