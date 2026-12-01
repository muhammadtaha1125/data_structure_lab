#include <iostream>
#include <string>
using namespace std;

class Order {
public:
    int orderId;
    string customerName;
    string productName;
    bool isOccupied;

    Order() {
        orderId = -1;
        customerName = "";
        productName = "";
        isOccupied = false;
    }
};

class OrderHashTable {
private:
    Order table[10];
    int size = 10;

public:
    int hashFunction(int id) {
        return id % size;
    }

    void insert(int id, string customer, string product) {
        int index = hashFunction(id);
        int startIndex = index;

        while (table[index].isOccupied) {
            index = (index + 1) % size;
            if (index == startIndex) {
                cout << "Table is full! Cannot insert Order ID: " << id << endl;
                return;
            }
        }

        table[index].orderId = id;
        table[index].customerName = customer;
        table[index].productName = product;
        table[index].isOccupied = true;
    }

    void display() {
        cout << "\n--- Online Shopping Order Hash Table ---\n";
        for (int i = 0; i < size; i++) {
            cout << "Index " << i << ": ";
            if (table[i].isOccupied) {
                cout << "[Order ID: " << table[i].orderId 
                     << " | Customer: " << table[i].customerName 
                     << " | Product: " << table[i].productName << "]" << endl;
            } else {
                cout << "Empty" << endl;
            }
        }
    }
};

int main() {
    OrderHashTable shopTable;

    shopTable.insert(501, "Ali", "Laptop");
    shopTable.insert(511, "Ahmed", "Mobile");
    shopTable.insert(521, "Sara", "Headphones");
    shopTable.insert(506, "Bilal", "Keyboard");
    shopTable.insert(516, "Ayesha", "Mouse");
    shopTable.insert(526, "Hassan", "Monitor");
    shopTable.insert(508, "Fatima", "Printer");
    shopTable.insert(518, "Usman", "Tablet");

    shopTable.display();

    return 0;
}
