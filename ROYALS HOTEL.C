#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ===========================
// STRUCTURE DEFINITIONS
// ===========================
typedef struct {
    int id;
    char name[30];
    float price;
    char category[20];
} MenuItem;

typedef struct {
    int id;
    char name[30];
    char phone[15];
    int isBusy;  // 0 = available, 1 = busy
} Worker;

typedef struct {
    char username[30];
} User;

typedef struct {
    MenuItem item;
    int quantity;
    float total;
} Order;

// ===========================
// GLOBAL VARIABLES
// ===========================
#define MAX_ITEMS 20
#define MAX_WORKERS 10
MenuItem menu[MAX_ITEMS];
Worker workers[MAX_WORKERS];
int menuCount = 0;
int workerCount = 0;
User currentUser;  // store the logged-in username

// ===========================
// FUNCTION DECLARATIONS
// ===========================
void showWelcome();
void login();
void loadMenu();
void loadWorkers();
void showCategories();
void showItemsByCategory(const char *category);
void placeOrder();
void generateBill(Order orders[], int orderCount, const char *username);
Worker* getAvailableWorker();
void markWorkerFree(Worker *worker);

// ===========================
// FUNCTION IMPLEMENTATIONS
// ===========================

void showWelcome() {
    printf("============================================\n");
    printf("          🌟 ROYAL'S HOTEL 🌟\n");
    printf("============================================\n");
    printf("     Welcome to Royal's Hotel Ordering System\n");
    printf("============================================\n\n");
}

void login() {
    printf("\n--- CUSTOMER LOGIN ---\n");
    printf("Enter your name: ");
    scanf("%s", currentUser.username);
    printf("\nWelcome, %s! You are now logged in to Royal's Hotel.\n\n", currentUser.username);
}

void loadMenu() {
    menuCount = 8;
    MenuItem temp[] = {
        {1, "Idli", 30, "Breakfast"},
        {2, "Dosa", 40, "Breakfast"},
        {3, "Pongal", 50, "Breakfast"},
        {4, "Veg Meals", 120, "Lunch"},
        {5, "Chicken Biryani", 180, "Lunch"},
        {6, "Tea", 15, "Snacks"},
        {7, "Samosa", 20, "Snacks"},
        {8, "Chapathi", 60, "Dinner"}
    };
    for (int i = 0; i < menuCount; i++) {
        menu[i] = temp[i];
    }
}

void loadWorkers() {
    workerCount = 5;
    Worker temp[] = {
        {1, "Charan", "9876543210", 0},
        {2, "Ravi", "9876501234", 0},
        {3, "Manoj", "9856423789", 0},
        {4, "Sneha", "9876547890", 0},
        {5, "Priya", "9998877665", 0}
    };
    for (int i = 0; i < workerCount; i++) {
        workers[i] = temp[i];
    }
}

void showCategories() {
    printf("\n--- MENU CATEGORIES ---\n");
    printf("1. Breakfast\n");
    printf("2. Lunch\n");
    printf("3. Snacks\n");
    printf("4. Dinner\n");
    printf("5. Logout / Exit\n");
}

void showItemsByCategory(const char *category) {
    printf("\n--- %s MENU ---\n", category);
    for (int i = 0; i < menuCount; i++) {
        if (strcmp(menu[i].category, category) == 0) {
            printf("%d. %s - ₹%.2f\n", menu[i].id, menu[i].name, menu[i].price);
        }
    }
}

Worker* getAvailableWorker() {
    for (int i = 0; i < workerCount; i++) {
        if (workers[i].isBusy == 0)
            return &workers[i];
    }
    return NULL;
}

void markWorkerFree(Worker *worker) {
    if (worker != NULL)
        worker->isBusy = 0;
}

void placeOrder() {
    int choice, qty;
    char category[20];
    int orderCount = 0;
    Order orders[10];

    while (1) {
        showCategories();
        printf("\nEnter category choice: ");
        scanf("%d", &choice);

        if (choice == 5) {
            printf("\nLogging out... Goodbye, %s!\n", currentUser.username);
            break;
        }

        switch (choice) {
            case 1: strcpy(category, "Breakfast"); break;
            case 2: strcpy(category, "Lunch"); break;
            case 3: strcpy(category, "Snacks"); break;
            case 4: strcpy(category, "Dinner"); break;
            default: printf("Invalid choice.\n"); continue;
        }

        showItemsByCategory(category);

        int itemId;
        printf("\nEnter item ID to order (0 to go back): ");
        scanf("%d", &itemId);
        if (itemId == 0) continue;

        printf("Enter quantity: ");
        scanf("%d", &qty);

        // Find the item
        for (int i = 0; i < menuCount; i++) {
            if (menu[i].id == itemId) {
                orders[orderCount].item = menu[i];
                orders[orderCount].quantity = qty;
                orders[orderCount].total = menu[i].price * qty;
                orderCount++;
                printf("\nAdded %d x %s to order.\n", qty, menu[i].name);
                break;
            }
        }

        Worker *w = getAvailableWorker();
        if (w != NULL) {
            printf("\nNotified worker: %s (Bench %d) — Phone: %s\n",
                   w->name, w->id, w->phone);
            w->isBusy = 1;
        } else {
            printf("\nNo workers available! Please wait.\n");
        }

        printf("\nPress 1 to place another order, 0 to generate bill: ");
        int cont;
        scanf("%d", &cont);
        if (cont == 0) {
            generateBill(orders, orderCount, currentUser.username);
            markWorkerFree(w);
            break;
        }
    }
}

void generateBill(Order orders[], int orderCount, const char *username) {
    float total = 0;
    printf("\n================ BILL ================\n");
    printf("Customer Name : %s\n", username);
    printf("Hotel Name    : ROYAL'S HOTEL\n");
    printf("======================================\n");
    for (int i = 0; i < orderCount; i++) {
        printf("%s x%d - ₹%.2f\n", orders[i].item.name,
               orders[i].quantity, orders[i].total);
        total += orders[i].total;
    }
    printf("--------------------------------------\n");
    printf("TOTAL: ₹%.2f\n", total);
    printf("======================================\n");
    printf("Thank you, %s, for dining with us at ROYAL'S HOTEL!\n", username);
    printf("======================================\n\n");
}

// ===========================
// MAIN FUNCTION
// ===========================
int main() {
    showWelcome();
    loadMenu();
    loadWorkers();

    login();
    placeOrder();

    printf("\nExiting system... Goodbye!\n");
    return 0;
}

