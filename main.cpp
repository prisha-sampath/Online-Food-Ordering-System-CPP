#include <iostream>
#include <map>
#include <queue>
#include <vector>
#include <fstream>
#include <algorithm>
using namespace std;

/* ===============================
   HELPER
   =============================== */
string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

/* ===============================
   ORDER CLASS
   =============================== */
class Order {
public:
    int orderId;
    string customerName;
    string phone;
    string paymentMode;
    string status;

    vector<pair<string, int>> items;
    int total;
    float gst, discount, finalAmount;

    Order(int id, string name, string ph)
        : orderId(id), customerName(name), phone(ph),
          total(0), gst(0), discount(0), finalAmount(0),
          status("Placed") {}
};

/* ===============================
   FOOD ORDER SYSTEM
   =============================== */
class FoodOrderingSystem {
private:
    map<string, int> menu;
    queue<Order> pendingOrders;
    vector<Order> processedOrders;

    int orderCounter;
    float totalRevenue;
    const string ADMIN_PASSWORD = "admin123";

public:
    FoodOrderingSystem() {
        orderCounter = 1;
        totalRevenue = 0;

        menu["burger"] = 120;
        menu["pizza"] = 250;
        menu["pasta"] = 180;
        menu["sandwich"] = 100;
        menu["coffee"] = 80;
    }

    /* ================= MENU ================= */
    void showMenu() {
        cout << "\n----- MENU -----\n";
        cout << "Burger   : Rs.120\n";
        cout << "Pizza    : Rs.250\n";
        cout << "Pasta    : Rs.180\n";
        cout << "Sandwich : Rs.100\n";
        cout << "Coffee   : Rs.80\n";
    }

    /* ================= PLACE ORDER ================= */
    void placeOrder() {
        string name, phone;
        cout << "\nCustomer Name: ";
        cin >> name;
        cout << "Phone Number: ";
        cin >> phone;

        Order order(orderCounter++, name, phone);

        string item;
        int qty;

        cout << "Enter item name (type done to finish):\n";
        while (true) {
            cin >> item;
            item = toLower(item);

            if (item == "done") break;

            if (menu.count(item)) {
                cout << "Quantity: ";
                cin >> qty;

                if (qty <= 0) {
                    cout << "Invalid quantity!\n";
                    continue;
                }

                order.items.push_back({item, qty});
                order.total += menu[item] * qty;
            } else {
                cout << "Item not available!\n";
            }
        }

        if (order.items.empty()) {
            cout << "No items selected. Order cancelled.\n";
            return;
        }

        order.gst = order.total * 0.05;
        order.discount = (order.total > 500) ? order.total * 0.10 : 0;
        order.finalAmount = order.total + order.gst - order.discount;

        cout << "Payment Mode (Cash/UPI/Card): ";
        cin >> order.paymentMode;

        pendingOrders.push(order);
        cout << "Order placed successfully! Order ID: "
             << order.orderId << endl;
    }

    /* ================= PROCESS ORDER (ADMIN) ================= */
    void processOrder() {
        if (!adminAuth()) return;

        if (pendingOrders.empty()) {
            cout << "No pending orders.\n";
            return;
        }

        Order order = pendingOrders.front();
        pendingOrders.pop();

        order.status = "Completed";
        totalRevenue += order.finalAmount;
        processedOrders.push_back(order);

        printBill(order);
        saveToFile(order);

        cout << "Order processed successfully.\n";
    }

    /* ================= CANCEL ORDER ================= */
    void cancelOrder() {
        if (!adminAuth()) return;

        if (pendingOrders.empty()) {
            cout << "No pending orders to cancel.\n";
            return;
        }

        int id;
        cout << "Enter Order ID to cancel: ";
        cin >> id;

        queue<Order> temp;
        bool found = false;

        while (!pendingOrders.empty()) {
            Order o = pendingOrders.front();
            pendingOrders.pop();

            if (o.orderId == id) {
                found = true;
                cout << "Order ID " << id << " cancelled.\n";
            } else {
                temp.push(o);
            }
        }

        pendingOrders = temp;

        if (!found) {
            cout << "Order ID not found or already processed.\n";
        }
    }

    /* ================= SEARCH ORDER ================= */
    void searchOrderById() {
        if (!adminAuth()) return;

        int id;
        cout << "Enter Order ID to search: ";
        cin >> id;

        queue<Order> temp = pendingOrders;
        while (!temp.empty()) {
            Order o = temp.front();
            temp.pop();
            if (o.orderId == id) {
                printBill(o);
                return;
            }
        }

        for (auto &o : processedOrders) {
            if (o.orderId == id) {
                printBill(o);
                return;
            }
        }

        cout << "Order ID not found.\n";
    }

    /* ================= OTHER ================= */
    void showPendingOrders() {
        cout << "Pending Orders: " << pendingOrders.size() << endl;
    }

    void showTotalRevenue() {
        if (!adminAuth()) return;
        cout << "Total Revenue: Rs." << totalRevenue << endl;
    }

private:
    bool adminAuth() {
        string pass;
        cout << "Enter admin password: ";
        cin >> pass;

        if (pass != ADMIN_PASSWORD) {
            cout << "Access denied!\n";
            return false;
        }
        return true;
    }

    void printBill(Order &o) {
        cout << "\n----- BILL -----\n";
        cout << "Order ID: " << o.orderId << endl;
        cout << "Customer: " << o.customerName << endl;
        cout << "Phone: " << o.phone << endl;

        for (auto &i : o.items) {
            string item = i.first;
            item[0] = toupper(item[0]);
            cout << item << " x " << i.second << endl;
        }

        cout << "Total: Rs." << o.total << endl;
        cout << "GST: Rs." << o.gst << endl;
        cout << "Discount: Rs." << o.discount << endl;
        cout << "Final Amount: Rs." << o.finalAmount << endl;
        cout << "Payment: " << o.paymentMode << endl;
        cout << "Status: " << o.status << endl;
    }

    void saveToFile(Order &o) {
        ofstream file("orders.txt", ios::app);
        file << "OrderID: " << o.orderId
             << ", Name: " << o.customerName
             << ", Phone: " << o.phone
             << ", Amount: Rs." << o.finalAmount
             << ", Status: " << o.status << endl;
        file.close();
    }
};

/* ===============================
   MAIN
   =============================== */
int main() {
    FoodOrderingSystem system;
    int choice;

    do {
        cout << "\nONLINE FOOD ORDERING SYSTEM\n";
        cout << "1. Show Menu\n";
        cout << "2. Place Order\n";
        cout << "3. Process Order (Admin)\n";
        cout << "4. Show Pending Orders\n";
        cout << "5. Show Total Revenue (Admin)\n";
        cout << "6. Search Order by ID (Admin)\n";
        cout << "7. Cancel Order (Admin)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a number only.\n";
            continue;
        }

        switch (choice) {
        case 1: system.showMenu(); break;
        case 2: system.placeOrder(); break;
        case 3: system.processOrder(); break;
        case 4: system.showPendingOrders(); break;
        case 5: system.showTotalRevenue(); break;
        case 6: system.searchOrderById(); break;
        case 7: system.cancelOrder(); break;
        case 0: cout << "Thank you! Visit again.\n"; break;
        default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
