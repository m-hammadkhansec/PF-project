/*
  Digital Forensics Evidence Management System
  Beginner-level C++ console project
  Concepts: structures, nested structures, enum, functions, arrays,
            vectors, pointers, and file processing.

  Compile (g++):
      g++ -std=c++17 main.cpp -o evidence_system

  Run:
      ./evidence_system       (Linux/macOS)
      evidence_system.exe    (Windows)
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

// An enumeration gives each evidence status a clear named value.
enum EvidenceStatus {
    COLLECTED = 1,
    UNDER_INVESTIGATION = 2,
    VERIFIED = 3
};

// Nested structure: investigator details are stored inside Evidence.
struct Investigator {
    string name;
    string department;
};

// Nested structure: collection details are stored inside Evidence.
struct CollectionDetails {
    string date;
    string location;
};

// Main structure: one object represents one evidence record.
struct Evidence {
    string evidenceID;
    string evidenceType;
    string description;
    CollectionDetails collection;
    Investigator investigator;
    EvidenceStatus status;
};

// A vector stores as many records as needed while the program runs.
vector<Evidence> evidenceRecords;

// Arrays are used to display the available evidence types and statuses.
const string evidenceTypes[] = {
    "Computer", "Mobile Phone", "USB Drive", "Hard Disk",
    "Network Log", "Image", "Other"
};
const int TYPE_COUNT = 7;

string statusToString(EvidenceStatus status) {
    switch (status) {
        case COLLECTED: return "Collected";
        case UNDER_INVESTIGATION: return "Under Investigation";
        case VERIFIED: return "Verified";
        default: return "Unknown";
    }
}

EvidenceStatus numberToStatus(int number) {
    if (number == 2) return UNDER_INVESTIGATION;
    if (number == 3) return VERIFIED;
    return COLLECTED;
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getNextEvidenceNumber() {
    int highest = 1000;
    for (size_t i = 0; i < evidenceRecords.size(); i++) {
        // Pointer example: ptr points to the current record in the vector.
        Evidence* ptr = &evidenceRecords[i];
        if (ptr->evidenceID.rfind("EVD-", 0) == 0) {
            try {
                int number = stoi(ptr->evidenceID.substr(4));
                if (number > highest) highest = number;
            } catch (...) {
                // Ignore an incorrectly formatted ID.
            }
        }
    }
    return highest + 1;
}

void saveToFile() {
    ofstream file("evidence_records.txt");
    if (!file) {
        cout << "Error: Could not open the data file for saving.\n";
        return;
    }

    // Each record is saved on one line, with | between fields.
    for (const Evidence& item : evidenceRecords) {
        file << item.evidenceID << '|'
             << item.evidenceType << '|'
             << item.description << '|'
             << item.collection.date << '|'
             << item.collection.location << '|'
             << item.investigator.name << '|'
             << item.investigator.department << '|'
             << static_cast<int>(item.status) << '\n';
    }
    file.close();
}

void loadFromFile() {
    ifstream file("evidence_records.txt");
    if (!file) return; // First run: the file may not exist yet.

    evidenceRecords.clear();
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        Evidence item;
        string statusNumber;

        getline(ss, item.evidenceID, '|');
        getline(ss, item.evidenceType, '|');
        getline(ss, item.description, '|');
        getline(ss, item.collection.date, '|');
        getline(ss, item.collection.location, '|');
        getline(ss, item.investigator.name, '|');
        getline(ss, item.investigator.department, '|');
        getline(ss, statusNumber);

        if (!item.evidenceID.empty()) {
            int number = 1;
            try { number = stoi(statusNumber); } catch (...) {}
            item.status = numberToStatus(number);
            evidenceRecords.push_back(item);
        }
    }
    file.close();
}

void registerEvidence() {
    Evidence item;

    cout << "\n--- Register New Evidence ---\n";
    int nextNumber = getNextEvidenceNumber();
    item.evidenceID = "EVD-" + to_string(nextNumber);

    cout << "Generated Evidence ID: " << item.evidenceID << "\n";

    cout << "Evidence type:\n";
    for (int i = 0; i < TYPE_COUNT; i++) {
        cout << i + 1 << ". " << evidenceTypes[i] << '\n';
    }

    int choice;
    cout << "Choose type (1-" << TYPE_COUNT << "): ";
    while (!(cin >> choice) || choice < 1 || choice > TYPE_COUNT) {
        cout << "Please enter a number from 1 to " << TYPE_COUNT << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    item.evidenceType = evidenceTypes[choice - 1];

    cout << "Short description: ";
    getline(cin, item.description);
    cout << "Collection date (e.g. 10-Nov-2026): ";
    getline(cin, item.collection.date);
    cout << "Collection location: ";
    getline(cin, item.collection.location);
    cout << "Investigator name: ";
    getline(cin, item.investigator.name);
    cout << "Investigator department: ";
    getline(cin, item.investigator.department);

    item.status = COLLECTED;
    evidenceRecords.push_back(item);
    saveToFile();

    cout << "\nEvidence registered successfully.\n";
    cout << "New ID: " << item.evidenceID << '\n';
}

void displayOneEvidence(const Evidence& item) {
    cout << "\nEvidence ID       : " << item.evidenceID;
    cout << "\nEvidence Type     : " << item.evidenceType;
    cout << "\nDescription       : " << item.description;
    cout << "\nCollection Date   : " << item.collection.date;
    cout << "\nCollection Place  : " << item.collection.location;
    cout << "\nInvestigator      : " << item.investigator.name;
    cout << "\nDepartment        : " << item.investigator.department;
    cout << "\nCurrent Status    : " << statusToString(item.status);
    cout << "\n----------------------------------------\n";
}

void viewAllEvidence() {
    cout << "\n--- All Evidence Records ---\n";
    if (evidenceRecords.empty()) {
        cout << "No evidence records are available.\n";
        return;
    }

    for (const Evidence& item : evidenceRecords) {
        displayOneEvidence(item);
    }
}

void searchEvidence() {
    cout << "\n--- Search Evidence ---\n";
    string searchID;
    cout << "Enter Evidence ID (e.g. EVD-1001): ";
    getline(cin, searchID);

    bool found = false;
    for (size_t i = 0; i < evidenceRecords.size(); i++) {
        // Pointer gives direct access to the matching vector element.
        Evidence* ptr = &evidenceRecords[i];
        if (ptr->evidenceID == searchID) {
            displayOneEvidence(*ptr);
            found = true;
            break;
        }
    }

    if (!found) cout << "No record found with ID " << searchID << ".\n";
}

void updateEvidenceStatus() {
    cout << "\n--- Update Evidence Status ---\n";
    string searchID;
    cout << "Enter Evidence ID: ";
    getline(cin, searchID);

    for (size_t i = 0; i < evidenceRecords.size(); i++) {
        Evidence* ptr = &evidenceRecords[i];

        if (ptr->evidenceID == searchID) {
            cout << "Current status: " << statusToString(ptr->status) << '\n';
            cout << "1. Collected\n2. Under Investigation\n3. Verified\n";
            int choice;
            cout << "Select new status: ";

            while (!(cin >> choice) || choice < 1 || choice > 3) {
                cout << "Enter 1, 2, or 3: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            ptr->status = numberToStatus(choice);
            saveToFile();
            cout << "Status updated successfully.\n";
            return;
        }
    }
    cout << "Evidence ID not found.\n";
}

void generateSummary() {
    int collected = 0;
    int investigating = 0;
    int verified = 0;

    for (const Evidence& item : evidenceRecords) {
        if (item.status == COLLECTED) collected++;
        else if (item.status == UNDER_INVESTIGATION) investigating++;
        else if (item.status == VERIFIED) verified++;
    }

    cout << "\n========== INVESTIGATION SUMMARY ==========\n";
    cout << "Total evidence records : " << evidenceRecords.size() << '\n';
    cout << "Collected              : " << collected << '\n';
    cout << "Under Investigation    : " << investigating << '\n';
    cout << "Verified               : " << verified << '\n';
    cout << "===========================================\n";
}

void showMenu() {
    cout << "\n========== DIGITAL FORENSICS EVIDENCE SYSTEM ==========\n";
    cout << "1. Register New Evidence\n";
    cout << "2. View All Evidence\n";
    cout << "3. Search Evidence by ID\n";
    cout << "4. Update Evidence Status\n";
    cout << "5. Generate Investigation Summary\n";
    cout << "6. Save Records to File\n";
    cout << "0. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    loadFromFile();

    int choice;
    do {
        showMenu();

        while (!(cin >> choice)) {
            cout << "Please enter a valid menu number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: registerEvidence(); break;
            case 2: viewAllEvidence(); break;
            case 3: searchEvidence(); break;
            case 4: updateEvidenceStatus(); break;
            case 5: generateSummary(); break;
            case 6:
                saveToFile();
                cout << "Records saved to evidence_records.txt.\n";
                break;
            case 0:
                saveToFile();
                cout << "Records saved. Thank you for using the system.\n";
                break;
            default:
                cout << "Invalid choice. Please select from the menu.\n";
        }
    } while (choice != 0);

    return 0;
}
