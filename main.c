/*
Name    :Ajay A
Roll No :25021_174
Description : Simple Addressbook program
Functionality :

1.Creare_contact - Create a new contact by entering Name, Mobile number and Email ID
2.Search_contact - Search for a contact using Name,Mobile number and Email ID
3.Edit_contact   - Modify an existing contact's details (Name,Mobile number and Email ID)
4.Delete_contact - Permantly remove a contact from the address book
5.List_contact   - Display all stored contacts in a tabular format 
6.Save_contacts  - Save the current contacts into a file for future use
7.Exit           - Save changes and exit the application safely
*/

#include <stdio.h>
#include "contact.h"
#include <stdio_ext.h>
/* Structure declaration */

//Simple Address Book program with add, search, edit, delete, display and save functionality
int main()
{
    /* Variable and structre defintion */
    int option;
    AddressBook addressbook;
    addressbook.contact_count = 0;

    init_intitalization(&addressbook);

    while (1)
    {
        printf("\n\033[1;36mAddress book menu\033[0m\n"); /* Give a prompt message for a user */
        printf("1.Add contact\n2.Search contact\n3.Edit contact\n4.Delete contact\n5.Display contact\n6.Save contact\n7.Exit\n\n");
        printf("Enter the option : ");
        scanf("%d%*c", &option);
        __fpurge(stdin);//clear input buffering aftr reading

        switch (option) /* Based on choosed option */
        {
            case 1:
            {
                create_contact(&addressbook);
                break;
            }

            case 2:
            {
                search_contacts(&addressbook);
                break;
            }

            case 3:
            {
                edit_contact(&addressbook);
                break;
            }

            case 4:
            {
                delete_contact(&addressbook);
                break;
            }

            case 5:
            {
                printf("List Contacts:");
                list_contacts(&addressbook);
                break;
            }

            case 6:
            {
                printf(" \033[1;32mSuccessfully Saving contacts\033[0m\n");
                save_contacts(&addressbook);
                break;
            }

            case 7:
            {
                printf("INFO : Save and Exit...\n");
                return 0;
            }
            
            default:
                printf("Invalid option \n");
                break;
        }
    }
    return 0;
}
