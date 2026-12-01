#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    int i;
   FILE*fptr=fopen("contact.csv","w");
   if(fptr==NULL)
   {
    printf("File opening failed\n");
    return;
   } 
   
   fprintf(fptr,"#%d\n",addressBook->contactCount);
   for( i=0;i<addressBook->contactCount;i++)
   {
    fprintf(fptr,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
   }
   fclose(fptr);
 }

void loadContactsFromFile(AddressBook *addressBook) {
    int i;
   FILE *fp=fopen("contact.csv","r");
   if(fp==NULL)
   {
    printf("File opening failed\n");
    return;
   } 
   fscanf(fp,"#%d\n",&addressBook->contactCount);
   //printf("%d contacts\n",addressBook->contactCount);
   for( i=0;i<addressBook->contactCount;i++)
   {
    fscanf(fp,"%[^,],%[^,],%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
   }
   fclose(fp);

    
}
