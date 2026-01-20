#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdlib>

using namespace std;

/* CONSTANTS */
const int MAX_STUDENTS = 100;
const int MAX_ROOMS = 50;

/* STRUCTURE */
struct Student {
    string studentID;
    string name;
    string course;
    int year;
    int roomNumber;
};

/* GLOBAL VARIABLES */
Student students[MAX_STUDENTS];
bool roomOccupied[MAX_ROOMS] = { false };
int totalStudents = 0;

/* FUNCTION PROTOTYPES */
void mainMenu();
void addStudent();
void assignRoom();
void updateStudent();
void deleteStudent();
void searchStudent();
void displayStudents();
void saveToFile();
void loadFromFile();
int findStudent(string id);

/* MAIN FUNCTION */
int main() {
    loadFromFile();
    mainMenu();
    return 0;
}

/* MAIN MENU */
void mainMenu() {
    int choice;

    cout << "\n==============================================\n";
    cout << "  STUDENT HOSTEL MANAGEMENT SYSTEM - UTEM\n";
    cout << "==============================================\n";
    cout << "1. Add New UTEM Student\n";
    cout << "2. Assign Hostel Room\n";
    cout << "3. Update Student Information\n";
    cout << "4. Delete Student Record\n";
    cout << "5. Search Student Record\n";
    cout << "6. Display All Hostel Residents\n";
    cout << "7. Save Data to File\n";
    cout << "8. Exit System\n";
    cout << "==============================================\n";
    cout << "Enter your choice: ";

    if (!(cin >> choice)) { 
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Please enter a number.\n";
        mainMenu();
        return;
    }

    switch (choice) {
    case 1: addStudent(); break;
    case 2: assignRoom(); break;
    case 3: updateStudent(); break;
    case 4: deleteStudent(); break;
    case 5: searchStudent(); break;
    case 6: displayStudents(); break;
    case 7: saveToFile(); break;
    case 8:
        saveToFile();
        cout << "\nThank you for using UTEM Hostel Management System.\n";
        exit(0);
    default:
        cout << "\nInvalid choice. Please try again.\n";
    }
    mainMenu();
}

/* FIND STUDENT */
int findStudent(string id) {
    for (int i = 0; i < totalStudents; i++) {
        if (students[i].studentID == id)
            return i;
    }
    return -1;
}

/* ADD STUDENT */
void addStudent() {
    if (totalStudents >= MAX_STUDENTS) {
        cout << "❌ Student limit reached!\n";
        return;
    }

    cout << "\n--- Add New UTEM Student ---\n";
    cout << "Student ID: ";
    cin >> students[totalStudents].studentID;
    cin.ignore(); 

    cout << "Name: ";
    getline(cin, students[totalStudents].name);

    cout << "Course: ";
    getline(cin, students[totalStudents].course);

    cout << "Year of Study: ";
    cin >> students[totalStudents].year;
    cin.ignore(); 

    students[totalStudents].roomNumber = -1;
    totalStudents++;

    cout << "✅ Student added successfully.\n";
}

/* ASSIGN ROOM (UPDATED CHECK) */
void assignRoom() {
    string id;
    int room;
    bool studentFound = false;

    while (!studentFound) {
        cout << "\n--- Assign Hostel Room ---\n";
        cout << "Enter Student ID (or type 'back' to return): ";
        cin >> id;

        if (id == "back") return;

        int index = findStudent(id);
        if (index == -1) {
            cout << "❌ ID not found. Please try again.\n";
            continue;
        }

        studentFound = true;
        bool roomAssigned = false;

        while (!roomAssigned) {
            cout << "Enter Room Number (1-" << MAX_ROOMS << "): ";

            // Validate input is a number
            if (!(cin >> room)) {
                cout << "⚠️ Invalid input. Please enter a numeric room number.\n";
                cin.clear();
                cin.ignore(100, '\n');
                continue;
            }

            if (room < 1 || room > MAX_ROOMS) {
                cout << "Invalid range. Choose between 1-" << MAX_ROOMS << ".\n";
            }
            else if (roomOccupied[room - 1]) {
                // *** THIS IS THE CHECK YOU ASKED FOR ***
                cout << " Room " << room << " is already OCCUPIED.\n";
                cout << "Please select a different room.\n";
            }
            else {
                // If student already had a room, free the old one
                if (students[index].roomNumber != -1)
                    roomOccupied[students[index].roomNumber - 1] = false;

                // Assign new room
                students[index].roomNumber = room;
                roomOccupied[room - 1] = true;
                cout << "✅ Room " << room << " successfully assigned to " << students[index].name << ".\n";
                roomAssigned = true;
            }
        }
    }
}

/* UPDATE STUDENT */
void updateStudent() {
    string id;
    cout << "\n--- Update Student Information ---\n";
    cout << "Enter Student ID: ";
    cin >> id;
    cin.ignore();

    int index = findStudent(id);
    if (index == -1) {
        cout << "❌ Student not found.\n";
        return;
    }

    cout << "New Name: ";
    getline(cin, students[index].name);
    cout << "New Course: ";
    getline(cin, students[index].course);
    cout << "New Year: ";
    cin >> students[index].year;
    cin.ignore(); // Clear buffer

    cout << "✅ Student information updated successfully.\n";
}

/* DELETE STUDENT  */
void deleteStudent() {
    string id;
    bool deleted = false;

    while (!deleted) {
        cout << "\n--- Delete Student Record ---\n";
        cout << "Enter Student ID to delete (or type 'back' to return): ";
        cin >> id;

        if (id == "back") return;

        int index = findStudent(id);
        if (index == -1) {
            cout << "❌ Student ID " << id << " not found. Please try again.\n";
        }
        else {
            // Free the room first
            if (students[index].roomNumber != -1)
                roomOccupied[students[index].roomNumber - 1] = false;

            // Shift array
            for (int i = index; i < totalStudents - 1; i++)
                students[i] = students[i + 1];

            totalStudents--;
            cout << "🗑️ Record deleted successfully.\n";
            deleted = true;
        }
    }
}

/* SEARCH STUDENT */
void searchStudent() {
    string id;
    cout << "\n--- Search UTEM Student ---\n";
    cout << "Enter Student ID: ";
    cin >> id;

    int index = findStudent(id);
    if (index == -1) {
        cout << "❌ Student not found.\n";
        return;
    }

    cout << "\nStudent ID : " << students[index].studentID << endl;
    cout << "Name        : " << students[index].name << endl;
    cout << "Course      : " << students[index].course << endl;
    cout << "Year        : " << students[index].year << endl;
    cout << "Room        : ";
    if (students[index].roomNumber == -1)
        cout << "Not Assigned\n";
    else
        cout << students[index].roomNumber << endl;
}

/* DISPLAY ALL (FIXED ALIGNMENT) */
void displayStudents() {
    if (totalStudents == 0) {
        cout << "\nNo records found.\n";
        return;
    }
    cout << "\n--- UTEM Hostel Residents ---\n";
    cout << left << setw(12) << "ID"
        << setw(20) << "Name"
        << setw(15) << "Course"
        << setw(6) << "Year"
        << setw(10) << "Room\n";
    cout << "------------------------------------------------------------\n";

    for (int i = 0; i < totalStudents; i++) {
        cout << left << setw(12) << students[i].studentID
            << setw(20) << students[i].name
            << setw(15) << students[i].course
            << setw(6) << students[i].year;

        if (students[i].roomNumber == -1)
            cout << setw(10) << "N/A" << endl;
        else
            cout << setw(10) << students[i].roomNumber << endl;
    }
}

/* SAVE TO FILE */
void saveToFile() {
    ofstream file("hostel.txt");
    if (!file) {
        cout << "Error opening file for saving!\n";
        return;
    }

    for (int i = 0; i < totalStudents; i++) {
        file << students[i].studentID << "|"
            << students[i].name << "|"
            << students[i].course << "|"
            << students[i].year << "|"
            << students[i].roomNumber << endl;
    }

    file.close();
    cout << " Data saved to 'hostel.txt' successfully.\n";
}

/* LOAD FROM FILE (FIXED) */
void loadFromFile() {
    ifstream file("hostel.txt");
    if (!file) return;

    totalStudents = 0;

    
    while (totalStudents < MAX_STUDENTS && getline(file, students[totalStudents].studentID, '|')) {
        getline(file, students[totalStudents].name, '|');
        getline(file, students[totalStudents].course, '|');
        file >> students[totalStudents].year;
        file.ignore(); // ignore '|'
        file >> students[totalStudents].roomNumber;
        file.ignore(); // ignore newline

        if (students[totalStudents].roomNumber != -1 && students[totalStudents].roomNumber <= MAX_ROOMS)
            roomOccupied[students[totalStudents].roomNumber - 1] = true;

        totalStudents++;
    }
    file.close();
}