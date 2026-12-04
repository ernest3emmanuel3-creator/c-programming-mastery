#include<stdio.h>
#include "contacts.h"
// 1. Include the necessary header files

int main(void) {

    // 2. Declare a variable to store the user's menu choice
    int n;
    // 3. Create a loop to keep displaying the menu
    do{
        // 4. Display the menu options
        try:
        printf("\n1.Add contact\n2.Display contacts\n3.Search contact\n4.Update contact\n5.Delete contact\n6.Exit\n");
        // 5. Ask the user to enter their choice
        printf("Enter your choice: ");
        if(scanf("%d",&n) != 1){
            printf("Enter right choice!\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            goto try;
        }
        // 6. Use switch to handle the selected option
        switch(n){
            // Case 1: Add contact
            case 1:
            addContact();
            break;
            // Case 2: Display contacts
            case 2:
            displayContacts();
            break;
            // Case 3: Search contact
            case 3:
            searchContact();
            break;
            // Case 4: Update contact
            case 4:
            updateContact();
            break;
            // Case 5: Delete contact
            case 5:
            deleteContact();
            break;
            // Case 6: Exit
            case 6:
            printf("Exiting Contact Management System...\n");
            break;
            // Default: Invalid choice
            default:
            printf("Invalid choice!\n");
        }
    }while(n != 6);
    // 7. Return from main
    return 0;
}