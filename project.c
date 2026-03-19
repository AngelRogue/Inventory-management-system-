#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 100

struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
};

struct Product inventory[MAX_ITEMS];
int item_count = 0;
int next_id = 1001; 

void addProduct() {
    if (item_count >= MAX_ITEMS) {
        printf("\nError: Inventory full!\n");
        return;
    }

    inventory[item_count].id = next_id++;
    
    printf("\nEnter Product Name: ");
    scanf(" %[^\n]", inventory[item_count].name);
    
    printf("Enter Quantity: ");
    scanf("%d", &inventory[item_count].quantity);
    
    printf("Enter Price: ");
    scanf("%f", &inventory[item_count].price);

    item_count++;
    printf("\nProduct added successfully! (ID: %d)\n", inventory[item_count-1].id);
}

void displayAll() {
    int i;
    if (item_count == 0) {
        printf("\nNo products found in inventory.\n");
        return;
    }

    printf("\n%-10s %-20s %-10s %-10s\n", "ID", "Name", "Qty", "Price");
    printf("--------------------------------------------------\n");
    for (i = 0; i < item_count; i++) {
        printf("%-10d %-20s %-10d %-10.2f\n", 
               inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

void updateProduct() {
    int id, choice, found = 0, i;
    printf("\nEnter Product ID to update: ");
    scanf("%d", &id);

    for (i = 0; i < item_count; i++) {
        if (inventory[i].id == id) {
            found = 1;
            printf("\nUpdating %s:\n1. Update Qty\n2. Update Price\n3. Update All\nChoice: ", inventory[i].name);
            scanf("%d", &choice);

            if (choice == 1 || choice == 3) {
                printf("Enter New Qty: ");
                scanf("%d", &inventory[i].quantity);
            }
            if (choice == 2 || choice == 3) {
                printf("Enter New Price: ");
                scanf("%f", &inventory[i].price);
            }
            printf("Product updated!\n");
            break;
        }
    }
    if (!found) printf("Product ID not found!\n");
}

void deleteProduct() {
    int id, found = 0, i, j;
    char confirm;
    printf("\nEnter Product ID to delete: ");
    scanf("%d", &id);

    for (i = 0; i < item_count; i++) {
        if (inventory[i].id == id) {
            found = 1;
            printf("Are you sure you want to delete %s? (y/n): ", inventory[i].name);
            scanf(" %c", &confirm);

            if (confirm == 'y' || confirm == 'Y') {
                for (j = i; j < item_count - 1; j++) {
                    inventory[j] = inventory[j + 1];
                }
                item_count--;
                printf("Product deleted!\n");
            } else {
                printf("Delete cancelled.\n");
            }
            break;
        }
    }
    if (!found) printf("Product not found!\n");
}

int main() {
    int choice;

    do {
        printf("\n===== INVENTORY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Product\n");
        printf("2. Display All\n");
        printf("3. Update Product\n");
        printf("4. Delete Product\n");
        printf("5. Exit\n");
        printf("Enter choice (1-5): ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            while(getchar() != '\n'); 
            continue;
        }

        switch (choice) {
            case 1: addProduct(); break;
            case 2: displayAll(); break;
            case 3: updateProduct(); break;
            case 4: deleteProduct(); break;
            case 5: printf("Exiting system...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 5);

    return 0;
}

