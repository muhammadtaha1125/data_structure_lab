#include <iostream>
#include <string>
using namespace std;

class Book {
public:
    int bookId;
    string title;
    string author;
    bool isOccupied;

    Book() {
        bookId = -1;
        title = "";
        author = "";
        isOccupied = false;
    }
};

class LibraryHashTable {
private:
    Book table[10];
    int size = 10;

public:
    int hashFunction(int id) {
        return id % size;
    }

    void insert(int id, string title, string author) {
        int index = hashFunction(id);
        int startIndex = index;

        while (table[index].isOccupied) {
            index = (index + 1) % size;
            if (index == startIndex) {
                cout << "Table is full! Cannot insert Book ID: " << id << endl;
                return;
            }
        }

        table[index].bookId = id;
        table[index].title = title;
        table[index].author = author;
        table[index].isOccupied = true;
    }

    void display() {
        cout << "\n--- Library Book Hash Table ---\n";
        for (int i = 0; i < size; i++) {
            cout << "Index " << i << ": ";
            if (table[i].isOccupied) {
                cout << "[ID: " << table[i].bookId 
                     << " | Title: " << table[i].title 
                     << " | Author: " << table[i].author << "]" << endl;
            } else {
                cout << "Empty" << endl;
            }
        }
    }
};

int main() {
    LibraryHashTable library;

    library.insert(301, "Data Structures", "Mark Allen");
    library.insert(311, "C++ Programming", "Bjarne");
    library.insert(321, "Database Systems", "Elmasri");
    library.insert(305, "Computer Networks", "Tanenbaum");
    library.insert(315, "Operating Systems", "Galvin");
    library.insert(308, "Artificial Intelligence", "Russell");

    library.display();

    return 0;
}
