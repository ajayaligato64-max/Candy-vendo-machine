#include <iostream>
#include <iomanip>
#include <vector>
#include <limits>
#include <cstdlib>
using namespace std;

// Only machine balance now
double machineBalance = 100.00; // starting money in the machine

struct Item {
    string name;
    double price;
    int stock;
};

// =====================================================
// SAFE INTEGER INPUT  (rejects letters)
// =====================================================
int readInt() {
    int x;
    while (!(cin >> x)) {
        cout << "\nParang baliw kita namang number ang choices letter padin ang nilagay! 😂\n";
        cout << "Enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return x;
}

// =====================================================
// SAFE DOUBLE INPUT
// =====================================================
double readDouble() {
    double x;
    while (!(cin >> x)) {
        cout << "\nParang baliw kita namang number ang choices letter padin ang nilagay! 😂\n";
        cout << "Enter a valid amount: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return x;
}

// Clear console
void clearScreen() {
#ifdef _WIN32
    system("CLS");
#else
    system("clear");
#endif
}

// =====================================================
// MULTI-CANDY PURCHASE WITH RUNNING TOTAL
// =====================================================
void buyCandy(vector<Item>& items) {
    vector<int> qty(items.size(), 0); // store quantities for this purchase
    double runningTotal = 0;

    while (true) {
        clearScreen();
        cout << "\n===== CANDY MENU =====\n";
        for (size_t i = 0; i < items.size(); ++i) {
            cout << (i + 1) << ". " << left << setw(12) << items[i].name
                 << "₱" << items[i].price
                 << "  Stock: " << items[i].stock
                 << "  Selected: " << qty[i] << "\n";
        }
        cout << items.size() + 1 << ". Checkout\n";
        cout << "Current total: ₱" << runningTotal << "\n";

        cout << "\nPick candy number (or " << items.size() + 1 << " to checkout): ";
        int choice = readInt();

        if (choice == (int)items.size() + 1) break; // checkout
        if (choice < 1 || choice > (int)items.size()) {
            cout << "Invalid choice!\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        Item &selected = items[choice - 1];

        cout << "Enter quantity for " << selected.name << ": ";
        int quantity = readInt();

        if (quantity <= 0) {
            cout << "Invalid quantity!\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (quantity > selected.stock) {
            cout << "Not enough stock! Available: " << selected.stock << "\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        qty[choice - 1] += quantity;
        double cost = quantity * selected.price;
        runningTotal += cost;
        cout << quantity << " " << selected.name << " added. Subtotal for this item: ₱" << cost << "\n";
        cout << "Running total: ₱" << runningTotal << "\n";
        cout << "Press enter to continue...";
        cin.ignore();
        cin.get();
    }

    if (runningTotal == 0) {
        cout << "No items selected.\n";
        return;
    }

    // Checkout
    double cashGiven = 0;
    while (true) {
        cout << "\nEnter cash amount: ₱";
        cashGiven = readDouble();
        if (cashGiven < runningTotal) {
            cout << "❌ Not enough cash! Total is ₱" << runningTotal 
                 << ", but you gave ₱" << cashGiven << "\n";
        } else {
            break;
        }
    }

    double change = cashGiven - runningTotal;
    machineBalance += runningTotal; // machine earns money

    cout << "\n===== PURCHASE SUMMARY =====\n";
    for (size_t i = 0; i < items.size(); ++i) {
        if (qty[i] > 0) {
            double cost = qty[i] * items[i].price;
            cout << items[i].name << " x" << qty[i] << " = ₱" << cost << "\n";
            items[i].stock -= qty[i];
        }
    }
    cout << "----------------------\n";
    cout << "TOTAL: ₱" << runningTotal << "\n";
    cout << "Cash given: ₱" << cashGiven << "\n";
    cout << "Change: ₱" << change << "\n";
    cout << "Machine balance: ₱" << machineBalance << "\n";
    cout << "\nThank you for your purchase! 😄\n";
}

// =====================================================
// VIEW MACHINE BALANCE
// =====================================================
void viewBalance() {
    cout << "\n===== MACHINE BALANCE =====\n";
    cout << "Money in machine: ₱" << fixed << setprecision(2) << machineBalance << "\n\n";
}

// =====================================================
// ADMIN RESTOCK
// =====================================================
void restock(vector<Item>& items) {
    const string adminPass = "admin123";
    string input;

    cout << "\nEnter Admin Password: ";
    cin >> input;

    if (input != adminPass) {
        cout << "❌ Incorrect password!\n";
        return;
    }

    cout << "\n===== ADMIN RESTOCK =====\n";
    for (size_t i = 0; i < items.size(); i++) {
        cout << (i + 1) << ". " << items[i].name 
             << " (Stock: " << items[i].stock << ")\n";
    }
    cout << items.size() + 1 << ". Back\n";

    cout << "Choose item: ";
    int c = readInt();

    if (c < 1 || c > (int)items.size()) return;

    cout << "Enter quantity to add: ";
    int q = readInt();

    if (q <= 0) {
        cout << "Invalid quantity.\n";
        return;
    }

    double cost = q * items[c - 1].price;  
    machineBalance -= cost; // deduct machine balance for restocking

    items[c - 1].stock += q;

    cout << "✔ Restocked: " << items[c - 1].name << "\n";
    cout << "New stock: " << items[c - 1].stock << "\n";
    cout << "Machine money deducted: ₱" << cost << "\n";
}

// =====================================================
// MAIN
// =====================================================
int main() {
    vector<Item> items = {
        {"Maxx", 2, 10},
        {"Mentos", 1, 10},
        {"Lolipop", 1, 10},
        {"Bubble Gum", 2, 10},
        {"Snowbear", 2, 10},
        {"Hany", 4, 10},
        {"Frutos", 2, 10},
        {"Champs", 2, 10},
        {"I-cool", 2, 10},
        {"Potchi", 2, 10}
    };

    while (true) {
        cout << "\n===== CANDY VENDING MACHINE =====\n";
        cout << "1. Buy Candy\n";
        cout << "2. View Machine Balance\n";
        cout << "3. Restock (Admin)\n";
        cout << "4. Exit\n";
        cout << "Choose option: ";
        
        int option = readInt();

        switch (option) {
            case 1: buyCandy(items); break;
            case 2: viewBalance(); break;
            case 3: restock(items); break;
            case 4:
                cout << "Goodbye!\n";
                return 0;
            default:
                cout << "Invalid option!\n";
        }
    }
}
