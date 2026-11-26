#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <cctype>

using namespace std;

// -------------------- DATA MODEL --------------------
struct Item {
    int id{};
    string name;
    string category;
    double price{};
    int quantity{};
    int minStock{};
};

vector<Item> inventory;

// -------------------- INPUT HELPERS --------------------
int readInt(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);
        stringstream ss(line);
        int value;
        char extra;
        if ((ss >> value) && !(ss >> extra)) return value;
        cout << "Invalid input. Please enter a whole number.\n";
    }
}

double readDouble(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);
        stringstream ss(line);
        double value;
        char extra;
        if ((ss >> value) && !(ss >> extra) && value >= 0) return value;
        cout << "Invalid input. Please enter a non-negative number.\n";
    }
}

string readText(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

bool validText(const string& value) {
    return !value.empty() && value.find('|') == string::npos;
}

// -------------------- FILE HANDLING --------------------
void saveInventory() {
    ofstream file("inventory.txt");
    if (!file) {
        cout << "Error: Could not save inventory.txt\n";
        return;
    }

    for (const Item& item : inventory) {
        file << item.id << '|'
             << item.name << '|'
             << item.category << '|'
             << item.price << '|'
             << item.quantity << '|'
             << item.minStock << '\n';
    }
}

void loadInventory() {
    ifstream file("inventory.txt");
    if (!file) return; // First run: file may not exist.

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        Item item;
        string idText, priceText, quantityText, minStockText;

        if (!getline(ss, idText, '|') ||
            !getline(ss, item.name, '|') ||
            !getline(ss, item.category, '|') ||
            !getline(ss, priceText, '|') ||
            !getline(ss, quantityText, '|') ||
            !getline(ss, minStockText)) {
            continue;
        }

        try {
            size_t p1, p2, p3, p4;
            item.id = stoi(idText, &p1);
            item.price = stod(priceText, &p2);
            item.quantity = stoi(quantityText, &p3);
            item.minStock = stoi(minStockText, &p4);

            if (p1 != idText.size() || p2 != priceText.size() ||
                p3 != quantityText.size() || p4 != minStockText.size() ||
                item.id <= 0 || item.price < 0 ||
                item.quantity < 0 || item.minStock < 0 ||
                !validText(item.name) || !validText(item.category)) {
                continue;
            }

            bool duplicate = false;
            for (const Item& existing : inventory) {
                if (existing.id == item.id) {
                    duplicate = true;
                    break;
                }
            }
            if (!duplicate) inventory.push_back(item);
        } catch (...) {
            // Ignore malformed records and continue loading.
        }
    }
}

// -------------------- COMMON INVENTORY FUNCTIONS --------------------
int findIndexById(int id) {
    for (int i = 0; i < static_cast<int>(inventory.size()); ++i) {
        if (inventory[i].id == id) return i;
    }
    return -1;
}

void printTableHeader() {
    cout << left << setw(8) << "ID"
         << setw(20) << "Name"
         << setw(16) << "Category"
         << right << setw(12) << "Price"
         << setw(10) << "Quantity"
         << setw(12) << "Min.Stock" << '\n';
    cout << string(78, '-') << '\n';
}

void displayItem(const Item& item) {
    cout << left << setw(8) << item.id
         << setw(20) << item.name.substr(0, 19)
         << setw(16) << item.category.substr(0, 15)
         << right << setw(12) << fixed << setprecision(2) << item.price
         << setw(10) << item.quantity
         << setw(12) << item.minStock << '\n';
}

void displayAllItems() {
    if (inventory.empty()) {
        cout << "\nInventory is empty.\n";
        return;
    }
    cout << "\n---------------- INVENTORY ----------------\n";
    printTableHeader();
    for (const Item& item : inventory) displayItem(item);
}

// -------------------- MODULE 1: ITEM ADD / UPDATE / DELETE --------------------
void addItem() {
    cout << "\n--- ADD NEW ITEM ---\n";
    Item item;
    item.id = readInt("Enter item ID: ");

    if (item.id <= 0) {
        cout << "Item ID must be greater than zero.\n";
        return;
    }
    if (findIndexById(item.id) != -1) {
        cout << "This item ID already exists.\n";
        return;
    }

    item.name = readText("Enter item name: ");
    item.category = readText("Enter category: ");
    if (!validText(item.name) || !validText(item.category)) {
        cout << "Name/category cannot be empty or contain '|'.\n";
        return;
    }

    item.price = readDouble("Enter unit price: ");
    item.quantity = readInt("Enter opening quantity: ");
    item.minStock = readInt("Enter minimum stock level: ");

    if (item.quantity < 0 || item.minStock < 0) {
        cout << "Quantity and minimum stock cannot be negative.\n";
        return;
    }

    inventory.push_back(item);
    saveInventory();
    cout << "Item added successfully.\n";
}

void updateItem() {
    int id = readInt("\nEnter item ID to update: ");
    int index = findIndexById(id);
    if (index == -1) {
        cout << "Item not found.\n";
        return;
    }

    cout << "Current item: " << inventory[index].name << '\n';
    string name = readText("Enter new name: ");
    string category = readText("Enter new category: ");
    if (!validText(name) || !validText(category)) {
        cout << "Name/category cannot be empty or contain '|'.\n";
        return;
    }

    double price = readDouble("Enter new unit price: ");
    int minStock = readInt("Enter new minimum stock level: ");
    if (minStock < 0) {
        cout << "Minimum stock cannot be negative.\n";
        return;
    }

    inventory[index].name = name;
    inventory[index].category = category;
    inventory[index].price = price;
    inventory[index].minStock = minStock;
    saveInventory();
    cout << "Item updated successfully. Current quantity was preserved.\n";
}

void deleteItem() {
    int id = readInt("\nEnter item ID to delete: ");
    int index = findIndexById(id);
    if (index == -1) {
        cout << "Item not found.\n";
        return;
    }

    inventory.erase(inventory.begin() + index);
    saveInventory();
    cout << "Item deleted successfully.\n";
}

// -------------------- MODULE 2: STOCK IN / STOCK OUT --------------------
void stockIn() {
    int id = readInt("\nEnter item ID: ");
    int index = findIndexById(id);
    if (index == -1) {
        cout << "Item not found.\n";
        return;
    }

    int amount = readInt("Enter quantity to add: ");
    if (amount <= 0) {
        cout << "Quantity must be positive.\n";
        return;
    }
    if (amount > numeric_limits<int>::max() - inventory[index].quantity) {
        cout << "Quantity exceeds the supported limit.\n";
        return;
    }

    inventory[index].quantity += amount;
    saveInventory();
    cout << "Stock added. Available quantity: "
         << inventory[index].quantity << '\n';
}

void stockOut() {
    int id = readInt("\nEnter item ID: ");
    int index = findIndexById(id);
    if (index == -1) {
        cout << "Item not found.\n";
        return;
    }

    int amount = readInt("Enter quantity to remove: ");
    if (amount <= 0) {
        cout << "Quantity must be positive.\n";
        return;
    }
    if (amount > inventory[index].quantity) {
        cout << "Insufficient stock. Available quantity: "
             << inventory[index].quantity << '\n';
        return;
    }

    inventory[index].quantity -= amount;
    saveInventory();
    cout << "Stock removed. Remaining quantity: "
         << inventory[index].quantity << '\n';
}

// -------------------- MODULE 3: SEARCH AND LOW-STOCK ALERT --------------------
void searchByIdLinear() {
    int id = readInt("\nEnter item ID: ");
    int index = findIndexById(id);
    if (index == -1) {
        cout << "Item not found.\n";
    } else {
        printTableHeader();
        displayItem(inventory[index]);
    }
}

string toLowerCase(string value) {
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    return value;
}

void searchByName() {
    string query = readText("\nEnter item name or part of name: ");
    if (query.empty()) {
        cout << "Search text cannot be empty.\n";
        return;
    }

    query = toLowerCase(query);
    bool found = false;
    for (const Item& item : inventory) {
        if (toLowerCase(item.name).find(query) != string::npos) {
            if (!found) {
                printTableHeader();
                found = true;
            }
            displayItem(item);
        }
    }
    if (!found) cout << "No matching item found.\n";
}

void binarySearchById() {
    int id = readInt("\nEnter item ID: ");
    vector<Item> sortedItems = inventory;

    sort(sortedItems.begin(), sortedItems.end(),
         [](const Item& a, const Item& b) { return a.id < b.id; });

    int low = 0;
    int high = static_cast<int>(sortedItems.size()) - 1;
    bool found = false;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (sortedItems[mid].id == id) {
            printTableHeader();
            displayItem(sortedItems[mid]);
            found = true;
            break;
        } else if (sortedItems[mid].id < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    if (!found) cout << "Item not found.\n";
}

void lowStockAlert() {
    bool found = false;
    cout << "\n--- LOW STOCK ALERTS ---\n";
    for (const Item& item : inventory) {
        if (item.quantity <= item.minStock) {
            if (!found) printTableHeader();
            displayItem(item);
            found = true;
        }
    }
    if (!found) cout << "No low-stock items. Stock levels are sufficient.\n";
}

// -------------------- MODULE 4: SORTING --------------------
void bubbleSortInventory(int sortChoice) {
    vector<Item> sortedItems = inventory;
    int n = static_cast<int>(sortedItems.size());

    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            bool shouldSwap = false;

            if (sortChoice == 1)
                shouldSwap = toLowerCase(sortedItems[j].name) >
                             toLowerCase(sortedItems[j + 1].name);
            else if (sortChoice == 2)
                shouldSwap = sortedItems[j].price > sortedItems[j + 1].price;
            else if (sortChoice == 3)
                shouldSwap = sortedItems[j].quantity > sortedItems[j + 1].quantity;

            if (shouldSwap) {
                swap(sortedItems[j], sortedItems[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }

    cout << "\n--- SORTED INVENTORY (ascending) ---\n";
    printTableHeader();
    for (const Item& item : sortedItems) displayItem(item);
}

void sortingMenu() {
    if (inventory.empty()) {
        cout << "Inventory is empty.\n";
        return;
    }

    cout << "\n1. Sort by name\n";
    cout << "2. Sort by price (low to high)\n";
    cout << "3. Sort by quantity (low to high)\n";
    int choice = readInt("Choose sorting option: ");

    if (choice >= 1 && choice <= 3) bubbleSortInventory(choice);
    else cout << "Invalid sorting option.\n";
}

// -------------------- MODULE 4: INVENTORY REPORT --------------------
void inventoryReport() {
    long long totalUnits = 0;
    double totalValue = 0.0;

    for (const Item& item : inventory) {
        totalUnits += item.quantity;
        totalValue += item.price * item.quantity;
    }

    cout << "\n========== INVENTORY REPORT ==========\n";
    cout << "Different products : " << inventory.size() << '\n';
    cout << "Total stock units  : " << totalUnits << '\n';
    cout << "Total stock value  : Rs. "
         << fixed << setprecision(2) << totalValue << '\n';
    cout << "======================================\n";
}

// -------------------- MAIN MENU --------------------
void showMenu() {
    cout << "\n========================================\n";
    cout << "       INVENTORY MANAGEMENT SYSTEM\n";
    cout << "========================================\n";
    cout << "1.  Add new item\n";
    cout << "2.  Update item\n";
    cout << "3.  Delete item\n";
    cout << "4.  Stock In\n";
    cout << "5.  Stock Out\n";
    cout << "6.  Search by ID (Linear Search)\n";
    cout << "7.  Search by name\n";
    cout << "8.  Search by ID (Binary Search)\n";
    cout << "9.  Low-stock alert\n";
    cout << "10. Sort inventory\n";
    cout << "11. Inventory report\n";
    cout << "12. Display all items\n";
    cout << "0.  Save and exit\n";
    cout << "----------------------------------------\n";
}

int main() {
    loadInventory();
    cout << "Welcome! " << inventory.size()
         << " item record(s) loaded.\n";

    while (true) {
        showMenu();
        int choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: addItem(); break;
            case 2: updateItem(); break;
            case 3: deleteItem(); break;
            case 4: stockIn(); break;
            case 5: stockOut(); break;
            case 6: searchByIdLinear(); break;
            case 7: searchByName(); break;
            case 8: binarySearchById(); break;
            case 9: lowStockAlert(); break;
            case 10: sortingMenu(); break;
            case 11: inventoryReport(); break;
            case 12: displayAllItems(); break;
            case 0:
                saveInventory();
                cout << "Inventory saved. Thank you!\n";
                return 0;
            default:
                cout << "Invalid choice. Please select from the menu.\n";
        }
    }
}
