#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include "contact.h"
char *validation_name(char *name)
{    
    int check=0;
    while(1)
    {
        if(!check)
        {
            printf("Enter the Name: ");
            check++;
        }
        else
        {
            printf("Again Enter Name: ");
        }
        scanf("%[^\n]%*c",name);
        int i=0,flag=0;
        while(name[i])
        {
            if(isalpha(name[i]) || name[i]==' ')
            {
                i++;
            }
            else
            {
                //only alphabet / space
                printf("\033[1;31mvalid only alphabet and spaces! try again\033[0m\n");
                flag=1;
                break;
            }
        }
        if(flag) 
        {
            continue;
        }
        else
            break;
    }
    return name;
}
char *validation_mobile_no(int check,char *mobile_no,AddressBook *addressbook)
{
    int condition=0,n;
    while(1)
    {
        if(!condition)
        {
            printf("Enter the mobile number: ");
            condition++;
        }
        else
        {
            printf("Again Enter mobile number: ");
        }
        scanf("%[^\n]%*c",mobile_no);
        
        int n=strlen(mobile_no);
        int i=0,flag=0;
        while(mobile_no[i])
        {
            if(isdigit(mobile_no[i]))
            {
              i++;
            }
            else
            {
                //only digits
                printf("\033[1;31mvalid only digits! try again\033[0m\n");
                flag=1;
                break;
            }
        }
         if(flag) continue;
            if(mobile_no[0]<'6' || mobile_no[0]>'9')
            {
                //first digit must be 6-9
                printf("\033[1;31mmobile number first digit start with 6 to 9\033[0m\n");
                continue;
            }
            if(n>10)
            {
                //must be 10 digits
                printf("\033[1;31mmobile number is more than 10 digits\033[0m\n");
                continue;
            }
            if(n<10)
            {
                //must be 10 digits
                printf("\033[1;31mmobile number is less than 10 digits\033[0m\n");
                continue;
            }
            if(check)
            {
                for(int i=0;i<=addressbook->contact_count;i++)
                {
                    if(strcmp(addressbook->contact_details[i].Mobile_number,mobile_no)==0)
                    {
                        //uniqueness check
                        printf("\033[1;31mmobile no is not unique\033[0m\n");
                        flag=1;
                        break;
                    }
                }
            }   
        if(flag)
        {
            continue;    
        }
        else 
            break;
    }
    return mobile_no;
}
char *validation_email_id(int check,char *email_id,AddressBook *addressbook)
{
    int condition=0,n;
    while(1)
    {
        if(!condition)
        {
            printf("Enter the email id: ");
            condition++;
        }
        else
        {
            printf("Again Enter email id: ");
        }
        scanf("%[^\n]%*c",email_id);

        int i=0,flag=0;
        while(email_id[i])
        {
            if( islower(email_id[i])  || isdigit(email_id[i]) ||email_id[i] == '@' || email_id[i] == '.')
            {
                i++;
            }
            else
            {
                //only loewrcase /digit /@ /.
                printf("\033[1;31mvalid only lowercase! try again\033[0m\n");
                flag=1;
                break;
            }
        }
        if(flag) continue;
       
            if(!strchr(email_id,'@'))
            {
                //must contain @
                printf("\033[1;31memail id in must been @ symbol\033[0m\n");
                continue;
            }
            if(!strstr(email_id,".com"))
            {
                //must contain .com
                printf("\033[1;31memail id in must been '.com' symbol\033[0m\n");
                continue;
            }
            if((strchr(email_id,'@'))>(strstr(email_id,".com")))
            {
                //@ must come before .com
                printf("\033[1;31m'@' must come before '.com'\033[0m\n");
                continue;
            }
            if(email_id[0]=='@')
            {
                //cannot start with @
                printf("\033[1;31mEmail id cannot start with '@'\033[0m\n");
                continue;
            }
            if((strchr(email_id,'@'))!=(strrchr(email_id,'@')))
            {
                //only one @ allowed
                printf("\033[1;31monly one '@' should present\033[0m\n");
                continue;
            }
            if((strchr(email_id,'@'))+1==(strstr(email_id,".com")))
            {
                //between @ and .com must be domain
                printf("\033[1;31mBetwwen '@' and '.com' must be domain present\033[0m\n");
                continue;
            }
            if(*((strstr(email_id,".com"))+4)!='\0')
            {
                //nothing after .com
                printf("\033[1;31m'.com' after no letter present\033[0m\n");
                continue;
            }
            char *at = strchr(email_id, '@');
            i=0;
            while(email_id[i])
            {
                if (isdigit(*(at+i)))
                {
                    //after @ digit is not allowed
                    printf("\033[1;31mAfter '@' digit is not allowed\033[0m\n");
                    flag=1;
                    break;
                }
                i++;
            }
            if(check)
            {
                for(int i=0;i<addressbook->contact_count;i++)
                {
                    if(strcmp(addressbook->contact_details[i].Mail_ID,email_id)==0)
                    {
                        //uniqueness check
                        printf("\033[1;31memail id is not unique\033[0m\n");
                        flag=1;
                        break;
                    }
                }
            }  
        if(flag) 
        { 
            continue;
        }
        else 
            break;
    }
    return email_id;
}