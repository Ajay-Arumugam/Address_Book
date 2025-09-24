#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <stdio_ext.h>
#include "contact.h"

int arr[10]={0};  //array to store multiple search results
int count=0;      //count of cantacts

/* Function definitions */
void init_intitalization(AddressBook *addressbook)
{
    FILE *fptr;

    fptr=fopen("project.txt","r");

    if(fptr==NULL)// file not fonud
    {
        printf("Error:No saved data found. Cannot open the source file\n");
        addressbook->contact_count=0;
    }
    else
    {
        fscanf(fptr,"#%d\n",&addressbook->contact_count);

        for(int i=0;i<addressbook->contact_count;i++)
        {
            fscanf(fptr,"%[^,], %[^,], %[^\n]\n",
            addressbook->contact_details[i].Name,
            addressbook->contact_details[i].Mobile_number,
            addressbook->contact_details[i].Mail_ID);
        }
        fclose(fptr);
    }
}
// Function to create a contact
int create_contact(AddressBook *addressbook)
{   
    char option;
    char name[32];
    char mobile_no[11];
    char email_id[35];
    while(1)
    {
        //validate and store name
        strcpy(addressbook->contact_details[addressbook->contact_count].Name,
        validation_name(name));

        //validate and store moblie number
        strcpy(addressbook->contact_details[addressbook->contact_count].Mobile_number,
        validation_mobile_no(1,mobile_no,addressbook));

        //validate and store email id
        strcpy(addressbook->contact_details[addressbook->contact_count].Mail_ID,
        validation_email_id(1,email_id,addressbook));

        addressbook->contact_count++;
        printf("\033[1;32mSuccessfully Created Contact\033[0m\n");
        printf("\n");

        printf("\033[1;33mNext Contact Create(y \\ n): \033[0m");
        scanf("%c%*c",&option);
        __fpurge(stdin);//clear input buffer
        
        if(option =='y') //continue adding contacts
        {
            continue;
        }
        else
        {
            break;
        }
    }
}
//Function for list a contact
void list_contacts(AddressBook *addressbook)
{
    printf("\n");
    printf("Total Contact:%d\n",addressbook->contact_count);
    line_print();
    printf("\033[1;36m%-8s %-25s %-15s %-35s\n\033[0m", "S.No", "Name", "Mobile_no", "Email_ID");
    line_print();

   for(int i=0;i<addressbook->contact_count;i++)
   {
        printf("%-8d %-25s %-15s %-35s",i+1,
        addressbook->contact_details[i].Name,
        addressbook->contact_details[i].Mobile_number,
        addressbook->contact_details[i].Mail_ID);
        printf("\n");
   }
   line_print();
}
//Function for searching a contact(by name ,mobile or email id)
int search_contacts(AddressBook *addressbook)
{
    int option,i;
    while(1)
    {
        printf("\n");
        printf("\033[1;36mSearch Contact menu : \033[0m\n1.Name \n2.Mobile number\n3.Mail ID\n4. Exit\n\nEnter the option : ");
        scanf("%d%*c",&option);
        __fpurge(stdin);
            switch(option)
            {
                case 1://search by name
                i=search_name(0,addressbook);
                if(i>=0)
                {
                    line_print();
                    printf("\033[1;36m%-8s %-25s %-15s %-35s\n\033[0m", "S.No", "Name", "Mobile_no", "Email_ID");
                    line_print();
                    print_function(addressbook,i,1);
                    line_print();
                }
                break;

                case 2://search by mmobile number
                {
                    i=search_mobile_no(addressbook);
                    if(i>=0)
                    {
                        line_print();
                        printf("\033[1;36m%-8s %-25s %-15s %-35s\n\033[0m", "S.No", "Name", "Mobile_no", "Email_ID");
                        line_print();
                        print_function(addressbook,i,1);
                        line_print();
                    }
                }
                break;

                case 3://search by email id
                {
                    i=search_email_id(addressbook);
                    if(i>=0)
                    {
                        line_print();
                        printf("\033[1;36m%-8s %-25s %-15s %-35s\n\033[0m", "S.No", "Name", "Mobile_no", "Email_ID");
                        line_print();
                        print_function(addressbook,i,1);
                        line_print();
                    }
                }
                break;

                case 4://exit search
                {
                    return 0;
                }
                break; 

                default:
                printf("\033[1;31mInvalid Option \033[0m\n");
                __fpurge(stdin);
                break;   
            }
    }
    return 0;
}
//Function to editing a contact
int edit_contact(AddressBook *addressbook)
{
    int option,i;
    char yn;
    printf("\n");
    printf("\033[1;36mSearch Contact menu : \033[0m\n1.Name \n2.Mobile number\n3.Mail ID\n\nEnter the option : ");
    scanf("%d%*c",&option);
    __fpurge(stdin);
    switch(option)
    {
        case 1:
        {
            i=search_name(1,addressbook);
            if(i>=0)
            {
                line_print();
                printf("\033[1;36m%-8s %-25s %-15s %-35s\n\033[0m", "S.No", "Name", "Mobile_no", "Email_ID");
                line_print();
                print_function(addressbook,i,1);
                line_print();
            }
        }
        break;

        case 2:
        {
            i=search_mobile_no(addressbook);
            if(i>=0)
            {
                line_print();
                printf("\033[1;36m%-8s %-25s %-15s %-35s\n\033[0m", "S.No", "Name", "Mobile_no", "Email_ID");
                line_print();
                print_function(addressbook,i,1);
                line_print();
            }
        }
        break;

        case 3:
        {
            i=search_email_id(addressbook);
            if(i>=0)
            {
                line_print();
                printf("\033[1;36m%-8s %-25s %-15s %-35s\n\033[0m", "S.No", "Name", "Mobile_no", "Email_ID");
                line_print();
                print_function(addressbook,i,1);
                line_print();
            }
        }
        break;
 
        default:
        printf("\033[1;31mInvalid Option \033[0m\n");
        __fpurge(stdin);
        break;   
    }
    while(1)
    {
        printf("\n");
        printf("\033[1;36mEdit Contact menu : \033[0m\n1.Name \n2.Mobile number\n3.Mail ID\n4.Edit All Contect\n5.Exit\n\nEnter the option : ");
        scanf("%d%*c",&option);
        __fpurge(stdin);
        switch(option)
        {
            case 1://edit by name           
            {
                printf("\n");
                printf("\033[1;33mDo you wanted Edit name(y \\ n): \033[0m");
                
                scanf("%c%*c",&yn);
                 __fpurge(stdin);
                if(yn=='y')
                {
                    char new_name[32];
                    validation_name(new_name);

                    strcpy(addressbook->contact_details[i].Name,new_name); 

                    printf("\n");
                    printf("\033[1;32mSuccessfully Edited!\033[0m\n");
                }
                else if(yn=='n')
                {
                    break;
                }
                else
                {
                    printf("\033[1;31mInvalid Option \033[0m\n");
                }
            }
            break;

            case 2://edit by mobile no
            {
                printf("\n");            
                printf("\033[1;33mDo you wanted Edit mobile_no(y \\ n): \033[0m");
        
                scanf("%c%*c",&yn);
                 __fpurge(stdin);
                if(yn=='y')
                {
                    char new_mobile_no[11];
                    validation_mobile_no(1,new_mobile_no,addressbook);

                    strcpy(addressbook->contact_details[i].Mobile_number,new_mobile_no); 

                    printf("\033[1;32mSuccessfully Edited!\033[0m\n");
                }
                 else if(yn=='n')
                {
                    break;
                }
                else
                {
                    printf("\033[1;31mInvalid Option \033[0m\n");
                }
            }
            break;

            case 3://edit by email id
            {
                printf("\n");
                printf("\033[1;33mDo you wanted Edit email_id(y \\ n): \033[0m");
        
                scanf("%c%*c",&yn);
                 __fpurge(stdin);
                if(yn=='y')
                {
                    char new_email_id[32];
                    validation_email_id(1,new_email_id,addressbook);

                    strcpy(addressbook->contact_details[i].Mail_ID,new_email_id); 

                    printf("\033[1;32mSuccessfully Edited!\033[0m\n");
                }
                 else if(yn=='n')
                {
                    break;
                }
                else
                {
                    printf("\033[1;31mInvalid option \033[0m\n");
                }
            }
            break; 

            case 4://edit by contact
            {
                printf("\n");
                printf("\033[1;33mDo you wanted Edit contact(y \\ n): \033[0m");

                scanf("%c%*c",&yn);
                 __fpurge(stdin);
                if(yn=='y')
                {
                    char new_name[32];
                    validation_name(new_name);

                    char new_mobile_no[11];
                    validation_mobile_no(1,new_mobile_no,addressbook);

                    char new_email_id[20];
                    validation_email_id(1,new_email_id,addressbook);

                    strcpy(addressbook->contact_details[i].Name,new_name); 
                    strcpy(addressbook->contact_details[i].Mobile_number,new_mobile_no);
                    strcpy(addressbook->contact_details[i].Mail_ID,new_email_id);

                    printf("\033[1;32mSuccessfully Edited!\033[0m\n");
                }
                 else if(yn=='n')
                {
                    break;
                }
                else
                {
                    printf("\033[1;31mInvalid Option \033[0m\n");
                }
            }
            break;

            case 5://exit edit
            return 0;
            break;

            default:
            printf("\033[1;31mInvalid Option\033[0m \n");
             __fpurge(stdin);
            break;   
        }
    }
        return 0;
}
//function to delete contact
int delete_contact(AddressBook *addressbook)
{
    int option,i;
    char yn;
    //shift conatacts up after deletion
    while(1)
    {
    printf("\033[1;36mDelete Contact menu :\033[0m\n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\n\nEnter the option : ");
    scanf("%d%*c",&option);
    __fpurge(stdin);
        switch(option)
        {
            case 1:
            i=search_name(1,addressbook);
            if(i>=0)
            {
                line_print();
                printf("\033[1;36m%-8s %-25s %-15s %-35s\n\033[0m", "S.No", "Name", "Mobile_no", "Email_ID");
                line_print();
                print_function(addressbook,i,1);
                line_print();

                printf("\n");
                printf("\033[1;33mdo you wanted deleted this contact (y \\ n): \033[0m");
                
                scanf("%c%*c",&yn);
                if(yn=='y')
                {
                    for(int j=0;j<addressbook->contact_count;j++)
                    {
                        addressbook->contact_details[i]=addressbook->contact_details[i+1];
                    }
                    printf("\033[1;32mSuccessfully Deleted!\033[0m\n");
                    addressbook->contact_count--;
                }
                 else if(yn=='n')
                {
                    break;
                }
                else
                {
                    printf("\033[1;31mInvalid Option \033[0m\n");
                }
            }
            break;

            case 2:
            i=search_mobile_no(addressbook);
            if(i>=0)
            {
                line_print();
                printf("\033[1;36m%-8s %-25s %-15s %-35s\n\033[0m", "S.No", "Name", "Mobile_no", "Email_ID");
                line_print();
                print_function(addressbook,i,1);
                line_print();

                printf("\n");
                printf("\033[1;33mDo you wanted deleted this contact (y \\ n): \033[0m");
            
                scanf("%c%*c",&yn);
                 __fpurge(stdin);
                if(yn=='y')
                {
                    for(int j=0;j<addressbook->contact_count;j++)
                    {
                        addressbook->contact_details[i]=addressbook->contact_details[i+1];
                    }
                    printf("\033[1;32mSuccessfully Deleted!\033[0m\n");
                    addressbook->contact_count--;
                }
                 else if(yn=='n')
                {
                    break;
                }
                else
                {
                    printf("\033[1;31mInvalid Option \033[0m\n");
                }
            }
            break;

            case 3:
            i=search_email_id(addressbook);
            if(i>=0)
            {
                line_print();
                printf("\033[1;36m%-8s %-25s %-15s %-35s\n\033[0m", "S.No", "Name", "Mobile_no", "Email_ID");
                line_print();
                print_function(addressbook,i,1);
                line_print();

                printf("\n");
                printf("\033[1;33mDo you wanted deleted this contact (y \\ n): \033[0m");
                
                scanf("%c%*c",&yn);
                 __fpurge(stdin);
                if(yn=='y')
                {
                    for(int j=0;j<addressbook->contact_count;j++)
                    {
                        addressbook->contact_details[i]=addressbook->contact_details[i+1];
                    }
                    printf("\033[1;32mSuccessfully Deleted!\033[0m\n");
                    addressbook->contact_count--;
                }
                 else if(yn=='n')
                {
                    break;
                }
                else
                {
                    printf("\033[1;31mInvalid Option \033[0m\n");
                }
            }
            break;

            case 4:
            return 0;
            break;

            default:
            printf("\033[1;31mInvalid Option \033[0m\n");
             __fpurge(stdin);
            break;   
        }
    }
    return 0;
}
//function to saving a contact
int save_contacts(AddressBook *addressbook)
{
     FILE *fptr;

    fptr=fopen("project.txt","w");
    fprintf(fptr,"#%d\n",addressbook->contact_count);

    for(int i=0;i<addressbook->contact_count;i++)
    {
        fprintf(fptr,"%s, %s, %s\n",
        addressbook->contact_details[i].Name,
        addressbook->contact_details[i].Mobile_number,
        addressbook->contact_details[i].Mail_ID);
    }
    fclose(fptr);
    return 0;
}
//function to search by name
int search_name(int address,AddressBook *addressbook)
{
    while(1)
    {
        char name[20],yn;
        int i,ret;
        validation_name(name);

        for(i=0;i<addressbook->contact_count;i++)
        {
            ret=strcmp(name,addressbook->contact_details[i].Name);
            if(!ret) 
                break;
        }
        if(ret)
        {
            printf("\033[1;31mName is not found!\033[0m \nTry Again? (y \\ n)");
            scanf("%c%*c",&yn);
             __fpurge(stdin);
            if(yn=='y')
            {  
                continue;
            }
            else
            {
                return -1;
            }
        }
        count=0;
        for(int j=0;j<addressbook->contact_count;j++)
        {
            if(strcmp(addressbook->contact_details[j].Name,name)==0)
            {
                arr[count]=j;
                count++;
            }
        }
        if(count>1)
        {
                line_print();
                printf("\033[1;36m%-8s %-25s %-15s %-35s\n\033[0m", "S.No", "Name", "Mobile_no", "Email_ID");
                line_print();
            for(int k=0;k<count;k++)
            {
                print_function(addressbook,arr[k],k+1);
            }
            line_print();
        }
            while(1)
            {
                if(address)
                {
                    int option;
                    printf("\033[1;33mWhich contact you choose!\033[0m\nEnter the option:");  
                    scanf("%d%*c",&option);
                    __fpurge(stdin);
                    if(option<=count)
                    {
                        return arr[option-1];
                    }
                    else
                    {
                        printf("\033[1;31mInvalid Option\033[0m\n\n");
                        continue;
                    }
                }
            }
            if(!address)
            {
                return -1;
            }
        }
        if(count==1)
        {
            return arr[0];
        }
}
//function to search by mobile number
int search_mobile_no(AddressBook *addressbook)
{
    while(1)
    {
        char mobile_no[11],yn;
        int i,ret;
        validation_mobile_no(0,mobile_no,addressbook);

        for(i=0;i<addressbook->contact_count;i++)
        {
            ret=strcmp(mobile_no,addressbook->contact_details[i].Mobile_number);
            if(!ret) 
                break;
        }
        if(ret)
        {
            printf("\033[1;31mMobile_number is not found!\033[0m \nTry again? (y \\ n)");
            scanf("%c%*c",&yn);
             __fpurge(stdin);
            if(yn=='y')
            {  
                continue;
            }
            else
            {
                return -1;
            }
        }
        return i;
    }
}
//function to search by email id 
int search_email_id(AddressBook *addressbook)
{
    while(1)
    {
        char email_id[35],yn;
        int i,ret;
        validation_email_id(0,email_id,addressbook);

        for(i=0;i<addressbook->contact_count;i++)
        {
            ret=strcmp(email_id,addressbook->contact_details[i].Mail_ID);
            if(!ret) 
                break;
        }
        if(ret)
        {
            printf("\033[1;31mEmail_id is not found!\033[0m \nTry again? (y \\ n)");
            scanf("%c%*c",&yn);
             __fpurge(stdin);
            if(yn=='y')
            {  
                continue;
            }
            else
            {
                return -1;
            }
        }
        return i;
    }
}
//function to print single contact
void print_function(AddressBook *addressbook,int i,int s_no)
{
    printf("%-8d %-25s %-15s %-35s",s_no++,
    addressbook->contact_details[i].Name,
    addressbook->contact_details[i].Mobile_number,
    addressbook->contact_details[i].Mail_ID); 
    printf("\n");
}
//function to line print separator
void line_print(void)
{
    for(int i=0;i<80;i++)
    {
        printf("%c",'~');
    }
    printf("\n");
}
