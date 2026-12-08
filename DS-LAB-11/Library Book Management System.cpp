
#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int id;
    string title;
    string author;
    Node* next;

    Node(int i, string t, string a) {
        id = i;
        title = t;
        author = a;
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

    void insert(int id, string title, string author) {
        int index = hashFunction(id);
        Node* current = table[index];

        while (current != NULL) {
            if (current->id == id) {
                cout << "Book ID already exists!\n";
                return;
            }
            current = current->next;
        }

        Node* newNode = new Node(id, title, author);

        if (table[index] == NULL) {
            table[index] = newNode;
        } else {
            current = table[index];

            while (current->next != NULL) {
                current = current->next;
            }

            current->next = newNode;
        }

        cout << "Book inserted successfully!\n";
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

    void deleteBook(int id) {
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
                cout << "Book deleted successfully!\n";
                return;
            }

            previous = current;
            current = current->next;
        }

        cout << "Book not found!\n";
    }

    void update(int id, string title, string author) {
        Node* book = search(id);

        if (book != NULL) {
            book->title = title;
            book->author = author;
            cout << "Book updated successfully!\n";
        } else {
            cout << "Book not found!\n";
        }
    }

    void display() {
        cout << "\nLibrary Hash Table:\n";

        for (int i = 0; i < 10; i++) {
            Node* current = table[i];

            cout << "Index " << i << ": ";

            while (current != NULL) {
                cout << "[" << current->id << ", "
                     << current->title << ", "
                     << current->author << "] -> ";

                current = current->next;
            }

            cout << "NULL\n";
        }
    }
};

int main() {
    HashTable books;

    books.insert(201, "C++ Basics", "Ali");
    books.insert(211, "Data Structures", "Ahmed");
    books.insert(221, "Algorithms", "Sara");
    books.insert(202, "Database", "Usman");
    books.insert(212, "Python", "Ayesha");
    books.insert(222, "Networking", "Hassan");
    books.insert(203, "Operating System", "Fatima");

    cout << "\nInitial Records:\n";
    books.display();

    cout << "\nSearching Book ID 211:\n";

    Node* result = books.search(211);

    if (result != NULL) {
        cout << "Book ID: " << result->id << endl;
        cout << "Title: " << result->title << endl;
        cout << "Author: " << result->author << endl;
    } else {
        cout << "Book not found!\n";
    }

    cout << "\nUpdating Book ID 211:\n";
    books.update(211, "Advanced Data Structures", "Ahmed Khan");
    books.display();

    cout << "\nInserting New Book:\n";
    books.insert(231, "Java Programming", "Zain");
    books.display();

    cout << "\nDeleting Book ID 221:\n";
    books.deleteBook(221);
    books.display();

    return 0;
}

