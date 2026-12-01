#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
//#include "populate.h"

void listContacts(AddressBook *addressBook) 
{
    


    int i, j;
    Contact temp;

    //Bubble sort to sort contacts by name
    // Repeat sorting passes until all contacts are arranged alphabetically by name
    for(i = 0; i < addressBook->contactCount - 1; i++)
    {
        // Compare adjacent contacts during the current sorting pass
        for(j = 0; j < addressBook->contactCount - i - 1; j++)
        {
            if(strcasecmp(addressBook->contacts[j].name,
                      addressBook->contacts[j + 1].name) > 0)//compare the names of the contacts
            {
                temp = addressBook->contacts[j];

                addressBook->contacts[j] = addressBook->contacts[j + 1];// Compare adjacent contacts during the current sorting pass

                addressBook->contacts[j + 1] = temp;
            }
        }
    }

    printf("\n");
printf("=========================================================================\n");
printf("                            CONTACT LIST\n");
printf("=========================================================================\n");
printf("%-7s %-27s %-17s %-32s\n",
       "No.", "Name", "Phone", "Email");
printf("-------------------------------------------------------------------------\n");

    

    for(i = 0; i < addressBook->contactCount; i++)
    {// Traverse all contacts and display their details in the contact list
        printf("%-7d %-27s %-17s %-32s\n",i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        
    }
    printf("=========================================================================\n");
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

int validate_name(char *str)//validate name function
{if(!(str[0]>='A'&&str[0]<='Z'||str[0]>='a'&&str[0]<='z'))//check if the first character is alphabet or not
    {
        printf("Name should start with an alphabet\n");
        return 0; // invalids
    }
    else
    for(int i=0;str[i]!=0;i++)
    {
        if( ! (str[i]>='A'&&str[i]<='Z'||str[i]>='a'&&str[i]<='z'||str[i]==' '||str[i]=='.')) // not valid
        {printf("Name should contain only alphabets, spaces, or periods\n");
            return 0; // invalid
        }
    }

    return 1; //valid
}



int validate_phone (char*str,AddressBook*add)//validate phone function
{
    if(strlen(str)!=10)//check length of phone number
    {printf("Phone number should be 10 digits\n");
        return 0;//invalid
    }
    for(int i=0;str[i]!=0;i++)
    {
        if(!(str[i]>='0'&&str[i]<='9'))//check if all characters are digits or not
        {printf("Phone number should contain only digits\n");
          return 0;//invalid
        }
    }
    for(int i=0;i< add->contactCount;i++)
    {
        if(strcmp(add->contacts[i].phone,str)==0)//check if uplicate phone number exists or not
        { printf("Phone number already exists.\n");
            return 0;//invalid
        }
    }
    
    
    return 1;//valid
}



int validate_mail(char *str, AddressBook *add)//validate mail function
{
    int at_count = 0;
    int dot_count = 0;
    int m ,n;
    int i;

    if (!(str[0] >= 'a' && str[0] <= 'z'))//check if the first character is lowercase or not
    {printf("Mail id should start with a lowercase letter\n");
        return 0;//invalid
    }

    
    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] == '@')
        {
            at_count++;
            m = i;
        }

        if (str[i] == '.')
        {
            dot_count++;
            n = i;
        }

        if (!(str[i] >= 'a' && str[i] <= 'z' ||
              str[i] >= '0' && str[i] <= '9' ||
              str[i] == '@' ||
              str[i] == '.'))
        {
            printf("Mail id contains invalid characters\n");
            return 0;//invalid
        }
    }

    
    if (at_count != 1)//check if the mail id contains exactly one '@' symbol
    {
        printf("Mail id should contain exactly one '@' symbol\n");
        return 0;//invalid
    }

    
    if (dot_count != 1)//check if the mail id contains exactly one '.' symbol
    {
        printf("Mail id should contain exactly one '.' symbol\n");
        return 0;//invalid
    }

    // Check that the email address does not begin with the @ symbol
    if (m == 0)
    {
        printf("Mail id should not start with '@'\n");
        return 0;//invalid
    }
// Check that the dot appears after the @ symbol
    if (n <= m)
    {
        printf("Invalid mail id format\n");
        return 0;//invalid
    }

   // Ensure at least one character is present between the @ symbol and the dot 
    if (n - m <=1)
    {
        return 0;//invalid
    }

   // Check whether the email address ends with the required .com extension 
    if (strcmp(str + n, ".com") != 0)
    {
        return 0;
    }

   
    for (i = 0; i < add->contactCount; i++)
    {
        if (strcmp(add->contacts[i].email, str) == 0)//check if duplicate mail id exists
        { printf("Mail id already exists.\n");
            return 0;
        }
    }

    return 1;
}

void createContact(AddressBook *addressBook)//function to create contact
{
	
int res=0,ind=0;
    char str1[30], str2[20], str3[30];

    do
    {
        printf("Enter the name :\n");
        scanf(" %[^\n]", str1);

         res = validate_name(str1);//calling validate function for validating name
    }while(res == 0); 

do
{
       printf("Enter the phone number:\n");
       scanf(" %s",str2);
        res = validate_phone(str2,addressBook);//calling validate function for validating phone number

}while(res==0);

do{
     printf("Enter the mail id:\n");
     scanf(" %s",str3);
     res = validate_mail(str3,addressBook);//calling validate function for validating mail id

}while(res==0);







//Adding the new contact to the addressbook
     ind = addressBook->contactCount;
    strcpy(addressBook->contacts[ind].name, str1);
    strcpy(addressBook->contacts[ind].phone, str2);
    strcpy(addressBook->contacts[ind].email, str3);

    addressBook->contactCount++;//incrementing contact count after adding a new contact
}
//function to search contact by phone no
int search_by_phone(AddressBook*add)
{ char str1[20];
    int i;
    printf("Enter the phone number to search\n");
    scanf(" %s",str1);
     // Traverse all contacts to find the matching phone number
    for(i=0;i< add->contactCount;i++)
    {
        if(strcmp(add->contacts[i].phone,str1)==0)//check if the phone number exists or not
        { 
            return i;//return the index of the contact if it found
        }
    }
    
    return -1;//return -1 if the contact is not found
}
//function to search contact by name
int search_by_name(AddressBook*add)
{ int flag,count=0,i,res=-1;
    char str1[20];
    printf("Enter the name to search\n");
    scanf(" %s",str1);
     // Traverse all contacts and count the contacts matching the entered name
    for( i=0;i< add->contactCount;i++)
    { flag=0;
        if(strncasecmp(add->contacts[i].name,str1,strlen(str1))==0)//check if the name exists or not
        {
           
           count++;
           res=i;
           
        }
    }
    
    if(count==0)
    {printf("No contact found with the given name\n");
        return -1;//return -1 if the contact is not found
    }
   else if (count==1)
    {
        return res;//if the contact is found return the index of the contact
    }
    
    else 
    { printf("\n");
        printf("Multiple contacts found\n");
        printf("\n");
printf("+-----+-------------------------+----------------+------------------------------+\n");
printf("| No. | Name                    | Phone          | Email                        |\n");
printf("+-----+-------------------------+----------------+------------------------------+\n");

int no = 1;
        for(int i=0;i<add->contactCount;i++)
        { if(strncasecmp(add->contacts[i].name,str1,strlen(str1))==0)//check if the name exists or not
            {

                    printf("| %-3d | %-23s | %-14s | %-28s |\n",no++,add->contacts[i].name, add->contacts[i].phone,add->contacts[i].email);

            }
        }
        printf("+-----+-------------------------+----------------+------------------------------+\n");
        
        return search_by_phone(add);//call the search by phone function to select the contact from the list of contacts with the same name
    }
    
    
    
}

//function to search the contact by mail
int search_by_mail(AddressBook*add)
{
    char str1[30];
    printf("Enter the mail id to search\n");
    scanf("%s",str1);
    //travel through all contacts to find the matching mail id
    for(int i=0;i<add->contactCount;i++)
    {
        if(strcmp(add->contacts[i].email,str1)==0)//checking the mail id already exist or not
        {
            return i;//return the index of the contact if it found
        }
    }
    return -1;//return -1 if the contact not found
}


void searchContact(AddressBook *addressBook) //function for search contact
{
    while(1)
    {
        printf("Enter your choise to search\n");

  printf("1) search by name\n2) search by phone\n3) search by mail\n4)Exit\n");

    int choise,res;

    
    while( scanf("%d", &choise)!=1)
        {
            printf("Invalid input. Please enter a number: ");
            while(getchar()!='\n');
        }

    switch(choise)
    {
        case 1:
            res= search_by_name(addressBook);//calling the search by name function
            if(res==-1)
           {
           printf("Entered name not found\n");
           }
           else
           { printf("Contact found:\n");
            printf("%s\t %s\t %s\n",addressBook->contacts[res].name,addressBook->contacts[res].phone,addressBook->contacts[res].email);
           }
            break;


        case 2:
            res = search_by_phone(addressBook);//calling the search by phone function
           if(res==-1)
           {
            printf("Entered phone number not found\n");
           }
           else
           {
            printf("Contact found:\n");
            printf("%s\t %s\t %s\n",addressBook->contacts[res].name,addressBook->contacts[res].phone,addressBook->contacts[res].email);
           }
            break;


         case 3:
            res= search_by_mail(addressBook);//calling the search by mail function
            if(res==-1)
           {
            printf("Entered mail id not found\n");
           }
           else
           {
            printf("Contact found:\n");
            printf("%s\t %s\t %s\n",addressBook->contacts[res].name,addressBook->contacts[res].phone,addressBook->contacts[res].email);
           }
            break;


         case 4://exit
              return;


        default: printf("invalid choice select a valid choice \n");
                
            

    }
}

}



//function for editing the contact by name
void edit_by_name(int res,AddressBook*addressBook)
{
char str1[100];

while(1)
{
    printf("Enter the new name\n");
scanf(" %[^\n]",str1);
int valid= validate_name(str1);//calling validate function for validating name
if(valid==0)
{
    printf("You entered a invalid name please enter a valid name\n");
}
else 
{
    strcpy(addressBook->contacts[res].name,str1);//copying the new name to the contact
    printf("contact after editing name is:\nNAME:  %s\nPHONE: %s\nEMAIL: %s\n",addressBook->contacts[res].name,addressBook->contacts[res].phone,addressBook->contacts[res].email);
    printf("*..........................*\n");
    break;
}

}
}

//function for editing the contact by phone no
void edit_by_phone(int res,AddressBook*addressBook)
{
    char str1[100];
    printf("Enter the new phone no\n");
    while(1)
    {
        scanf(" %s",str1);
        int valid=validate_phone(str1,addressBook);//calling validate function for validating phone number
        if(valid==0)
        {
            printf("You entered a invalid phone no\n");

        }
        else{
            strcpy(addressBook->contacts[res].phone,str1);//copying the new phone no to the contact
    printf("contact after editing phone no  is:\nNAME:  %s\nPHONE: %s\nEMAIL: %s\n",addressBook->contacts[res].name,addressBook->contacts[res].phone,addressBook->contacts[res].email);
    printf("*..........................*\n");
    break;

        }
    }
}

//function for editing the contact by mail id
void edit_by_mail(int res,AddressBook*addressBook)
{
    char str1[100];
    printf("Enter the new mail id\n");
    while(1)
    {
        scanf(" %s",str1);
        int valid=validate_mail(str1,addressBook);//calling validate function for validating mail id
        if(valid==0)
        {
            printf("You entered a invalid mail id\n");

        }
        else{
            strcpy(addressBook->contacts[res].email,str1);
    printf("Contact after editing mail is:\nNAME:  %s\nPHONE: %s\nEMAIL: %s\n",addressBook->contacts[res].name,addressBook->contacts[res].phone,addressBook->contacts[res].email);
    printf("*..........................*\n");
    break;

        }
    }
}
void editContact(AddressBook *addressBook)//function to edit the contact
{
	int res,choise;
    do
    {printf("? Enter your choice for editing:\n");
    printf("1) Name\n2) Phone\n3) Email\n4) Exit\n");
    
    while( scanf("%d", &choise)!=1)
        {
            printf("Invalid input. Please enter a number: ");
            while(getchar()!='\n');
        }
    switch(choise)
    {case 1:
        res=search_by_name(addressBook);//calling search by name function
        break;
    case 2:
        res=search_by_phone(addressBook);//calling search by phone function
        break;
    case 3:
        res=search_by_mail(addressBook);// calling search by mail function
        break;
    case 4://exit
        return;

    default:
        printf("invalid choice\n");
        
    }
        
    
    if(res==-1)
    {
        printf("NO similar contact found\n");
        continue;
    } int field;
    do
    {printf("Enter the field to edit\n");
     printf("1) Name\n2) Phone\n3) Email\n4) Exit\n");
        
        
        while( scanf("%d", &field)!=1)
        {
            printf("Invalid input. Please enter a number: ");
            while(getchar()!='\n');
        }
        switch(field)
        {
         case 1:
            edit_by_name(res,addressBook);//calling edit by name function for editing the contact
            break;
        case 2: 
            edit_by_phone(res,addressBook);//calling edit by phone function for editing the contact
            break;
        case 3:
            edit_by_mail(res,addressBook);//calling edit by mail function for editing the contact
            break;
        case 4: //exit
            break;
        default:
            printf("invalid field\n");
        }
    }while(field != 4);
}
while(1);
}

    
    

//function to delete the contact
void deleteContact(AddressBook *addressBook)
{ 
     int choise,i,choice,res;
     do
     {
	printf("? Enter the choice for deleting \n1) Name\n2) Phone\n3) Email\n4) Exit\n");
    while( scanf("%d", &choise)!=1)
        {
            printf("Invalid input. Please enter a number: ");
            while(getchar()!='\n');
        }
    switch(choise)
    {case 1:
        res=search_by_name(addressBook);//calling search by name function 
        break;
    case 2:
        res=search_by_phone(addressBook);//calling search by phone function
        break;
    case 3:
        res=search_by_mail(addressBook);//calling search by mail function
        break;
    case 4://exit
        return;

    default:
        printf("invalid choice\n");
        
    }
    if(res==-1)
    {
        //printf("No similar contacts found\n");
        continue;
    }
     char ch;
        printf("Are you sure do you want to delete?(Y/N):\n ");
        scanf(" %c",&ch);
        if(ch=='Y' || ch=='y')
        {//deleting the contact by shifting the contacts after the deleted contact to the left
            for(i=res;i<addressBook->contactCount-1;i++)
            {
                
                strcpy(addressBook->contacts[i].name,addressBook->contacts[i+1].name);
                strcpy(addressBook->contacts[i].phone,addressBook->contacts[i+1].phone);
                strcpy(addressBook->contacts[i].email,addressBook->contacts[i+1].email);
                
            }
            addressBook->contactCount--;//decrementing the contact count after deleting the contact
            printf("Contact deleted successfully\n");
            printf("*..........................*\n");
        }
       else if(ch=='N' || ch=='n') 
        {
            continue;
        }
        else printf("invalid input,please enter Y or N\n");
    }while(1);
}

    
