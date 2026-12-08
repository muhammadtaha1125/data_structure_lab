
#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int id;
    string name;
    double salary;
    Node* next;

    Node(int i, string n, double s) {
        id = i;
        name = n;
        salary = s;
        next = NULL;
    }
};

class HashTable {
private:
    Node* table[10];

    int hashFunction(int id) {
        return id % 10;
    }

public:
    HashTable() {
        for (int i = 0; i < 10; i++) {
            table[i] = NULL;
        }
    }

    ~HashTable() {
        for (int i = 0; i < 10; i++) {
            Node* current = table[i];

            while (current != NULL) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    void insert(int id, string name, double salary) {
        int index = hashFunction(id);
        Node* current = table[index];

        while (current != NULL) {
            if (current->id == id) {
                cout << "Employee ID already exists!\n";
                return;
            }
            current = current->next;
        }

        Node* newNode = new Node(id, name, salary);

        if (table[index] == NULL) {
            table[index] = newNode;
        } else {
            current = table[index];

            while (current->next != NULL) {
                current = current->next;
            }

            current->next = newNode;
        }

        cout << "Employee inserted successfully!\n";
    }

    Node* search(int id) {
        int index = hashFunction(id);
        Node* current = table[index];

        while (current != NULL) {
            if (current->id == id) {
                return current;
            }
            current = current->next;
        }

        return NULL;
    }

    void deleteEmployee(int id) {
        int index = hashFunction(id);
        Node* current = table[index];
        Node* previous = NULL;

        while (current != NULL) {
            if (current->id == id) {
                if (previous == NULL) {
                    table[index] = current->next;
                } else {
                    previous->next = current->next;
                }

                delete current;
                cout << "Employee deleted successfully!\n";
                return;
            }

            previous = current;
            current = current->next;
        }

        cout << "Employee not found!\n";
    }

    void update(int id, string name, double salary) {
        Node* employee = search(id);

        if (employee != NULL) {
            employee->name = name;
            employee->salary = salary;
            cout << "Employee updated successfully!\n";
        } else {
            cout << "Employee not found!\n";
        }
    }

    void display() {
        cout << "\nEmployee Hash Table:\n";

        for (int i = 0; i < 10; i++) {
            Node* current = table[i];

            cout << "Index " << i << ": ";

            while (current != NULL) {
                cout << "[ID: " << current->id
                     << ", Name: " << current->name
                     << ", Salary: " << current->salary
                     << "] -> ";

                current = current->next;
            }

            cout << "NULL\n";
        }
    }
};

int main() {
    HashTable employees;

    employees.insert(301, "Ali", 50000);
    employees.insert(311, "Ahmed", 55000);
    employees.insert(321, "Sara", 60000);
    employees.insert(302, "Usman", 65000);
    employees.insert(312, "Ayesha", 70000);
    employees.insert(322, "Hassan", 75000);

    cout << "\nInitial Employee Records:\n";
    employees.display();

    cout << "\nSearching Employee ID 311:\n";

    Node* result = employees.search(311);

    if (result != NULL) {
        cout << "Employee ID: " << result->id << endl;
        cout << "Name: " << result->name << endl;
        cout << "Salary: " << result->salary << endl;
    } else {
        cout << "Employee not found!\n";
    }

    cout << "\nUpdating Employee ID 311:\n";
    employees.update(311, "Ahmed Khan", 80000);
    employees.display();

    cout << "\nInserting New Employee:\n";
    employees.insert(331, "Zain", 85000);
    employees.display();

    cout << "\nDeleting Employee ID 321:\n";
    employees.deleteEmployee(321);
    employees.display();

    return 0;
}

