#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 5

char products[MAX_ITEMS][50] = {"Bread", "Milk", "Eggs", "Juice", "Butter"};
int quantities[MAX_ITEMS] = {10, 20, 30, 15, 25};
float prices[MAX_ITEMS] = {100.0, 150.0, 12.0, 200.0, 250.0};

int cartQuantities[MAX_ITEMS] = {0};
float totalBill = 0.0;

char customerName[50];
char customerCNIC[20];

void enterCustomerInfo();
void displayInventory();
void addItemToCart();
void displayTotalBill();
void showInvoice();

int main() {
    int choice;
    do {
        printf("\n=== Supermarket Billing System ===\n");
        printf("1. Enter Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Display Total Bill\n");
        printf("5. Show Invoice\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                enterCustomerInfo();
                break;
            case 2:
                displayInventory();
                break;
            case 3:
                addItemToCart();
                break;
            case 4:
                displayTotalBill();
                break;
            case 5:
                showInvoice();
                break;
            case 6:
                printf("Exiting system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while(choice != 6);

    return 0;
}

void enterCustomerInfo() {
    printf("\nEnter customer name: ");
    scanf(" %[^\n]", customerName);  
    printf("Enter CNIC number: ");
    scanf(" %[^\n]", customerCNIC);
    printf("\nCustomer info recorded successfully.\n");
}

void displayInventory() {
    printf("\n=== Inventory ===\n");
    printf("Product\t\tPrice\tQuantity\n");
    for(int i = 0; i < MAX_ITEMS; i++) {
        printf("%-10s\t%.2f\t%d\n", products[i], prices[i], quantities[i]);
    }
}

void addItemToCart() {
    int itemNo, qty;
    displayInventory();
    printf("\nEnter product number (1-%d): ", MAX_ITEMS);
    scanf("%d", &itemNo);
    itemNo--;  
    if(itemNo < 0 || itemNo >= MAX_ITEMS) {
        printf("Invalid product number.\n");
        return;
    }

    printf("Enter quantity to buy: ");
    scanf("%d", &qty);

    if(qty > quantities[itemNo]) {
        printf("Not enough stock available!\n");
    } else {
        cartQuantities[itemNo] += qty;
        quantities[itemNo] -= qty;  
        totalBill += qty * prices[itemNo];
        printf("Item added to cart successfully.\n");
    }
}

void displayTotalBill() {
    char code[20];
    float discount = 0.0;
    printf("\nYour total bill: %.2f PKR\n", totalBill);

    printf("Do you have a promocode? (yes/no): ");
    char ans[5];
    scanf("%s", ans);
    if(strcmp(ans, "yes") == 0) {
        printf("Enter promocode: ");
        scanf("%s", code);
        if(strcmp(code, "Eid2025") == 0) {
            discount = 0.25 * totalBill;
            totalBill -= discount;
            printf("Discount of 25%% applied! You saved %.2f PKR\n", discount);
        } else {
            printf("Invalid promocode.\n");
        }
    }
    printf("Final total: %.2f PKR\n", totalBill);
}

void showInvoice() {
    printf("\n=== INVOICE ===\n");
    printf("Customer Name: %s\n", customerName);
    printf("CNIC: %s\n", customerCNIC);
    printf("\nItems Purchased:\n");
    printf("Product\tQty\tPrice\tTotal\n");
    for(int i = 0; i < MAX_ITEMS; i++) {
        if(cartQuantities[i] > 0) {
            printf("%-10s\t%d\t%.2f\t%.2f\n",
                   products[i],
                   cartQuantities[i],
                   prices[i],
                   cartQuantities[i] * prices[i]);
        }
    }
    printf("\nFinal Bill: %.2f PKR\n", totalBill);
    printf("========================\n");
}

