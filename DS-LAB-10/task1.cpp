#include <iostream>
#include <string>
using namespace std;

class Patient {
public:
    int id;
    string name;
    string disease;
    bool isOccupied;

    Patient() {
        id = -1;
        name = "";
        disease = "";
        isOccupied = false;
    }
};

class HashTable {
private:
    Patient table[10];
    int size = 10;

public:
    int hashFunction(int id) {
        return id % size;
    }

    void insert(int id, string name, string disease) {
        int index = hashFunction(id);
        int startIndex = index;

        while (table[index].isOccupied == true) {
            index = (index + 1) % size;

            if (index == startIndex) {
                cout << "Hash Table is full! Cannot insert ID: " << id << endl;
                return;
            }
        }

        table[index].id = id;
        table[index].name = name;
        table[index].disease = disease;
        table[index].isOccupied = true;
    }

    void display() {
        cout << "\n--- Hospital Patient Hash Table ---\n";
        for (int i = 0; i < size; i++) {
            cout << "Index " << i << ": ";
            if (table[i].isOccupied) {
                cout << "[ID: " << table[i].id 
                     << " | Name: " << table[i].name 
                     << " | Disease: " << table[i].disease << "]" << endl;
            } else {
                cout << "Empty" << endl;
            }
        }
    }
};

int main() {
    HashTable hospitalTable;

    hospitalTable.insert(201, "Ahmed", "Fever");
    hospitalTable.insert(211, "Sara", "Flu");
    hospitalTable.insert(221, "Ali", "Diabetes");
    hospitalTable.insert(205, "Hassan", "Allergy");
    hospitalTable.insert(215, "Ayesha", "Asthma");
    hospitalTable.insert(208, "Bilal", "Fever");

    hospitalTable.display();

    return 0;
}
