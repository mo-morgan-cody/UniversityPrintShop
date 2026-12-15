#include <iostream>
#include "PaperStock.h"

using namespace std;

int main() {

    PaperStock paperStock;

    int choice;
    int id;
    int quantity;
    string name;

    do {
        cout << "\n========== PAPER STOCK MANAGEMENT ==========\n";
        cout << "1. Receive New Paper\n";
        cout << "2. Check Paper Stock\n";
        cout << "3. Issue Paper\n";
        cout << "4. Display All Papers\n";
        cout << "0. Exit\n";
        cout << "============================================\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Enter Paper ID: ";
            cin >> id;

            cout << "Enter Paper Name: ";
            cin >> ws;
            getline(cin, name);

            cout << "Enter Quantity: ";
            cin >> quantity;

            paperStock.receivePaper(id, name, quantity);
            break;

        case 2:
            cout << "Enter Paper ID: ";
            cin >> id;

            paperStock.checkStock(id);
            break;

        case 3:
            cout << "Enter Paper ID: ";
            cin >> id;

            cout << "Enter Quantity: ";
            cin >> quantity;

            paperStock.issuePaper(id, quantity);
            break;

        case 4:
            paperStock.listStock();
            break;

        case 0:
            cout << "Exiting Paper Stock Management...\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}