#ifndef CONTACT_H
#define CONTACT_H
//Nested stucture
typedef struct Contact_data
{
    char Name[32];
    char Mobile_number[11];
    char Mail_ID[35];
} Contacts;

typedef struct AddressBook_Data
{
    Contacts contact_details[100];
    int contact_count;
} AddressBook;

/* Function declarations */

//function declaration [contact.c]
void init_intitalization(AddressBook *);
int create_contact(AddressBook *);
void list_contacts(AddressBook *);
int search_contacts(AddressBook *);
int edit_contact(AddressBook *);
int delete_contact(AddressBook *);
int save_contacts(AddressBook *);

//sub function Declaration [contact.c]
int search_name(int,AddressBook *);
int search_mobile_no(AddressBook *);
int search_email_id(AddressBook *);
void print_function(AddressBook *,int,int);
void line_print(void);

//function Delcaration [validtion.c]
char *validation_name(char *);
char *validation_mobile_no(int,char *,AddressBook *);
char *validation_email_id(int,char *,AddressBook *);

#endif // CONTACT_H
       // CONTACT_H