#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 500

#define CENTRE_FILE "centres.dat"
#define INVENTORY_FILE "inventory.dat"
#define DISTRIBUTION_FILE "distribution.dat"
#define TRANSFER_FILE "transfers.dat"

typedef struct {
    int id;
    char name[60];
    char location[80];
    char contact[20];
} Centre;

typedef struct {
    int id;
    int centreId;
    char name[60];
    char category[40];
    int quantity;
    int minimumStock;
    char priority[20];
    char expiry[20];
} Inventory;

typedef struct {
    int id;
    int centreId;
    int itemId;
    int quantity;
    char date[20];
} Distribution;

typedef struct {
    int id;
    int sourceCentre;
    int destinationCentre;
    int itemId;
    int quantity;
    char date[20];
} Transfer;

Centre centres[MAX];
Inventory inventory[MAX];
Distribution distributions[MAX];
Transfer transfers[MAX];

int centreCount = 0;
int inventoryCount = 0;
int distributionCount = 0;
int transferCount = 0;

int nextCentreId = 1;
int nextItemId = 1;
int nextDistributionId = 1;
int nextTransferId = 1;

/* ---------- INPUT FUNCTIONS ---------- */

void readString(char *text, int size) {
    if (fgets(text, size, stdin)) {
        text[strcspn(text, "\n")] = '\0';
    } else {
        text[0] = '\0';
    }
}

int readInt(char message[]) {
    char input[50];
    char *end;
    long value;

    while (1) {
        printf("%s", message);
        readString(input, sizeof(input));

        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end))
            end++;

        if (end != input && *end == '\0' &&
            value >= 0 && value <= 2147483647L) {
            return (int)value;
        }

        printf("Invalid input! Enter a valid non-negative number.\n");
    }
}

void pauseScreen(void) {
    printf("\nPress Enter to continue...");
    getchar();
}

void readDate(char date[]) {
    printf("Enter date (DD-MM-YYYY): ");
    readString(date, 20);

    if (strlen(date) == 0)
        strcpy(date, "Not specified");
}

/* ---------- FILE HANDLING ---------- */

void loadData(void) {
    FILE *fp;

    fp = fopen(CENTRE_FILE, "rb");
    if (fp != NULL) {
        centreCount = (int)fread(centres, sizeof(Centre), MAX, fp);
        fclose(fp);
    }

    fp = fopen(INVENTORY_FILE, "rb");
    if (fp != NULL) {
        inventoryCount = (int)fread(inventory, sizeof(Inventory), MAX, fp);
        fclose(fp);
    }

    fp = fopen(DISTRIBUTION_FILE, "rb");
    if (fp != NULL) {
        distributionCount = (int)fread(distributions,
                                      sizeof(Distribution), MAX, fp);
        fclose(fp);
    }

    fp = fopen(TRANSFER_FILE, "rb");
    if (fp != NULL) {
        transferCount = (int)fread(transfers, sizeof(Transfer), MAX, fp);
        fclose(fp);
    }

    int i;

    for (i = 0; i < centreCount; i++)
        if (centres[i].id >= nextCentreId)
            nextCentreId = centres[i].id + 1;

    for (i = 0; i < inventoryCount; i++)
        if (inventory[i].id >= nextItemId)
            nextItemId = inventory[i].id + 1;

    for (i = 0; i < distributionCount; i++)
        if (distributions[i].id >= nextDistributionId)
            nextDistributionId = distributions[i].id + 1;

    for (i = 0; i < transferCount; i++)
        if (transfers[i].id >= nextTransferId)
            nextTransferId = transfers[i].id + 1;
}

int saveFile(const char *filename, const void *data,
             size_t size, int count) {
    FILE *fp = fopen(filename, "wb");

    if (fp == NULL) {
        printf("Error saving file: %s\n", filename);
        return 0;
    }

    if (count > 0 && fwrite(data, size, count, fp) != (size_t)count) {
        fclose(fp);
        printf("Error writing file: %s\n", filename);
        return 0;
    }

    fclose(fp);
    return 1;
}

void saveAll(void) {
    saveFile(CENTRE_FILE, centres, sizeof(Centre), centreCount);
    saveFile(INVENTORY_FILE, inventory, sizeof(Inventory), inventoryCount);
    saveFile(DISTRIBUTION_FILE, distributions,
             sizeof(Distribution), distributionCount);
    saveFile(TRANSFER_FILE, transfers, sizeof(Transfer), transferCount);
}

/* ---------- SEARCH FUNCTIONS ---------- */

int findCentre(int id) {
    int i;

    for (i = 0; i < centreCount; i++)
        if (centres[i].id == id)
            return i;

    return -1;
}

int findItem(int id) {
    int i;

    for (i = 0; i < inventoryCount; i++)
        if (inventory[i].id == id)
            return i;

    return -1;
}

/* ---------- CENTRE MANAGEMENT ---------- */

void addCentre(void) {
    if (centreCount >= MAX) {
        printf("Centre storage is full!\n");
        return;
    }

    Centre c;

    c.id = nextCentreId++;

    printf("\nEnter Centre Name: ");
    readString(c.name, sizeof(c.name));

    printf("Enter Location: ");
    readString(c.location, sizeof(c.location));

    printf("Enter Contact Number: ");
    readString(c.contact, sizeof(c.contact));

    centres[centreCount++] = c;

    saveAll();

    printf("\nRelief Centre Registered Successfully!");
    printf("\nCentre ID: %d\n", c.id);
}

void displayCentres(void) {
    int i;

    printf("\n========== RELIEF CENTRES ==========\n");

    if (centreCount == 0) {
        printf("No centres registered.\n");
        return;
    }

    printf("%-8s %-25s %-25s %-15s\n",
           "ID", "NAME", "LOCATION", "CONTACT");

    for (i = 0; i < centreCount; i++) {
        printf("%-8d %-25s %-25s %-15s\n",
               centres[i].id,
               centres[i].name,
               centres[i].location,
               centres[i].contact);
    }
}

void searchCentre(void) {
    int id = readInt("Enter Centre ID: ");
    int index = findCentre(id);

    if (index == -1) {
        printf("Centre not found!\n");
        return;
    }

    printf("\nCentre ID : %d\n", centres[index].id);
    printf("Name      : %s\n", centres[index].name);
    printf("Location  : %s\n", centres[index].location);
    printf("Contact   : %s\n", centres[index].contact);
}

void updateCentre(void) {
    int id = readInt("Enter Centre ID to update: ");
    int index = findCentre(id);

    if (index == -1) {
        printf("Centre not found!\n");
        return;
    }

    printf("Enter New Name: ");
    readString(centres[index].name, sizeof(centres[index].name));

    printf("Enter New Location: ");
    readString(centres[index].location,
               sizeof(centres[index].location));

    printf("Enter New Contact: ");
    readString(centres[index].contact,
               sizeof(centres[index].contact));

    saveAll();

    printf("Centre updated successfully!\n");
}

/* ---------- INVENTORY MANAGEMENT ---------- */

void addInventory(void) {
    if (inventoryCount >= MAX) {
        printf("Inventory storage is full!\n");
        return;
    }

    Inventory item;

    item.centreId = readInt("Enter Centre ID: ");

    if (findCentre(item.centreId) == -1) {
        printf("Invalid Centre ID!\n");
        return;
    }

    printf("Enter Material Name: ");
    readString(item.name, sizeof(item.name));

    printf("Enter Category: ");
    readString(item.category, sizeof(item.category));

    item.quantity = readInt("Enter Quantity: ");
    item.minimumStock = readInt("Enter Minimum Stock Level: ");

    printf("Enter Priority (Critical/High/Normal): ");
    readString(item.priority, sizeof(item.priority));

    readDate(item.expiry);

    item.id = nextItemId++;

    inventory[inventoryCount++] = item;

    saveAll();

    printf("\nInventory Added Successfully!");
    printf("\nItem ID: %d\n", item.id);
}

void displayInventory(void) {
    int i;

    printf("\n================ INVENTORY DETAILS ================\n");

    if (inventoryCount == 0) {
        printf("No inventory records available.\n");
        return;
    }

    printf("%-6s %-8s %-20s %-12s %-8s %-12s %-12s\n",
           "ID", "Centre", "Material", "Category",
           "Quantity", "Priority", "Expiry");

    for (i = 0; i < inventoryCount; i++) {
        printf("%-6d %-8d %-20s %-12s %-8d %-12s %-12s\n",
               inventory[i].id,
               inventory[i].centreId,
               inventory[i].name,
               inventory[i].category,
               inventory[i].quantity,
               inventory[i].priority,
               inventory[i].expiry);
    }
}

void searchInventory(void) {
    int id = readInt("Enter Item ID: ");
    int index = findItem(id);

    if (index == -1) {
        printf("Item not found!\n");
        return;
    }

    printf("\nItem ID       : %d\n", inventory[index].id);
    printf("Centre ID     : %d\n", inventory[index].centreId);
    printf("Material Name : %s\n", inventory[index].name);
    printf("Category      : %s\n", inventory[index].category);
    printf("Quantity      : %d\n", inventory[index].quantity);
    printf("Minimum Stock : %d\n", inventory[index].minimumStock);
    printf("Priority      : %s\n", inventory[index].priority);
    printf("Expiry        : %s\n", inventory[index].expiry);
}

void updateInventory(void) {
    int id = readInt("Enter Item ID to update: ");
    int index = findItem(id);

    if (index == -1) {
        printf("Item not found!\n");
        return;
    }

    printf("Enter New Material Name: ");
    readString(inventory[index].name,
               sizeof(inventory[index].name));

    printf("Enter New Category: ");
    readString(inventory[index].category,
               sizeof(inventory[index].category));

    inventory[index].quantity = readInt("Enter New Quantity: ");

    inventory[index].minimumStock =
        readInt("Enter New Minimum Stock: ");

    printf("Enter New Priority: ");
    readString(inventory[index].priority,
               sizeof(inventory[index].priority));

    readDate(inventory[index].expiry);

    saveAll();

    printf("Inventory Updated Successfully!\n");
}

void deleteInventory(void) {
    int id = readInt("Enter Item ID to delete: ");
    int index = findItem(id);
    int i;

    if (index == -1) {
        printf("Item not found!\n");
        return;
    }

    for (i = 0; i < distributionCount; i++) {
        if (distributions[i].itemId == id) {
            printf("Cannot delete: distribution history exists.\n");
            return;
        }
    }

    for (i = 0; i < transferCount; i++) {
        if (transfers[i].itemId == id) {
            printf("Cannot delete: transfer history exists.\n");
            return;
        }
    }

    for (i = index; i < inventoryCount - 1; i++)
        inventory[i] = inventory[i + 1];

    inventoryCount--;

    saveAll();

    printf("Inventory Deleted Successfully!\n");
}

/* ---------- STOCK MONITORING ---------- */

void lowStockReport(void) {
    int i, found = 0;

    printf("\n========== LOW STOCK REPORT ==========\n");

    for (i = 0; i < inventoryCount; i++) {
        if (inventory[i].quantity <= inventory[i].minimumStock) {
            printf("Item: %s | Centre: %d | Stock: %d\n",
                   inventory[i].name,
                   inventory[i].centreId,
                   inventory[i].quantity);

            found = 1;
        }
    }

    if (!found)
        printf("No low-stock items found.\n");
}

void priorityReport(void) {
    int i;

    printf("\n========== PRIORITY REPORT ==========\n");

    for (i = 0; i < inventoryCount; i++) {
        printf("Item: %-20s | Priority: %s | Quantity: %d\n",
               inventory[i].name,
               inventory[i].priority,
               inventory[i].quantity);
    }
}

void expiryReport(void) {
    int i;

    printf("\n========== EXPIRY DATE REPORT ==========\n");

    for (i = 0; i < inventoryCount; i++) {
        if (strcmp(inventory[i].expiry, "Not specified") != 0) {
            printf("Item: %s | Expiry Date: %s\n",
                   inventory[i].name,
                   inventory[i].expiry);
        }
    }
}

/* ---------- DISTRIBUTION MANAGEMENT ---------- */

void distributeResource(void) {
    if (distributionCount >= MAX) {
        printf("Distribution history is full!\n");
        return;
    }

    int itemId = readInt("Enter Item ID: ");
    int index = findItem(itemId);

    if (index == -1) {
        printf("Invalid Item ID!\n");
        return;
    }

    int centreId = readInt("Enter Receiving Centre ID: ");

    if (findCentre(centreId) == -1) {
        printf("Invalid Receiving Centre!\n");
        return;
    }

    if (centreId != inventory[index].centreId) {
        printf("This item is not stored at the receiving centre.\n");
        return;
    }

    int quantity = readInt("Enter Distribution Quantity: ");

    if (quantity <= 0) {
        printf("Quantity must be greater than zero!\n");
        return;
    }

    if (quantity > inventory[index].quantity) {
        printf("Insufficient Stock!\n");
        return;
    }

    Distribution d;

    d.id = nextDistributionId++;
    d.itemId = itemId;
    d.centreId = centreId;
    d.quantity = quantity;

    readDate(d.date);

    inventory[index].quantity -= quantity;

    distributions[distributionCount++] = d;

    saveAll();

    printf("\nResource Distributed Successfully!\n");
    printf("Remaining Stock: %d\n", inventory[index].quantity);
}

/* ---------- RESOURCE TRANSFER ---------- */

void transferResource(void) {
    if (transferCount >= MAX) {
        printf("Transfer history is full!\n");
        return;
    }

    int itemId = readInt("Enter Source Item ID: ");
    int index = findItem(itemId);

    if (index == -1) {
        printf("Item not found!\n");
        return;
    }

    int source = inventory[index].centreId;

    int destination = readInt("Enter Destination Centre ID: ");

    if (findCentre(destination) == -1) {
        printf("Destination Centre does not exist!\n");
        return;
    }

    if (source == destination) {
        printf("Source and destination cannot be the same!\n");
        return;
    }

    int quantity = readInt("Enter Transfer Quantity: ");

    if (quantity <= 0 || quantity > inventory[index].quantity) {
        printf("Invalid quantity or insufficient stock!\n");
        return;
    }

    int i, destinationIndex = -1;

    for (i = 0; i < inventoryCount; i++) {
        if (inventory[i].centreId == destination &&
            strcmp(inventory[i].name, inventory[index].name) == 0) {
            destinationIndex = i;
            break;
        }
    }

    if (destinationIndex == -1 && inventoryCount >= MAX) {
        printf("Inventory storage is full!\n");
        return;
    }

    Transfer t;

    t.id = nextTransferId++;
    t.sourceCentre = source;
    t.destinationCentre = destination;
    t.itemId = itemId;
    t.quantity = quantity;

    readDate(t.date);

    inventory[index].quantity -= quantity;

    if (destinationIndex != -1) {
        inventory[destinationIndex].quantity += quantity;
    } else {
        Inventory newItem = inventory[index];

        newItem.id = nextItemId++;
        newItem.centreId = destination;
        newItem.quantity = quantity;

        inventory[inventoryCount++] = newItem;
    }

    transfers[transferCount++] = t;

    saveAll();

    printf("\nResource Transfer Completed Successfully!\n");
}

/* ---------- REPORTS ---------- */

void distributionReport(void) {
    int i;

    printf("\n========== DISTRIBUTION HISTORY ==========\n");

    if (distributionCount == 0) {
        printf("No distribution records available.\n");
        return;
    }

    for (i = 0; i < distributionCount; i++) {
        int itemIndex = findItem(distributions[i].itemId);

        printf("Distribution ID: %d\n",
               distributions[i].id);

        printf("Item ID: %d\n",
               distributions[i].itemId);

        if (itemIndex != -1)
            printf("Material: %s\n", inventory[itemIndex].name);

        printf("Centre ID: %d\n", distributions[i].centreId);
        printf("Quantity: %d\n", distributions[i].quantity);
        printf("Date: %s\n", distributions[i].date);

        printf("-----------------------------------\n");
    }
}

void transferReport(void) {
    int i;

    printf("\n========== TRANSFER HISTORY ==========\n");

    if (transferCount == 0) {
        printf("No transfer records available.\n");
        return;
    }

    for (i = 0; i < transferCount; i++) {
        printf("Transfer ID: %d\n", transfers[i].id);
        printf("Source Centre: %d\n", transfers[i].sourceCentre);
        printf("Destination Centre: %d\n",
               transfers[i].destinationCentre);
        printf("Item ID: %d\n", transfers[i].itemId);
        printf("Quantity: %d\n", transfers[i].quantity);
        printf("Date: %s\n", transfers[i].date);
        printf("-----------------------------------\n");
    }
}

void centreWiseReport(void) {
    int i, j;

    for (i = 0; i < centreCount; i++) {
        printf("\nCentre: %s (ID: %d)\n",
               centres[i].name, centres[i].id);

        printf("-----------------------------------\n");

        for (j = 0; j < inventoryCount; j++) {
            if (inventory[j].centreId == centres[i].id) {
                printf("%-20s Quantity: %d\n",
                       inventory[j].name,
                       inventory[j].quantity);
            }
        }
    }
}

/* ---------- SUBMENUS ---------- */

void centreMenu(void) {
    int choice;

    do {
        printf("\n========== CENTRE MANAGEMENT ==========\n");
        printf("1. Register Centre\n");
        printf("2. Display All Centres\n");
        printf("3. Search Centre\n");
        printf("4. Update Centre\n");
        printf("0. Back to Main Menu\n");

        choice = readInt("Enter Choice: ");

        switch (choice) {
            case 1: addCentre(); break;
            case 2: displayCentres(); break;
            case 3: searchCentre(); break;
            case 4: updateCentre(); break;
            case 0: break;
            default: printf("Invalid Choice!\n");
        }

        if (choice != 0)
            pauseScreen();

    } while (choice != 0);
}

void inventoryMenu(void) {
    int choice;

    do {
        printf("\n========== INVENTORY MANAGEMENT ==========\n");
        printf("1. Add Inventory\n");
        printf("2. Display Inventory\n");
        printf("3. Search Inventory\n");
        printf("4. Update Inventory\n");
        printf("5. Delete Inventory\n");
        printf("0. Back to Main Menu\n");

        choice = readInt("Enter Choice: ");

        switch (choice) {
            case 1: addInventory(); break;
            case 2: displayInventory(); break;
            case 3: searchInventory(); break;
            case 4: updateInventory(); break;
            case 5: deleteInventory(); break;
            case 0: break;
            default: printf("Invalid Choice!\n");
        }

        if (choice != 0)
            pauseScreen();

    } while (choice != 0);
}

void reportMenu(void) {
    int choice;

    do {
        printf("\n========== REPORT MANAGEMENT ==========\n");
        printf("1. Low Stock Report\n");
        printf("2. Priority Report\n");
        printf("3. Expiry Report\n");
        printf("4. Distribution Report\n");
        printf("5. Transfer Report\n");
        printf("6. Centre-wise Inventory Report\n");
        printf("0. Back to Main Menu\n");

        choice = readInt("Enter Choice: ");

        switch (choice) {
            case 1: lowStockReport(); break;
            case 2: priorityReport(); break;
            case 3: expiryReport(); break;
            case 4: distributionReport(); break;
            case 5: transferReport(); break;
            case 6: centreWiseReport(); break;
            case 0: break;
            default: printf("Invalid Choice!\n");
        }

        if (choice != 0)
            pauseScreen();

    } while (choice != 0);
}

/* ---------- MAIN FUNCTION ---------- */

int main(void) {
    int choice;

    loadData();

    printf("\n");
    printf("====================================================\n");
    printf(" DISASTER RELIEF INVENTORY AND RESOURCE MANAGEMENT\n");
    printf("====================================================\n");

    do {
        printf("\n=============== MAIN MENU ===============\n");

        printf("1. Centre Management\n");
        printf("2. Inventory Management\n");
        printf("3. Resource Distribution\n");
        printf("4. Resource Transfer\n");
        printf("5. Reports and Monitoring\n");
        printf("6. View All Centres\n");
        printf("7. View All Inventory\n");
        printf("0. Exit\n");

        printf("=========================================\n");

        choice = readInt("Enter Your Choice: ");

        switch (choice) {

            case 1:
                centreMenu();
                break;

            case 2:
                inventoryMenu();
                break;

            case 3:
                distributeResource();
                pauseScreen();
                break;

            case 4:
                transferResource();
                pauseScreen();
                break;

            case 5:
                reportMenu();
                break;

            case 6:
                displayCentres();
                pauseScreen();
                break;

            case 7:
                displayInventory();
                pauseScreen();
                break;

            case 0:
                saveAll();
                printf("\nData Saved Successfully!\n");
                printf("Thank You for Using the System!\n");
                break;

            default:
                printf("Invalid Choice! Try Again.\n");
        }

    } while (choice != 0);

    return 0;
}
