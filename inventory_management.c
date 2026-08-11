#include <stdio.h>
#include <string.h>

#define MAX 100

struct Product {
    int id;
    char name[50];
    float price;
    int qty;
};

struct Request {
    int id;
    int qty;
};

struct Product products[MAX];
int n = 0;
struct Request queue[MAX];
int front = 0;
int count = 0;   /* number of items currently in queue */

/* ---------- Helper: safe integer input ---------- */
int readInt(const char *prompt) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF); /* clear rest of line */
            return value;
        } else {
            printf("Invalid input. Please enter a valid number.\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF); /* clear bad input */
        }
    }
}

/* ---------- Helper: safe float input ---------- */
float readFloat(const char *prompt) {
    float value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%f", &value) == 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            return value;
        } else {
            printf("Invalid input. Please enter a valid number.\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }
    }
}

/* ---------- Helper: safe string input ---------- */
void readString(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    if (scanf(" %49[^\n]", buffer) != 1) {
        buffer[0] = '\0';
    }
    /* clear any leftover characters if input was longer than buffer */
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    (void)size;
}

/* ---------- Queue operations (circular buffer, no overflow) ---------- */
void enqueue(int id, int qty) {
    if (count == MAX) {
        printf("Restock queue is full. Cannot add more requests.\n");
        return;
    }
    int rear = (front + count) % MAX;
    queue[rear].id = id;
    queue[rear].qty = qty;
    count++;
    printf("Restock request added for Product ID %d\n", id);
}

void dequeue() {
    if (count == 0) {
        printf("No restock requests pending.\n");
        return;
    }
    int id = queue[front].id;
    int qty = queue[front].qty;
    front = (front + 1) % MAX;
    count--;

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (products[i].id == id) {
            products[i].qty = products[i].qty + qty;
            printf("Product ID %d restocked. New Quantity = %d\n", id, products[i].qty);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Note: Product ID %d no longer exists in inventory (request discarded).\n", id);
    }
}

void showQueue() {
    if (count == 0) {
        printf("No restock requests pending.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        int idx = (front + i) % MAX;
        printf("Product ID %d needs %d more units\n", queue[idx].id, queue[idx].qty);
    }
}

/* ---------- Find product index by ID (returns -1 if not found) ---------- */
int findProductIndex(int id) {
    for (int i = 0; i < n; i++) {
        if (products[i].id == id)
            return i;
    }
    return -1;
}

/* ---------- Add Product (checks for duplicates, prevents overflow) ---------- */
void addProduct() {
    printf("--- Add New Product ---\n");

    if (n >= MAX) {
        printf("Inventory full. Cannot add more products.\n");
        return;
    }

    int id = readInt("Enter Product ID (number): ");

    int pos = findProductIndex(id);
    if (pos != -1) {
        printf("Product with ID %d already exists (Name: %s).\n", id, products[pos].name);
        int extraQty = readInt("Enter Quantity to ADD to existing stock: ");
        if (extraQty < 0) {
            printf("Quantity cannot be negative. Operation cancelled.\n");
            return;
        }
        products[pos].qty += extraQty;
        printf("Quantity updated. New Quantity = %d\n", products[pos].qty);
        return;
    }

    struct Product p;
    p.id = id;
    readString("Enter Product Name (text): ", p.name, sizeof(p.name));
    p.price = readFloat("Enter Price (e.g. 499.50): ");
    p.qty = readInt("Enter Quantity in Stock (number): ");

    if (p.price < 0 || p.qty < 0) {
        printf("Price/Quantity cannot be negative. Product not added.\n");
        return;
    }

    products[n] = p;
    n++;
    printf("Product added successfully.\n");
}

/* ---------- Delete Product (handles duplicate-safe search, warns if not found) ---------- */
void deleteProduct() {
    printf("--- Delete Product ---\n");
    int id = readInt("Enter Product ID to delete: ");

    int pos = findProductIndex(id);
    if (pos == -1) {
        printf("Product not found.\n");
        return;
    }

    for (int i = pos; i < n - 1; i++) {
        products[i] = products[i + 1];
    }
    n--;
    printf("Product deleted successfully.\n");
}

/* ---------- Update Stock ---------- */
void updateStock() {
    printf("--- Update Stock Quantity ---\n");
    int id = readInt("Enter Product ID to update: ");

    int pos = findProductIndex(id);
    if (pos == -1) {
        printf("Product not found.\n");
        return;
    }

    int qty = readInt("Enter New Quantity: ");
    if (qty < 0) {
        printf("Quantity cannot be negative. Update cancelled.\n");
        return;
    }

    products[pos].qty = qty;
    if (qty < 5) {
        printf("Warning: Stock is low (below 5).\n");
        enqueue(id, 10);
    }
}

/* ---------- Sort by ID ---------- */
void sortById() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (products[j].id > products[j + 1].id) {
                struct Product temp = products[j];
                products[j] = products[j + 1];
                products[j + 1] = temp;
            }
        }
    }
}

/* ---------- Binary Search ---------- */
int binarySearch(int id) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (products[mid].id == id)
            return mid;
        else if (products[mid].id < id)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

void searchProduct() {
    if (n == 0) {
        printf("No products in inventory.\n");
        return;
    }
    sortById();
    printf("--- Search Product by ID ---\n");
    int id = readInt("Enter Product ID to search: ");

    int pos = binarySearch(id);
    if (pos == -1) {
        printf("Product not found.\n");
    } else {
        printf("Found -> ID: %d | Name: %s | Price: %.2f | Quantity: %d\n",
               products[pos].id, products[pos].name, products[pos].price, products[pos].qty);
    }
}

/* ---------- Display ---------- */
void display() {
    printf("--- All Products ---\n");
    if (n == 0) {
        printf("No products in inventory.\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        printf("ID: %d | Name: %s | Price: %.2f | Quantity: %d\n",
               products[i].id, products[i].name, products[i].price, products[i].qty);
    }
}

int main() {
    int choice;

    printf("========================================\n");
    printf("     INVENTORY MANAGEMENT SYSTEM\n");
    printf("========================================\n");

    while (1) {
        printf("\n----- MENU -----\n");
        printf("1. Add Product\n");
        printf("2. Delete Product\n");
        printf("3. Update Stock Quantity\n");
        printf("4. Search Product by ID (Binary Search)\n");
        printf("5. Sort Products by ID\n");
        printf("6. Display All Products\n");
        printf("7. Show Pending Restock Requests\n");
        printf("8. Process Next Restock Request\n");
        printf("9. Exit\n");

        choice = readInt("Enter your choice (1-9): ");

        if (choice == 1)
            addProduct();
        else if (choice == 2)
            deleteProduct();
        else if (choice == 3)
            updateStock();
        else if (choice == 4)
            searchProduct();
        else if (choice == 5) {
            sortById();
            printf("Products sorted by ID.\n");
        }
        else if (choice == 6)
            display();
        else if (choice == 7)
            showQueue();
        else if (choice == 8)
            dequeue();
        else if (choice == 9) {
            printf("Exiting program. Goodbye!\n");
            break;
        }
        else
            printf("Invalid choice. Please enter a number between 1 and 9.\n");
    }

    return 0;
}