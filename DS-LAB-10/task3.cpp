#include <iostream>
#include <string>
using namespace std;

class Registration {
public:
    int regId;
    string studentName;
    string courseCode;
    bool isOccupied;

    Registration() {
        regId = -1;
        studentName = "";
        courseCode = "";
        isOccupied = false;
    }
};

class CourseHashTable {
private:
    Registration table[10];
    int size = 10;

public:
    int hashFunction(int id) {
        return id % size;
    }

    void insert(int id, string name, string code) {
        int index = hashFunction(id);
        int startIndex = index;

        while (table[index].isOccupied) {
            index = (index + 1) % size;
            if (index == startIndex) {
                cout << "Table is full! Cannot insert Reg ID: " << id << endl;
                return;
            }
        }

        table[index].regId = id;
        table[index].studentName = name;
        table[index].courseCode = code;
        table[index].isOccupied = true;
    }

    void display() {
        cout << "\n--- University Course Registration Hash Table ---\n";
        for (int i = 0; i < size; i++) {
            cout << "Index " << i << ": ";
            if (table[i].isOccupied) {
                cout << "[Reg ID: " << table[i].regId 
                     << " | Student: " << table[i].studentName 
                     << " | Course: " << table[i].courseCode << "]" << endl;
            } else {
                cout << "Empty" << endl;
            }
        }
    }
};

int main() {
    CourseHashTable uniTable;

    uniTable.insert(401, "Usman", "CS101");
    uniTable.insert(411, "Fatima", "AI201");
    uniTable.insert(421, "Hamza", "SE301");
    uniTable.insert(406, "Zain", "CS102");
    uniTable.insert(416, "Maryam", "AI202");
    uniTable.insert(426, "Hassan", "SE302");
    uniTable.insert(408, "Ayesha", "CS103");

    uniTable.display();

    return 0;
}
