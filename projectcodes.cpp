#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

struct Patient {
    int token_number;
    string name;
    int age;
    string gender;
    string disease;
    Patient* next;
};

Patient* head = NULL;
int tokenCounter = 100;

void addPatient(string name, int age, string gender, string disease) {
    Patient* newPatient = new Patient{tokenCounter++, name, age, gender, disease, nullptr};
    
    if (head == NULL) {
        head = newPatient;
    } else {
        Patient* temp = head;
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = newPatient;
    }
    cout << "Patient added successfully.\n";
}

void displayPatients() {
    if (!head) {
        cout << "No patients to display.\n";
        return;
    }

    cout << "\n--------------------------------------------------------------------------------\n";
    cout << left << setw(20) << "Token Number" 
         << setw(20) << "Name" 
         << setw(10) << "Age" 
         << setw(10) << "Gender" 
         << setw(20) << "Disease" 
         << "\n";
    cout << "--------------------------------------------------------------------------------\n";

    Patient* temp = head;
    while (temp) {
        cout << left << setw(20) << temp->token_number
             << setw(20) << temp->name
             << setw(10) << temp->age
             << setw(10) << temp->gender
             << setw(20) << temp->disease
             << "\n";
        temp = temp->next;
    }
    cout << "--------------------------------------------------------------------------------\n";
}

void deletePatient(int token_number) {
    if (!head) {
        cout << "No patients to delete.\n";
        return;
    }

    if (head->token_number == token_number) {
        Patient* toDelete = head;
        head = head->next;
        delete toDelete;
        cout << "Patient deleted successfully.\n";
        return;
    }

    Patient* temp = head;
    while (temp->next && temp->next->token_number != token_number) {
        temp = temp->next;
    }

    if (temp->next && temp->next->token_number == token_number) {
        Patient* toDelete = temp->next;
        temp->next = temp->next->next;
        delete toDelete;
        cout << "Patient deleted successfully.\n";
    } else {
        cout << "Patient with Token Number " << token_number << " not found.\n";
    }
}

void searchPatient() {
    int searchChoice;
    cout << "Search Patient By:\n";
    cout << "1. Token Number\n";
    cout << "2. Name\n";
    cout << "Enter choice: ";
    cin >> searchChoice;

    if (searchChoice == 1) {
        int token_number;
        cout << "Enter Patient Token Number: ";
        cin >> token_number;
        
        Patient* temp = head;
        while (temp) {
            if (temp->token_number == token_number) {
                cout << "\nPatientID: " << temp->token_number
                     << "\nName: " << temp->name
                     << "\nAge: " << temp->age
                     << "\nGender: " << temp->gender
                     << "\nDisease: " << temp->disease << "\n";
                return;
            }
            temp = temp->next;
        }
        cout << "Patient with Token Number " << token_number << " not found.\n";
    } 
    else if (searchChoice == 2) {
        string name;
        cout << "Enter Patient Name: ";
        cin.ignore();
        getline(cin, name);

        Patient* temp = head;
        bool found = false;
        while (temp) {
            if (temp->name == name) {
                cout << "\nPatientID: " << temp->token_number
                     << "\nName: " << temp->name
                     << "\nAge: " << temp->age
                     << "\nGender: " << temp->gender
                     << "\nDisease: " << temp->disease << "\n";
                found = true;
            }
            temp = temp->next;
        }
        if (!found) {
            cout << "Patient with name \"" << name << "\" not found.\n";
        }
    } else {
        cout << "Invalid choice. Returning to main menu.\n";
    }
}

void freeMemory() {
    Patient* temp = head;
    while (temp) {
        Patient* next = temp->next;
        delete temp;
        temp = next;
    }
    head = NULL;
}

int main() {
    int choice, age;
    string name, gender, disease;

    for(;;) {
        cout << "\nPatient Management System\n";
        cout << "1. Add Patient\n";
        cout << "2. Display All Patients\n";
        cout << "3. Delete Patient\n";
        cout << "4. Search Patient\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Name: ";
                cin.ignore();
                getline(cin, name);
                
                cout << "Enter Age: ";
                cin >> age;
                 
                cout << "Enter Gender: ";
                cin >> gender;
                
                cout << "Enter Disease: ";
                cin.ignore();
                getline(cin, disease);
                
                addPatient(name, age, gender, disease);
                break;
                
            case 2:
                displayPatients();
                break;
                
            case 3:
                int token_number_to_delete;
                cout << "Enter Patient Token Number to delete: ";
                cin >> token_number_to_delete;
                deletePatient(token_number_to_delete);
                break;
                
            case 4:
                searchPatient();
                break;
                
            case 5:
                cout << "Exiting the system.\n";
                freeMemory();
                return 0;
                
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }
}
