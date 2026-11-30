#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 20 
#define MAX_CART  50  
char  names[MAX_ITEMS][30] = {
    "Veg Sandwich", "Samosa", "Masala Dosa", "Veg Biryani", "Chole Bhature",
    "Tea", "Coffee", "Cold Drink", "Pav Bhaji", "Brownie"
};
float prices[MAX_ITEMS] = {30, 15, 50, 70, 60, 10, 20, 25, 55, 40};
int   stock[MAX_ITEMS]  = {20, 40, 15, 12, 10, 60, 50, 30, 12, 8};
int   sold[MAX_ITEMS]   = {0};
int   itemCount = 10;
int cartItem[MAX_CART];
int cartQty[MAX_CART]; 
int cartCount = 0;
int   totalOrders  = 0;
float totalRevenue = 0;
int   tokenNo      = 100;
void showMenu() {
    int i;
    printf("\n=========== CANTEEN MENU ===========\n");
    printf("ID   Item                 Price   Stock\n");
    printf("------------------------------------\n");
    for (i = 0; i < itemCount; i++) {
        printf("%-4d %-20s %5.2f   ", i + 1, names[i], prices[i]);
        if (stock[i] == 0)
            printf("SOLD OUT\n");
        else
            printf("%d\n", stock[i]);
    }
    printf("====================================\n");
}
void addToCart() {
    int id, qty, i, found = -1;

    showMenu();
    printf("Enter item ID: ");
    scanf("%d", &id);

    if (id < 1 || id > itemCount) {
        printf("Invalid item ID!\n");
        return;
    }
    id = id - 1;

    printf("Enter quantity: ");
    scanf("%d", &qty);

    if (qty <= 0) {
        printf("Quantity must be greater than 0!\n");
        return;
    }
    for (i = 0; i < cartCount; i++) {
        if (cartItem[i] == id) {
            found = i;
            break;
        }
    }

    int alreadyInCart = 0;
    if (found != -1)
        alreadyInCart = cartQty[found];

    if (qty + alreadyInCart > stock[id]) {
        printf("Sorry! Only %d %s available.\n", stock[id] - alreadyInCart, names[id]);
        return;
    }

    if (found != -1) {
        cartQty[found] += qty;      
    } else {
        cartItem[cartCount] = id; 
        cartQty[cartCount] = qty;
        cartCount++;
    }
    printf("%d x %s added to cart.\n", qty, names[id]);
}

float calculateSubtotal() {
    int i;
    float sum = 0;
    for (i = 0; i < cartCount; i++) {
        sum = sum + prices[cartItem[i]] * cartQty[i];
    }
    return sum;
}

void viewCart() {
    int i;
    if (cartCount == 0) {
        printf("\nYour cart is empty.\n");
        return;
    }
    printf("\n--------------- YOUR CART ---------------\n");
    printf("No  Item                 Qty  Price   Total\n");
    for (i = 0; i < cartCount; i++) {
        int id = cartItem[i];
        printf("%-3d %-20s %3d  %5.2f  %6.2f\n", i + 1, names[id],
               cartQty[i], prices[id], prices[id] * cartQty[i]);
    }
    printf("-----------------------------------------\n");
    printf("Subtotal: Rs. %.2f\n", calculateSubtotal());
}

void removeFromCart() {
    int n, i;

    if (cartCount == 0) {
        printf("Cart is empty!\n");
        return;
    }
    viewCart();
    printf("Enter cart number to remove: ");
    scanf("%d", &n);

    if (n < 1 || n > cartCount) {
        printf("Invalid number!\n");
        return;
    }

    
    for (i = n - 1; i < cartCount - 1; i++) {
        cartItem[i] = cartItem[i + 1];
        cartQty[i]  = cartQty[i + 1];
    }
    cartCount--;
    printf("Item removed from cart.\n");
}

void checkout() {
    int i;
    char student;
    float subtotal, discount = 0, gst, total, cash, change;

    if (cartCount == 0) {
        printf("Cart is empty! Add items first.\n");
        return;
    }

    viewCart();
    subtotal = calculateSubtotal();

    printf("Are you a student with ID card? (y/n): ");
    scanf(" %c", &student);
    if (student == 'y' || student == 'Y') {
        discount = subtotal * 0.10;
        printf("Student discount of 10%% applied!\n");
    }

    if (subtotal >= 300) {
        discount = discount + subtotal * 0.05;
        printf("Bulk order discount of 5%% applied!\n");
    }

    gst   = (subtotal - discount) * 0.05;
    total = subtotal - discount + gst;

   
    printf("\nTotal amount to pay: Rs. %.2f\n", total);
    printf("Enter cash received: Rs. ");
    scanf("%f", &cash);
    while (cash < total) {
        printf("Not enough! Please give at least Rs. %.2f: ", total);
        scanf("%f", &cash);
    }
    change = cash - total;


    tokenNo++;
    printf("\n==========================================\n");
    printf("            SMART CANTEEN BILL\n");
    printf("==========================================\n");
    printf("Token No: %d\n", tokenNo);
    printf("------------------------------------------\n");
    for (i = 0; i < cartCount; i++) {
        int id = cartItem[i];
        printf("%-18s %2d x %5.2f = %7.2f\n", names[id],
               cartQty[i], prices[id], prices[id] * cartQty[i]);
    }
    printf("------------------------------------------\n");
    printf("Subtotal   : %8.2f\n", subtotal);
    printf("Discount   : %8.2f\n", discount);
    printf("GST (5%%)   : %8.2f\n", gst);
    printf("TOTAL      : %8.2f\n", total);
    printf("Cash paid  : %8.2f\n", cash);
    printf("Change     : %8.2f\n", change);
    printf("==========================================\n");
    printf("   Thank you! Please collect your order.\n");

    for (i = 0; i < cartCount; i++) {
        int id = cartItem[i];
        stock[id] = stock[id] - cartQty[i];
        sold[id]  = sold[id] + cartQty[i];
        if (stock[id] <= 5) {
            printf("[ALERT] Low stock for %s: only %d left!\n", names[id], stock[id]);
        }
    }
    totalOrders++;
    totalRevenue = totalRevenue + total;
    cartCount = 0; 
}

void salesReport() {
    int i, best = -1;

    printf("\n========== SALES REPORT ==========\n");
    printf("Total orders  : %d\n", totalOrders);
    printf("Total revenue : Rs. %.2f\n", totalRevenue);
    printf("----------------------------------\n");
    printf("Item                 Sold\n");
    for (i = 0; i < itemCount; i++) {
        printf("%-20s %d\n", names[i], sold[i]);
        if (sold[i] > 0 && (best == -1 || sold[i] > sold[best])) {
            best = i;
        }
    }
    if (best != -1)
        printf("----------------------------------\nBest seller: %s (%d sold)\n", names[best], sold[best]);
}

void adminPanel() {
    char password[30];
    int choice;

    printf("Enter admin password: ");
    scanf("%s", password);

    if (strcmp(password, "admin123") != 0) {
        printf("Wrong password! Access denied.\n");
        return;
    }

    do {
        printf("\n--- ADMIN PANEL ---\n");
        printf("1. Add new item\n");
        printf("2. Restock an item\n");
        printf("3. View sales report\n");
        printf("0. Back\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            if (itemCount >= MAX_ITEMS) {
                printf("Menu is full!\n");
            } else {
                printf("Enter item name (no spaces, use _): ");
                scanf("%s", names[itemCount]);
                printf("Enter price: ");
                scanf("%f", &prices[itemCount]);
                printf("Enter stock: ");
                scanf("%d", &stock[itemCount]);
                sold[itemCount] = 0;
                itemCount++;
                printf("Item added successfully!\n");
            }
        }
        else if (choice == 2) {
            int id, qty;
            showMenu();
            printf("Enter item ID to restock: ");
            scanf("%d", &id);
            if (id < 1 || id > itemCount) {
                printf("Invalid ID!\n");
            } else {
                printf("Enter quantity to add: ");
                scanf("%d", &qty);
                if (qty > 0) {
                    stock[id - 1] += qty;
                    printf("Stock updated!\n");
                }
            }
        }
        else if (choice == 3) {
            salesReport();
        }
    } while (choice != 0);
}

int main() {
    int choice;

    printf("*****************************************\n");
    printf("*    WELCOME TO SMART CANTEEN SYSTEM    *\n");
    printf("*****************************************\n");

    do {
        printf("\n------------ MAIN MENU ------------\n");
        printf("1. View Menu\n");
        printf("2. Add Item to Cart\n");
        printf("3. View Cart\n");
        printf("4. Remove Item from Cart\n");
        printf("5. Checkout and Print Bill\n");
        printf("6. Admin Panel\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: showMenu();        break;
            case 2: addToCart();       break;
            case 3: viewCart();        break;
            case 4: removeFromCart();  break;
            case 5: checkout();        break;
            case 6: adminPanel();      break;
            case 0: printf("Thank you! Goodbye.\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (choice != 0);

    return 0;
}
