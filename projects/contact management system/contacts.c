#include<stdio.h>
#include<string.h>
#include "contacts.h"

int contactExists(int id) {

    // 1. Declare a Contact variable to temporarily store records
    Contact contact;
    // 2. Declare a file pointer
    FILE *fp;
    // 3. Open contacts.txt in read mode
    fp = fopen("contacts.txt","r");
    // 4. Check whether the file opened successfully
    if(fp == NULL){
        printf("error reading the file!\n");
        return -1;
    }
    // 5. Read contact records one by one using fscanf()
    while(fscanf(fp, "%d|%49[^|]|%19[^|]|%49[^\n]",
        &contact.id,
        contact.name,
        contact.phone,
        contact.email) == 4 ){
    // 6. Compare the ID from the file with the ID passed into the function
    if (contact.id == id){
    // 7. If the IDs match, close the file and return 1
        if (fclose(fp) == EOF)
        {
            return -1;
        }
        return 1;
    }
}
    // 8. If the loop finishes without finding a match, close the file and return 0
    if (fclose(fp) == EOF)
        {
            return -1;
        }

return 0;
}

int addContact(){
    // 1. Declare a Contact variable
    Contact contact;
    FILE *fp;
    // 2. Collect contact details
    printf("Enter the contact details\n");
    printf("ID: ");
    try:
    if(scanf("%d",&contact.id) != 1 || contact.id <= 0){
        printf("Please enter a positive integer value!\n");
        return 1;
    }
    int result = contactExists(contact.id);
    if(result == 1){
        printf("ID already taken!\n");
        goto try;
    }
    else if(result == 0){
        printf("its available\n");
    }
    else{
        printf("file error!\n");
        return 1;
    }
    printf("Name: ");
    if(scanf(" %49[^\n]",contact.name) != 1 ){
        printf("Please enter right name!\n");
        return 1;
    }
    printf("Phone: ");
    if(scanf(" %19[^\n]",contact.phone) != 1 ){
        printf("Enter correct number!");
        return 1;
    }
    printf("Email: ");
    if(scanf(" %49[^\n]",contact.email) != 1){
        printf("Enter right email!");
        return 1;
    }
    // 3. Open contacts.txt in append mode
    fp = fopen("contacts.txt","a");
    // 4. Check whether the file opened
    if(fp == NULL){
        printf("There was an error openning the file!\n");
        return 1;
    }
    // 5. Write contact details to the file
    if(fprintf(fp,"%d|%s|%s|%s\n",contact.id,contact.name,contact.phone,contact.email) < 0){
        fclose(fp);
        return 1;
    }
    // 6. Close the file
    if(fclose(fp) == EOF){
        return 1;
    }
    return 0;
}

int displayContacts(void) {

    // 1. Declare a Contact variable
    Contact contact;
    // 2. Declare a file pointer
    FILE *fp;
    // 3. Declare and initialize a counter
    int count = 0;
    // 4. Open contacts.txt in read mode
    fp = fopen("contacts.txt", "r");
    // 5. Check whether the file opened successfully
    if(fp == NULL){
        printf("error reading from the file");
        return 1;
    }
    // 6. Read each record using fscanf()
    while(fscanf(fp,"%d|%49[^|]|%19[^|]|%49[^\n]",&contact.id,contact.name,contact.phone,contact.email) == 4){
    // 7. Display each contact and increment the counter
        printf("ID: %d\tNAME: %-20s\tPHONE: %s\tEMAIL: %-20s\n",contact.id,contact.name,contact.phone,contact.email);
        count++;
    }
    // 8. If the counter is zero, inform the user
    if(count == 0){
        printf("No contacts yet!\n");
    }
    // 9. Close the file
    if(fclose(fp) == EOF){
        return 1;
    }
    return 0;
}
int searchContact(void) {

    // 1. Declare a Contact variable
    Contact contact;
    // 2. Declare a file pointer
    FILE *fp;
    // 3. Declare an ID variable
    int id;
    // 4. Initialize a found variable
    int found = 0;
    // 5. Open contacts.txt in read mode
    fp = fopen("contacts.txt","r");
    // 6. Check whether the file opened
    if(fp == NULL){
        printf("Error reading the file!\n");
        return 1;
    }
    // 7. Ask the user for the ID to search
    printf("Please enter ID of the contact you're searching for: ");
    if(scanf("%d",&id) != 1 || id<=0){
        printf("Please enter valid positive value?\n");
        fclose(fp);
        return 1;
    }
    
    // 8. Read records using fscanf()
    while(fscanf(fp,"%d|%49[^|]|%19[^|]|%49[^\n]",&contact.id,contact.name,contact.phone,contact.email) == 4){
    // 9. Compare the stored ID with the requested ID
    if(contact.id == id){
    // 10. If matched, display the contact and update found
        printf("ID: %d\tNAME: %-20s\tPHONE: %s\tEMAIL: %-20s\n",contact.id,contact.name,contact.phone,contact.email);
    found = 1;
    break;
    }
    }
    // 11. Close the file
     if(fclose(fp) == EOF){
        return 1;
    }
     // 12. If found is still zero, inform the user
     if(found == 0){
        printf("contact not found\n");
    }
    // 13. Return appropriate status
    return 0;    
}
int updateContact(void) {

    // 1. Declare a Contact variable
    Contact contact;
    // 2. Declare file pointers for contacts.txt and temp.txt
    FILE *fp;
    FILE *temp;
    // 3. Declare an ID variable
    int id;
    // 4. Initialize a found variable to 0
    int found = 0;
    int failed = 0;
    // 5. Open contacts.txt in read mode
    fp = fopen("contacts.txt","r");
    // 6. Check whether contacts.txt opened successfully
    if(fp == NULL){
        printf("Error reading the file!\n");
        return 1;
    }
    // 7. Open temp.txt in write mode
    temp = fopen("temp.txt","w");
    // 8. Check whether temp.txt opened successfully
    if(temp == NULL){
        printf("Error writting to the file");
        fclose(fp);
        return 1;
    }
    // 9. Ask the user for the ID of the contact to update
    try:
    printf("Enter id of contact you want to update: ");
    if(scanf("%d",&id) != 1 || id <= 0){
        // 10. Validate the entered ID
        printf("Enter right value!\n");
        int ch;
        while((ch = getchar()) != '\n' && ch != EOF);
        goto try;
    }
    int res = contactExists(id);
                if(res == 1 ){
                printf("continue\n");
                }
                else if(res == 0){
                printf("id does not exit enter another\n");
                goto try;
                }
                else{
                    printf("file error!\n");
                fclose(fp);
                fclose(temp);
                return 1;
                }
    // 11. Read records from contacts.txt using fscanf()
    while(fscanf(fp,"%d|%49[^|]|%19[^|]|%49[^\n]",&contact.id,contact.name,contact.phone,contact.email) == 4){
    // 12. Compare the contact ID with the ID entered by the user
        if(contact.id == id){
            found = 1;
            int oldid = contact.id;
        // 13. If the IDs match:
            // Display the existing contact details
            printf("ID: %d\tNAME:%-20s\tPHONE:%s\tEMAIL:%-20s\n",contact.id,contact.name,contact.phone,contact.email);
            // Display the fields the user can update
            int choice;
            again:
            printf("which field would you what to update?\n");
            printf("1.ID\n2.NAME\n3.PHONE\n4.EMAIL\n");
            if(scanf("%d",&choice) != 1 || choice < 1 || choice > 4 ){
                printf("Please enter right choice(1-4)!\n");
                int c;
                while((c = getchar()) != '\n' && c != EOF);
                goto again;
            }
            // Use switch to determine which field to update
            switch (choice){
            // Update the selected field
            case 1:{
                aga:
                if(scanf("%d",&contact.id) != 1 || contact.id <=0){
                    printf("Enter right value!\n");
                    int i;
                while((i = getchar()) != '\n' && i != EOF);
                goto aga;
                }
               if(contact.id != oldid) {
                    int result = contactExists(contact.id);

                    if(result == 1) {
                        printf("ID already taken!\n");
                        goto aga;
                    }
                        else if(result == -1) {
                     printf("file error!\n");
                    fclose(fp);
                    fclose(temp);
                    remove("temp.txt");
                    return 1;
                    }
                    }
                break;}
            case 2:{
                if(scanf(" %49[^\n]",contact.name) != 1 ){
                    printf("Enter right name!\n");
                fclose(fp);
                fclose(temp);
                remove("temp.txt");
                return 1;
                }
               
                break;}
            case 3:{
                if(scanf(" %19[^\n]",contact.phone) != 1 ){
                    printf("Enter right phone number!\n");
                fclose(fp);
                fclose(temp);
                remove("temp.txt");
                return 1;
                }
                break;}
            case 4:{
                if(scanf(" %49[^\n]",contact.email) != 1 ){
                    printf("Enter right email!\n");
                fclose(fp);
                fclose(temp);
                remove("temp.txt");
                return 1;
                }
                break;}
            default:
            printf("Enter right choice!\n");
            failed = 1;
            break;
            }
        // 14. Write the contact to temp.txt
        // (Write the updated record if matched, otherwise the original record)
            
        }
        if(fprintf(temp,"%d|%s|%s|%s\n",contact.id,contact.name,contact.phone,contact.email) < 0 ){
                printf("Error writing to the file!\n");
                fclose(fp);
                fclose(temp);
                remove("temp.txt");
                return 1;
            }
    }
    if(failed == 1){
            printf("Updation failed!\n");
            fclose(fp);
            fclose(temp);
            remove("temp.txt");
            return 1;
        }
    // 15. Close both files and check for errors
        int closeError = 0;

        if(fclose(fp) == EOF){
        closeError = 1;
            }

        if(fclose(temp) == EOF){
            closeError = 1;
            }

        if(closeError){
            remove("temp.txt");
            return 1;
}
    // 16. Check whether the contact was found
        if(found == 0){
            printf("Update was unsuccessfull!\n");
            remove("temp.txt");
        }else if (found == 1){
    // 17. If found and everything succeeded:
        // Replace contacts.txt with temp.txt
            printf("update was successfull!\n");
           if(rename("temp.txt","contacts.txt") !=0){
            printf("could not replace the original file!\n");
            return 1;
           }
        }
        
    // 18. Return the appropriate status
    return 0;
}
int deleteContact(){
    //declare the file and the variable
    Contact contact;
    FILE *fp;
    FILE *temp;
    int id;
    //declare the different flag variables
    int found = 0;
    int closeError = 0;
    //open the original file in r 
    fp = fopen("contacts.txt","r");
    //check if it opened well
    if(fp == NULL){
        printf("Error opening the file!\n");
        return 1;
    }
    //open the temporary file in w
    temp = fopen("temp.txt","w");
    //check if it opened well
    if(temp == NULL){
        printf("Error with file handling!\n");
        if(fclose(fp) == EOF){
            return 1;
        }
        return 1;
    }
    //ask the user the id for the contact they wish to delete
    try:
    printf("Enter the id of the contact you want to delete: ");
    //check where its a valid input
    if(scanf(" %d",&id) !=1 || id <= 0){
        printf("Please enter right value!\n");
        int ch;
        while((ch = getchar()) != '\n' && ch != EOF);
        goto try;
    }
    //using a while to read form the original file
    while(fscanf(fp,"%d|%49[^|]|%19[^|]|%49[^\n]",&contact.id,contact.name,contact.phone,contact.email) == 4){
    //using if to check if contact.id == id
    if(contact.id == id){
    //then found = 1
    found = 1;
    }
    //then else if contact.id != id 
    else{
    //print ot the temp file
    if(fprintf(temp,"%d|%s|%s|%s\n",contact.id,contact.name,contact.phone,contact.email) < 0){
        printf("error writing to the file!\n");
        fclose(fp);
        fclose(temp);
        remove("temp.txt");
        return 1;
    }
}
}

//close both files
    if(fclose(fp) == EOF){
        closeError = 1;
    }
    if(fclose(temp) == EOF){
        closeError = 1;
    }
    if(closeError){
        remove("temp.txt");
        return 1;
    }
    if(found == 0){
    printf("Contact not found!\n");
    remove("temp.txt");
    return 1;
}
    //rename the files
    if(rename("temp.txt","contacts.txt") != 0){
        printf("error replacing the file!\n");
        return 1;
    }
    return 0;
}