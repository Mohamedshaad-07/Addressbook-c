#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    FILE *my_file = fopen("contacts.csv", "w");

    // Check if file opened successfully
    if (my_file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    // Write number of contacts (optional)
    // fprintf(my_file, "#%d\n", addressBook->contactCount);

    for (int i = 0; i < addressBook->contactCount; i++) {
        fprintf(my_file, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(my_file);

    printf("Contacts saved successfully to contacts.csv\n");
}



void loadContactsFromFile(AddressBook *addressBook) {
    FILE *my_file = fopen("contacts.csv", "r");
    if (my_file == NULL) {
        printf("No existing contact file found. Starting fresh.\n");
        addressBook->contactCount = 0;
        return;
    }

    addressBook->contactCount = 0;
    while (fscanf(my_file, "%49[^,],%14[^,],%49[^\n]\n",
                  addressBook->contacts[addressBook->contactCount].name,
                  addressBook->contacts[addressBook->contactCount].phone,
                  addressBook->contacts[addressBook->contactCount].email) == 3) {
        addressBook->contactCount++;
    }

    fclose(my_file);
    printf("Contacts loaded successfully. Total: %d\n", addressBook->contactCount);
}

