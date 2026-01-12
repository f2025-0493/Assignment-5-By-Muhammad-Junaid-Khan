#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

struct Order
{
    int orderID;
    string customerName;
    int numberOfItems;
    float pricePerItem;
};

// to calculate total bill for an order
float calculateTotal(const Order& ord) {
    return ord.numberOfItems * ord.pricePerItem;
}

// To input order data with validation
void enterOrderData(vector<Order>& orders) {
    int orderCount;
    cout << endl << "========================================" << endl;
    cout << "     ONLINE STORE ORDER TRACKING       " << endl;
    cout << "========================================" << endl;
    cout << "Enter the number of orders to process: ";
    cin >> orderCount;
    
    while (orderCount <= 0) {
        cout << "Please enter a valid positive number: ";
        cin >> orderCount;
    }
    
    for (int i = 1; i <= orderCount; i++) {
        Order newOrder;
        cout << endl << "--- Order #" << i << " ---" << endl;
        
        cout << "Enter Order ID: ";
        cin >> newOrder.orderID;
        
        cout << "Enter Customer Name: ";
        cin.ignore();
        getline(cin, newOrder.customerName);
        
        cout << "Number of Items: ";
        cin >> newOrder.numberOfItems;
        while (newOrder.numberOfItems <= 0) {
            cout << "Items must be positive. Enter again: ";
            cin >> newOrder.numberOfItems;
        }
        
        cout << "Price per Item: ";
        cin >> newOrder.pricePerItem;
        while (newOrder.pricePerItem <= 0) {
            cout << "Price must be positive. Enter again: ";
            cin >> newOrder.pricePerItem;
        }
        
        float total = calculateTotal(newOrder);
        cout << "Total Amount: Rs. " << fixed << setprecision(2) << total << endl;
        
        orders.push_back(newOrder);
    }
    
    cout << endl << "All orders entered successfully!" << endl;
}

// save high-value orders to file
void savePriorityOrders(const vector<Order>& orders) {
    ofstream outFile("priority_orders.txt");
    
    if (!outFile) {
        cout << endl << "Error: Unable to create file!" << endl;
        return;
    }
    outFile << "========================================" << endl;
    outFile << "     HIGH-VALUE PRIORITY ORDERS        " << endl;
    outFile << "========================================" << endl; 
    outFile << left << setw(12) << "Order ID"
            << setw(25) << "Customer Name"
            << setw(15) << "No. of Items"
            << setw(18) << "Price per Item"
            << setw(15) << "Total Amount" << endl;
    outFile << string(85, '-') << endl;
    
    int priorityCount = 0;
    
    for (const auto& ord : orders) {
        float total = calculateTotal(ord);
        if (total > 5000) {
            outFile << left << setw(12) << ord.orderID
                    << setw(25) << ord.customerName
                    << setw(15) << ord.numberOfItems
                    << "Rs. " << setw(14) << fixed << setprecision(2) << ord.pricePerItem
                    << "Rs. " << fixed << setprecision(2) << total << endl;
            priorityCount++;
        }
    }
    
    outFile << string(85, '-') << endl;
    outFile << "Total Priority Orders: " << priorityCount << endl;
    
    outFile.close();
    
    if (priorityCount > 0) {
        cout << endl << priorityCount << " Order Saved'" << endl;
    } else {
        cout << endl << "No orders exceeded Rs. 5000." << endl;
    }
}

// to display all orders
void displayAllOrders(const vector<Order>& orders) {
    cout << endl << "========================================" << endl;
    cout << "        ALL ORDERS SUMMARY             " << endl;
    cout << "========================================" << endl;
    
    cout << left << setw(12) << "Order ID"
         << setw(25) << "Customer Name"
         << setw(15) << "No. of Items"
         << setw(18) << "Price per Item"
         << setw(15) << "Total Amount" << endl;
    cout << string(85, '-') << endl;
    
    for (const auto& ord : orders) {
        float total = calculateTotal(ord);
        cout << left << setw(12) << ord.orderID
             << setw(25) << ord.customerName
             << setw(15) << ord.numberOfItems
             << "Rs. " << setw(14) << fixed << setprecision(2) << ord.pricePerItem
             << "Rs. " << fixed << setprecision(2) << total << endl;
    }
    
    cout << string(85, '-') << endl;
}

// to read and display priority orders
void readPriorityOrders() {
    ifstream inFile("priority_orders.txt");
    
    if (!inFile) {
        cout << endl << "File not found!" << endl;
        return;
    }
    
    cout << endl << "========================================" << endl;
    cout << "   READING PRIORITY ORDERS FROM FILE   " << endl;
    cout << "========================================" << endl << endl;
    
    string line;
    while (getline(inFile, line)) {
        cout << line << endl;
    }
    
    inFile.close();
}

int main() {
    vector<Order> orders;
    int choice;
    
    do {
        cout << endl << "========================================" << endl;
        cout << "      ORDER TRACKING SYSTEM MENU       " << endl;
        cout << "========================================" << endl;
        cout << "1. Enter New Orders" << endl;
        cout << "2. Display All Orders" << endl;
        cout << "3. Save Priority Orders" << endl;
        cout << "4. View Priority Orders from File" << endl;
        cout << "5. Exit" << endl;
        cout << "========================================" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        
        switch(choice) {
            case 1:
                enterOrderData(orders);
                break;
            case 2:
                if (orders.empty()) {
                    cout << endl << "No orders available. Please enter orders first." << endl;
                } else {
                    displayAllOrders(orders);
                }
                break;
            case 3:
                if (orders.empty()) {
                    cout << endl << "No orders available. Please enter orders first." << endl;
                } else {
                    savePriorityOrders(orders);
                }
                break;
            case 4:
                readPriorityOrders();
                break;
            case 5:
                cout << endl << "Thank you for using Order Tracking System." << endl;
                break;
            default:
                cout << endl << "Invalid choice Please select." << endl;
        }
    } while (choice != 5);
    
    return 0;
}