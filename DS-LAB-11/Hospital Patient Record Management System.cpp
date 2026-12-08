
#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int id;
    string name;
    int age;
    string doctor;
    Node* next;

    Node(int i, string n, int a, string d) {
        id = i;
        name = n;
        age = a;
        doctor = d;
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

    void insert(int id, string name, int age, string doctor) {
        int index = hashFunction(id);
        Node* current = table[index];

        while (current != NULL) {
            if (current->id == id) {
                cout << "Patient ID already exists!\n";
                return;
            }
            current = current->next;
        }

        Node* newNode = new Node(id, name, age, doctor);

        if (table[index] == NULL) {
            table[index] = newNode;
        } else {
            current = table[index];

            while (current->next != NULL) {
                current = current->next;
            }

            current->next = newNode;
        }

        cout << "Patient inserted successfully!\n";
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

    void deletePatient(int id) {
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
                cout << "Patient deleted successfully!\n";
                return;
            }

            previous = current;
            current = current->next;
        }

        cout << "Patient not found!\n";
    }

    void update(int id, string name, int age, string doctor) {
        Node* patient = search(id);

        if (patient != NULL) {
            patient->name = name;
            patient->age = age;
            patient->doctor = doctor;
            cout << "Patient updated successfully!\n";
        } else {
            cout << "Patient not found!\n";
        }
    }

    void display() {
        cout << "\nHospital Patient Hash Table:\n";

        for (int i = 0; i < 10; i++) {
            Node* current = table[i];

            cout << "Index " << i << ": ";

            while (current != NULL) {
                cout << "[ID: " << current->id
                     << ", Name: " << current->name
                     << ", Age: " << current->age
                     << ", Doctor: " << current->doctor
                     << "] -> ";

                current = current->next;
            }

            cout << "NULL\n";
        }
    }
};

int main() {
    HashTable patients;

    patients.insert(401, "Ali", 25, "Dr. Ahmed");
    patients.insert(411, "Sara", 30, "Dr. Usman");
    patients.insert(421, "Ahmed", 35, "Dr. Hassan");
    patients.insert(402, "Ayesha", 22, "Dr. Ali");
    patients.insert(412, "Usman", 40, "Dr. Ahmed");
    patients.insert(422, "Fatima", 28, "Dr. Sara");
    patients.insert(403, "Hassan", 45, "Dr. Usman");

    cout << "\nInitial Patient Records:\n";
    patients.display();

    cout << "\nSearching Patient ID 411:\n";

    Node* result = patients.search(411);

    if (result != NULL) {
        cout << "Patient ID: " << result->id << endl;
        cout << "Name: " << result->name << endl;
        cout << "Age: " << result->age << endl;
        cout << "Doctor: " << result->doctor << endl;
    } else {
        cout << "Patient not found!\n";
    }

    cout << "\nUpdating Patient ID 411:\n";
    patients.update(411, "Sara Khan", 31, "Dr. Muhammad");
    patients.display();

    cout << "\nInserting New Patient:\n";
    patients.insert(431, "Zain", 27, "Dr. Ali");
    patients.display();

    cout << "\nDeleting Patient ID 421:\n";
    patients.deletePatient(421);
    patients.display();

    return 0;
}

