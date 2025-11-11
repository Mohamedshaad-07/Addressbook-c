#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include <ctype.h>

int validname(char *name){
    
    while(*name!='\0'){
        if(!isalpha(*name)&& *name!=' '){
            return 1;//there is an invalid character found
        }
        name++;//moving the pointer toward string
    }
    return 0;// the valid name found
}

int validphone(char *phone,int size){
    if(size!=10){
        return 1;
    }
    while(*phone!='\0'){
        if(!(*phone>='0' && *phone<='9')){
            return 1;
        }
        phone++;
    }
    return 0;
}
int validemail(char *email){
   
    
    char *at = strchr(email, '@');
    char *dot = strrchr(email, '.');

    if (!at || !dot) return 1;          // missing '@' or '.'
    if (dot < at) return 1;             // '.' before '@'
    if (at == email) return 1;          // starts with '@'
    if (*(dot + 1) == '\0') return 1;   // ends with '.'

    for (int i = 0; email[i]; i++) {
        if (!(isalnum(email[i]) || email[i] == '@' || email[i] == '.' || email[i] == '_' || email[i] == '-'))
            return 1; // invalid char
    }
    return 0; // valid
}



void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    Contact temp;

    // Force sorting by name only (ascending order)
    sortCriteria = 1;

    for (int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for (int j = i + 1; j < addressBook->contactCount; j++)
        {
            int cmp = 0;

            // Always compare by name
            cmp = strcmp(addressBook->contacts[i].name, addressBook->contacts[j].name);

            

            if (cmp > 0)
            {
                temp = addressBook->contacts[i];
                addressBook->contacts[i] = addressBook->contacts[j];
                addressBook->contacts[j] = temp;
            }
        }
    }

    // Display sorted contacts
    printf("\n%-5s %-20s %-15s %-30s\n", "No", "Name", "Phone", "Email");
    printf("-----------------------------------------------------------\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-5d %-20s %-15s %-30s\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
}


void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    // populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char name[50];
    char phone[20];
    char email[50];
    int res,res2;
    while(1){
        printf("Enter the name: ");
        scanf(" %[^\n]",name);
        res=validname(name);
        if(res==0){
            
            break;
        }
        if(res==1){
            printf("Invalid name! Please enter again.\n"); 
        }
    }
    while(1){
        printf("Enter the phone number:");
        scanf("%s",phone);
        int size=strlen(phone);
        res2=validphone(phone,size);
        if(res2==0){
            
            break;
        }
        else{
            printf("Invalid number! try again.\n");
        } 
    }
    while(1){
    printf("Enter an e-mail:");
    scanf("%s",email);
    int res3=validemail(email);
    if(res3==0){
        
        break;
    }
    else{
        printf("Invalid email! try again.\n");
    }
    }
      // --- Check if contact already exists ---
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].name, name) == 0 ||
            strcmp(addressBook->contacts[i].phone, phone) == 0 ||
            strcmp(addressBook->contacts[i].email, email) == 0) {

            printf("\nContact already exists. Updating existing contact...\n");
            strcpy(addressBook->contacts[i].name, name);
            strcpy(addressBook->contacts[i].phone, phone);
            strcpy(addressBook->contacts[i].email, email);
            return; // Updated existing contact
        }
    }

    // --- Add new contact if not found ---
    strcpy(addressBook->contacts[addressBook->contactCount].name, name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, email);
    addressBook->contactCount++;

    printf("\nContact added successfully!\n");
    
    
}

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    int option,res;
    char search[50];
    int flag=0;
    printf("-------------------------------------\n");
    printf("Menu    to   search \n");
    printf("--------------------------------------\n");
    printf("1.Search by name.\n");
    printf("2.Search by phone number.\n");
    printf("3.Search by email.\n");
    printf("--------------------------------------\n");
    printf("Enter the option to search:\n");
    scanf("%d",&option);
    getchar();

    switch(option){
        case 1:
        while(1){
        printf("Enter name to search: ");
        scanf("%[^\n]",search);
        res=validname(search);
        if(res==0){
            break;
        }
        else{
            printf("Invalid name! Please enter again.\n");
        }
        }
        for(int i=0;i<addressBook->contactCount;i++){
            if(strcmp(addressBook->contacts[i].name,search)==0){
                printf("\nContact found!\n");
                printf("Name: %s\n", addressBook->contacts[i].name);
                printf("Phone: %s\n", addressBook->contacts[i].phone);
                printf("Email: %s\n", addressBook->contacts[i].email);
                flag = 1;
                break;
            }
        }
        if(flag==0){
        printf("No contact found with name '%s'.\n", search);
        }
        break;

        case 2:
         while(1){
        printf("Enter phone number to search: ");
        scanf("%[^\n]",search);
        int len = strlen(search);
        res=validphone(search,len);
        if(res==0){
            break;
        }
        else{
            printf("Invalid name! Please enter again.\n");
        }
        }
        for(int i=0;i<addressBook->contactCount;i++){
            if(strcmp(addressBook->contacts[i].phone,search)==0){
                printf("\nContact found!\n");
                printf("Name: %s\n", addressBook->contacts[i].name);
                printf("Phone: %s\n", addressBook->contacts[i].phone);
                printf("Email: %s\n", addressBook->contacts[i].email);
                
                if (flag ==1){
                    break;
                }
                
            }
        }   

        if(flag==0)
        {
            printf("No contact found with phone number '%s'.\n", search);
        }
                
            break;

        case 3:
        while(1){
            printf("Enter email to search: ");
            scanf("%[^\n]",search);
            res=validemail(search);
            if(res==0){
                break;
            }
            else{
                printf("Invalid email! Please enter again.\n");
            }
            }
            for(int i=0;i<addressBook->contactCount;i++){
                if(strcmp(addressBook->contacts[i].email,search)==0){
                    printf("\nContact found!\n");
                    printf("Name: %s\n", addressBook->contacts[i].name);
                    printf("Phone: %s\n", addressBook->contacts[i].phone);
                    printf("Email: %s\n", addressBook->contacts[i].email);
                    if (flag ==1){
                      break;
                    }
                    break;   
                }
            }
            
        }
        if(flag==0)
        {
             printf("No contact found with email '%s'.\n", search);
        }
        

}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    int option,res;
    char edit[50];
    char new_name[50];
    char new_phone[20];
    char new_email[50];
    int flag=0;
    printf("-----------------------------------------------\n");
    printf("Menu   to  search \n");
    printf("-----------------------------------------------\n");
    printf("1.Search by name.\n");
    printf("2.Search by phone number.\n");
    printf("3.Search by email.\n");
    printf("-----------------------------------------------\n");
    printf("Enter the option to search:\n");
    scanf("%d",&option);
    getchar();
    switch(option){

        case 1:
        while(1)
        {
            printf("Enter name to search : ");
            scanf("%[^\n]",edit);
            getchar(); 
            flag=0;
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].name,edit)==0)
                {
                    flag=1;
                    printf("Contact found: %s\n",addressBook->contacts[i].name);
                    while(1)
                    {
                        printf("Enter name to edit: ");
                        scanf("%[^\n]",new_name);
                        getchar(); 
                        if(validname(new_name)==0)
                        {
                            strcpy(addressBook->contacts[i].name,new_name);
                            printf("\n-----!!Name updated succesfully!!----\n");
                            break;
                        }
                         else
                            {
                                printf("Invalid name! Please enter again.\n");
                            }
                    }
                    break;
                }
            
            }
            if(flag==1)
            {
                break;
            }
        }
        break;
        case 2:
        while(1)
        {
            printf("Enter phone number to search : ");
            scanf("%[^\n]",edit);
            getchar(); 
            flag=0;
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].phone,edit)==0)
                {
                    flag=1;
                    printf("Contact found: %s\n",addressBook->contacts[i].phone);
                    while(1)
                    {
                        printf("Enter phone number to edit: ");
                        scanf("%[^\n]",new_phone);
                        int len=strlen(new_phone);
                        getchar(); 
                        if(validphone(new_phone,len)==0)
                        {
                            strcpy(addressBook->contacts[i].phone,new_phone);
                            printf("\n-----!!Phone number updated succesfully!!----\n");
                            break;
                        }
                         else
                            {
                                printf("Invalid phone number! Please enter again.\n");
                            }
                    }
                    break;
                }
            
            }
            if(flag==1)
            {
                break;
            }
            else
            {
                printf("No contact found! Try again.\n");
            }

        }
        break;
        case 3:
          while(1)
        {
            printf("Enter email to search : ");
            scanf("%[^\n]",edit);
            getchar(); 
            flag=0;
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].email,edit)==0)
                {
                    flag=1;
                    printf("Contact found: %s\n",addressBook->contacts[i].email);
                    while(1)
                    {
                        printf("Enter email to edit: ");
                        scanf("%[^\n]",new_email);
                        // int len=strlen(new_email);
                        getchar(); 
                        if(validemail(new_email)==0)
                        {
                            strcpy(addressBook->contacts[i].email,new_email);
                            printf("\n-----!!E-mail updated succesfully!!----\n");
                            break;
                        }
                         else
                            {
                                printf("Invalid E-mail! Please enter again.\n");
                            }
                    }
                    break;
                }
            
            }
            if(flag==1)
            {
                break;
            }
            else
            {
                printf("No Email found! Try again.\n");
            }

        }
        break;

    }
    
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int option1;
    int flag=0;
    char search[50];
    printf("--------------------------------------------------\n");
    printf("-----Search Contact To Delete!-----\n");
    printf("--------------------------------------------------\n");
    printf("1.Search by name.\n");
    printf("2.Search by phone number.\n");
    printf("3.Search by email.\n");
    printf("---------------------------------------------------\n");
    printf("Enter option to Delete : ");
    scanf("%d",&option1);
    getchar();
    int res4;
    switch(option1){
        case 1:
        while(1){

            printf("Enter the name to delete:");
            scanf("%[^\n]",search);
            getchar();
            if(validname(search)==0)
            {
                break;
            }
            else{
                printf("Invalid name! Please enter again.\n");
            }
        }
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].name,search)==0)
            {
                flag=1;
                printf("Contact %s found and deleted!\n",addressBook->contacts[i].name);

                for(int j=i;j<addressBook->contactCount-1;j++)
                {
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                }
                addressBook->contactCount--;
                break;
            }
        }
    
    if(!flag)
    {
        printf("No contact found with name '%s'.\n", search);
        break;
    }
    break;
    case 2:
   
        while(1){

            printf("Enter the phone to delete :");
            scanf("%[^\n]",search);
            int len=strlen(search);
            getchar();
            if(validphone(search,len)==0)
            {
                break;
            }
            else{
                printf("Invalid phone number! Please enter again.\n");
            }
        }
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].phone,search)==0)
            {
                flag=1;
                printf("Contact %s found and deleted!\n",addressBook->contacts[i].phone);

                for(int j=i;j<addressBook->contactCount-1;j++)
                {
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                }
                addressBook->contactCount--;
                break;
            }
        }
    
    if(!flag)
    {
        printf("No contact found with name '%s'.\n", search);
        break;
    }
    break;
    case 3:
     while(1){

            printf("Enter the email to delete :");
            scanf("%[^\n]",search);
            
            getchar();
            if(validemail(search)==0)
            {
                break;
            }
            else{
                printf("---------Invalid email! Please enter again.----------\n");
            }
        }
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].email,search)==0)
            {
                flag=1;
                printf("Contact %s found and deleted!\n",addressBook->contacts[i].email);

                for(int j=i;j<addressBook->contactCount-1;j++)
                {
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                }
                addressBook->contactCount--;
                break;
            }
        }
    
    if(!flag)
    {
        printf("No contact found with this email '%s'.\n", search);
        break;
    }
    break;
    
}
}
