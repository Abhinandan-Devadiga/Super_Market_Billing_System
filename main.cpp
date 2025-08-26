#include <iostream>
#include <fstream>
#include <iomanip>
#include <string.h>
using namespace std;

class Item {
    int code;
    char name[50];
    float price;
    int quantity;

public:
    void input() {
        cout << "Enter Item Code: "; cin >> code;
        cout << "Enter Item Name: "; cin.ignore(); cin.getline(name, 50);
        cout << "Enter Price: "; cin >> price;
        cout << "Enter Quantity: "; cin >> quantity;
    }

    void display() {
        cout << left << setw(10) << code
             << setw(20) << name
             << setw(10) << price
             << setw(10) << quantity << endl;
    }

    int getCode() { return code; }
    float getPrice() { return price; }
    int getQuantity() { return quantity; }
    char* getName() { return name; }

    void update(int qty, float newPrice) {
        quantity = qty;
        price = newPrice;
    }
};

// ---------------- Admin Functions ----------------

void addItem() {
    ofstream file("items.dat", ios::binary | ios::app);
    Item it;
    it.input();
    file.write((char*)&it, sizeof(it));
    file.close();
    cout << "\n✅ Item Added Successfully!\n";
}

void listItems() {
    ifstream file("items.dat", ios::binary);
    Item it;
    cout << left << setw(10) << "Code"
         << setw(20) << "Name"
         << setw(10) << "Price"
         << setw(10) << "Quantity" << endl;
    cout << "------------------------------------------------\n";

    while(file.read((char*)&it, sizeof(it))) {
        it.display();
    }
    file.close();
}

void deleteItem(int code) {
    ifstream file("items.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    Item it;
    bool found = false;
    while(file.read((char*)&it, sizeof(it))) {
        if(it.getCode() == code) {
            found = true; // skip writing this one
        } else {
            temp.write((char*)&it, sizeof(it));
        }
    }
    file.close();
    temp.close();
    remove("items.dat");
    rename("temp.dat", "items.dat");

    if(found) cout << "\n✅ Item Deleted Successfully!\n";
    else cout << "\n❌ Item Not Found!\n";
}

void updateItem(int code) {
    fstream file("items.dat", ios::in | ios::out | ios::binary);
    Item it;
    bool found = false;

    while(file.read((char*)&it, sizeof(it))) {
        if(it.getCode() == code) {
            cout << "Enter new Quantity: ";
            int qty; cin >> qty;
            cout << "Enter new Price: ";
            float pr; cin >> pr;
            it.update(qty, pr);

            file.seekp(-sizeof(it), ios::cur);
            file.write((char*)&it, sizeof(it));
            found = true;
            cout << "\n✅ Item Updated Successfully!\n";
            break;
        }
    }
    file.close();
    if(!found) cout << "\n❌ Item Not Found!\n";
}

// ---------------- Customer Functions ----------------

void customerMenu() {
    ifstream file("items.dat", ios::binary);
    Item it;
    int code, qty;
    float total = 0;

    cout << "\n----- Available Items -----\n";
    listItems();

    cout << "\nEnter 0 to stop purchasing.\n";
    while(true) {
        cout << "\nEnter Item Code to Buy: ";
        cin >> code;
        if(code == 0) break;

        cout << "Enter Quantity: ";
        cin >> qty;

        // search item
        bool found = false;
        file.clear();
        file.seekg(0);
        while(file.read((char*)&it, sizeof(it))) {
            if(it.getCode() == code) {
                if(qty <= it.getQuantity()) {
                    cout << "Added " << qty << " x " << it.getName() 
                         << " @ Rs." << it.getPrice() << endl;
                    total += qty * it.getPrice();
                } else {
                    cout << "❌ Not enough stock available!\n";
                }
                found = true;
                break;
            }
        }
        if(!found) cout << "❌ Item Not Found!\n";
    }
    cout << "\n------ Final Bill ------\n";
    cout << "Total Amount: Rs." << total << endl;
    cout << "-------------------------\n";
    file.close();
}

// ---------------- Main Menu ----------------

int main() {
    int choice, code;

    while(true) {
        cout << "\n==============================\n";
        cout << " Super Market Billing System\n";
        cout << "==============================\n";
        cout << "1. Admin Menu\n";
        cout << "2. Customer Menu\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1: {
                int adminChoice;
                cout << "\n--- Admin Menu ---\n";
                cout << "1. Add Item\n";
                cout << "2. Update Item\n";
                cout << "3. Delete Item\n";
                cout << "4. List Items\n";
                cout << "5. Back\n";
                cout << "Enter choice: ";
                cin >> adminChoice;

                switch(adminChoice) {
                    case 1: addItem(); break;
                    case 2: cout << "Enter code to update: "; cin >> code; updateItem(code); break;
                    case 3: cout << "Enter code to delete: "; cin >> code; deleteItem(code); break;
                    case 4: listItems(); break;
                    case 5: break;
                    default: cout << "❌ Invalid Choice!\n";
                }
                break;
            }

            case 2: customerMenu(); break;
            case 3: cout << "Exiting...\n"; return 0;
            default: cout << "❌ Invalid Choice!\n";
        }
    }
}
