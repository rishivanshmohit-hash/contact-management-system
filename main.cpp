#include <iostream>
#include <fstream>
#include <string>
#include <limits>
using namespace std;

class Contact {
public:
    string name;
    string phone;
    string email;
};

class ContactManager {
    Contact contacts[100];
    int count = 0;

public:
    // Load saved contacts when the program starts
    ContactManager() {
        ifstream file("contacts.txt");

        while (count < 100 &&
               getline(file, contacts[count].phone, '|') &&
               getline(file, contacts[count].name, '|') &&
               getline(file, contacts[count].email)) {
            count++;
        }

        file.close();
    }

    // Save all contacts in a text file
    void saveToFile() {
        ofstream file("contacts.txt");

        for (int i = 0; i < count; i++) {
            file << contacts[i].phone << "|"
                 << contacts[i].name << "|"
                 << contacts[i].email << endl;
        }

        file.close();
    }

    int findContact(string phone) {
        for (int i = 0; i < count; i++) {
            if (contacts[i].phone == phone) {
                return i;
            }
        }
        return -1;
    }

    void addContact() {
        if (count >= 100) {
            cout << "Contact limit reached!\n";
            return;
        }
        Contact c;

        cout << "Enter phone number: ";
        getline(cin, c.phone);

        if (findContact(c.phone) != -1) {
            cout << "Contact already exists!\n";
            return;
        }

        cout << "Enter name: ";
        getline(cin, c.name);

        cout << "Enter email: ";
        getline(cin, c.email);
        if (c.phone.empty() ||
        c.name.empty() || c.email.empty()) {
            cout << "All fields are required\n";
            return;
        }

        contacts[count] = c;
        count++;

        saveToFile();
        cout << "Contact added successfully!\n";
    }

    void displayContacts() {
        if (count == 0) {
            cout << "No contacts available!\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            cout << "\nName: " << contacts[i].name;
            cout << "\nPhone: " << contacts[i].phone;
            cout << "\nEmail: " << contacts[i].email;
            cout << "\n";
        }
    }
    void totalContacts() {
        cout << "\nTotal Contacts:" << count << endl;
    }
    void searchContactByName() {
    string name;
    bool found = false;

    cout << "\nEnter name to search: ";
    getline(cin, name);

    for (int i = 0; i < count; i++) {
        if (contacts[i].name == name) {
            cout << "\nContact Found!";
            cout << "\nName: " << contacts[i].name;
            cout << "\nPhone: " << contacts[i].phone;
            cout << "\nEmail: " << contacts[i].email;
            cout << "\n";

            found = true;
        }
    }

    if (found == false) {
        cout << "Contact not found!\n";
    }
}
    void searchContact() {
        string phone;

        cout << "Enter phone number to search: ";
        getline(cin, phone);

        int index = findContact(phone);

        if (index == -1) {
            cout << "Contact not found!\n";
        } else {
            cout << "\nContact found";
            cout << "\nName: " << contacts[index].name;
            cout << "\nPhone: " << contacts[index].phone;
            cout << "\nEmail: " << contacts[index].email << endl;
        }
    }

    void editContact() {
        string phone;

        cout << "Enter phone number to edit: ";
        getline(cin, phone);

        int index = findContact(phone);

        if (index == -1) {
            cout << "Contact not found!\n";
            return;
        }

        cout << "Enter new name: ";
        getline(cin, contacts[index].name);

        cout << "Enter new email: ";
        getline(cin, contacts[index].email);

        saveToFile();
        cout << "Contact updated successfully!\n";
    }

    void deleteContact() {
        string phone;

        cout << "Enter phone number to delete: ";
        getline(cin, phone);

        int index = findContact(phone);

        if (index == -1) {
            cout << "Contact not found!\n";
            return;
        }
        int confirm;

cout << "\nAre you sure you want to delete?";
cout << "\n1. Yes";
cout << "\n2. No";
cout << "\nEnter choice: ";

cin >> confirm;
cin.ignore(numeric_limits<streamsize>::max(), '\n');

if (confirm != 1) {
    cout << "Delete cancelled!\n";
    return;
}
        for (int i = index; i < count - 1; i++) {
            contacts[i] = contacts[i + 1];
        }

        count--;
        saveToFile();

        cout << "Contact deleted successfully!\n";
    }
};

int main() {
    ContactManager manager;
    int choice;
    cout << "\n7. Total Contacts";
    cout << "\n8. search Contact by Name";

    do {
        cout << "\n========================";
        cout << "\n CONTACT MANAGEMENT SYSTEM";
        cout << "\n========================";
        cout << "\n1. Add Contact";
        cout << "\n2. Display Contacts";
        cout << "\n3. Search Contact";
        cout << "\n4. Edit Contact";
        cout << "\n5. Delete Contact";
        cout << "\n6. Exit";
        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                manager.addContact();
                break;
            case 2:
                manager.displayContacts();
                break;
            case 3:
                manager.searchContact();
                break;
            case 4:
                manager.editContact();
                break;
            case 5:
                manager.deleteContact();
                break;
            case 6:
                cout << "Thank you for using the system!\n";
                break;
            case 7:
                manager.totalContacts();
                break;
                case 8:
                manager.searchContactByName();
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}