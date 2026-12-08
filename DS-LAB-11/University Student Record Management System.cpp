
#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int id;
    string name;
    string department;
    Node* next;

    Node(int i, string n, string d) {
        id = i;
        name = n;
        department = d;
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

    void insert(int id, string name, string department) {
        int index = hashFunction(id);

        Node* current = table[index];

        while (current != NULL) {
            if (current->id == id) {
                cout << "Student ID already exists!\n";
                return;
            }
            current = current->next;
        }

        Node* newNode = new Node(id, name, department);

        if (table[index] == NULL) {
            table[index] = newNode;
        } else {
            current = table[index];

            while (current->next != NULL) {
                current = current->next;
            }

            current->next = newNode;
        }

        cout << "Student inserted successfully!\n";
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

    void deleteStudent(int id) {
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
                cout << "Student deleted successfully!\n";
                return;
            }

            previous = current;
            current = current->next;
        }

        cout << "Student not found!\n";
    }

    void update(int id, string name, string department) {
        Node* student = search(id);

        if (student != NULL) {
            student->name = name;
            student->department = department;
            cout << "Student updated successfully!\n";
        } else {
            cout << "Student not found!\n";
        }
    }

    void display() {
        cout << "\nStudent Hash Table:\n";

        for (int i = 0; i < 10; i++) {
            Node* current = table[i];

            cout << "Index " << i << ": ";

            while (current != NULL) {
                cout << "[" << current->id << ", "
                     << current->name << ", "
                     << current->department << "] -> ";

                current = current->next;
            }

            cout << "NULL\n";
        }
    }

    void countStudents() {
        cout << "\nStudents at Each Index:\n";

        for (int i = 0; i < 10; i++) {
            int count = 0;
            Node* current = table[i];

            while (current != NULL) {
                count++;
                current = current->next;
            }

            cout << "Index " << i << ": " << count
                 << " students\n";
        }
    }
};

int main() {
    HashTable students;

    students.insert(105, "Ali", "BSDS");
    students.insert(115, "Ahmed", "BSCS");
    students.insert(125, "Sara", "BSDS");
    students.insert(135, "Hassan", "BSIT");
    students.insert(106, "Ayesha", "BSCS");
    students.insert(116, "Usman", "BSDS");
    students.insert(126, "Fatima", "BSIT");

    students.display();
    students.countStudents();

    cout << "\nSearching Student ID 115:\n";

    Node* result = students.search(115);

    if (result != NULL) {
        cout << "ID: " << result->id << endl;
        cout << "Name: " << result->name << endl;
        cout << "Department: " << result->department << endl;
    } else {
        cout << "Student not found!\n";
    }

    cout << "\nUpdating Student ID 115:\n";
    students.update(115, "Ahmed Khan", "BSDS");
    students.display();

    cout << "\nInserting New Student:\n";
    students.insert(145, "Zain", "BSCS");
    students.display();

    cout << "\nDeleting Student ID 125:\n";
    students.deleteStudent(125);
    students.display();

    students.countStudents();

    return 0;
}

