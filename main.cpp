#include <iostream>
using namespace std;
#include "PaperStock/PaperStock.h"
#include "CustomerList.h"
#include "PrintQueue.h"
#include "CompletedHistory.h"
#include "ServiceManager.h"

void showMenu() {
    cout << "\n========================================" << endl;
    cout << "          UNIVERSITY PRINT SHOP" << endl;
    cout << "========================================" << endl;
    cout << "1. Register customer" << endl;
    cout << "2. Find customer" << endl;
    cout << "3. List customers" << endl;
    cout << "4. Show services" << endl;
    cout << "5. Submit print job" << endl;
    cout << "6. Show waiting jobs" << endl;
    cout << "7. Cancel waiting job" << endl;
    cout << "8. Process next job" << endl;
    cout << "9. History oldest first" << endl;
    cout << "10. History newest first" << endl;
    cout << "11. Change service price" << endl;
    cout << "12. Undo price change" << endl;
    cout << "13. Paper Stock Management" << endl;
    cout << "0. Exit" << endl;
    cout << "========================================" << endl;
}


void registerCustomer(CustomerList& customers) {
    Customer c;

    cout << "Customer ID: ";
    cin >> c.id;
    if (cin.fail()) {               // user typed something that wasnot a number
        cin.clear();                //re run the cin
        cin.ignore(1000, '\n');     //clear the incorrect words from the buffer
        cout << "Invalid input; customer not registered." << endl;
        return;
    }
    if (c.id <= 0) {
        cout << "Customer ID must be positive." << endl;
        return;
    }

    cin.ignore(1000, '\n');         // نمسح الانتر اللي سايبه عشان (getline) تشتغل صح
    cout << "Customer name: ";
    getline(cin, c.name);           // getline : بتقرا الاسم كله بالمسافات بتاعته
    if (c.name.length() == 0) {
        cout << "Name cannot be empty; customer not registered." << endl;
        return;
    }

    customers.addCustomer(c);
}

void findCustomer(CustomerList& customers) {
    int id;
    cout << "Customer ID: ";
    cin >> id;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input." << endl;
        return;
    }

    Customer found;
    if (customers.getCustomer(id, found)) {
        cout << "Customer found: " << found.id << " | " << found.name << endl;
    }
    else {
        cout << "Customer not found." << endl;
    }
}

void listCustomers(CustomerList& customers) {
    customers.displayCustomers();
}


void showServices(ServiceManager& services) {
    services.displayServices();
}

void submitPrintJob(CustomerList& customers, PrintQueue& queue,ServiceManager& services, int& nextJobID) {
    PrintQueue::PrintJob job;
    if (queue.isFull()) {
        cout << "Queue is full; job not added." << endl;
        return;
    }
    cout << "Customer ID: ";
    cin >> job.customerID;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input; job not added." << endl;
        return;
    }
    if (!customers.findCustomer(job.customerID)) {
        cout << "Customer not found; job not added." << endl;
        return;
    }
    cout << "Service ID: ";
    cin >> job.serviceID;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input; job not added." << endl;
        return;
    }
    job.unitPrice = services.getPrice(job.serviceID);
    if (job.unitPrice < 0) {
        cout << "Invalid service ID; job not added." << endl;
        return;
    }
    cout << "Number of pages: ";
    cin >> job.pages;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input; job not added." << endl;
        return;
    }
    if (job.pages <= 0) {
        cout << "Page count must be positive; job not added." << endl;
        return;
    }
    job.jobID = nextJobID;
    nextJobID++;
    job.total = job.pages * job.unitPrice;
    queue.enqueue(job);
    cout << "Job " << job.jobID << " added to waiting queue." << endl;
    cout << "Unit price: EGP " << job.unitPrice << " | Total: EGP " << job.total << endl;
}
void showWaitingJobs(PrintQueue& queue, ServiceManager& services) {
    queue.displayQueue(services);
}

void cancelWaitingJob(PrintQueue& queue) {
    int jobID;
    cout << "Job ID: ";
    cin >> jobID;
    if (cin.fail()) {               // user typed something that wasnot a number
        cin.clear();                // //re run the cin
        cin.ignore(1000, '\n');     //clear the incorrect words from the buffer
        cout << "Invalid input; nothing cancelled." << endl;
        return;
    }
    queue.cancelJob(jobID);
}

void processNextJob(PrintQueue& queue, CompletedHistory& history) {
    if (queue.isEmpty()) {
        cout << "No waiting jobs to process." << endl;
        return;
    }
    PrintQueue::PrintJob job = queue.dequeue();
    history.addCompletedJob(job);
    cout << "Processed job " << job.jobID << " | Customer " << job.customerID
         << " | Total EGP " << job.total << endl;
}

void showOldestHistory(CompletedHistory& history, ServiceManager& services) {
    history.printForward(services);
}

void showNewestHistory(CompletedHistory& history, ServiceManager& services) {
    history.printBackward(services);
}

void changeServicePrice(ServiceManager& services) {
    int serviceID;
    int newPrice;

    cout << "Service ID: ";
    cin >> serviceID;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input; price not changed." << endl;
        return;
    }

    cout << "New price: ";
    cin >> newPrice;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input; price not changed." << endl;
        return;
    }
    services.updatePrice(serviceID, newPrice);
}
void undoPriceChange(ServiceManager& services) {
    services.undoPriceChange();
}
void paperStockMenu(PaperStock& paperStock) {
    int choice;
    int id;
    int quantity;
    string name;

    do {
        cout << "\n========================================\n";
        cout << "          PAPER STOCK MANAGEMENT\n";
        cout << "========================================\n";
        cout << "1. Receive Paper\n";
        cout << "2. Check Paper Stock\n";
        cout << "3. Issue Paper\n";
        cout << "4. Display All Papers\n";
        cout << "0. Back to Main Menu\n";
        cout << "========================================\n";

        cout << "Choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {

        case 1:
            cout << "Paper ID: ";
            cin >> id;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid ID.\n";
                break;
            }

            cout << "Paper Name: ";
            cin >> ws;
            getline(cin, name);

            cout << "Quantity: ";
            cin >> quantity;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid quantity.\n";
                break;
            }

            paperStock.receivePaper(id, name, quantity);
            break;

        case 2:
            cout << "Paper ID: ";
            cin >> id;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid ID.\n";
                break;
            }

            paperStock.checkStock(id);
            break;

        case 3:
            cout << "Paper ID: ";
            cin >> id;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid ID.\n";
                break;
            }

            cout << "Quantity: ";
            cin >> quantity;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid quantity.\n";
                break;
            }

            paperStock.issuePaper(id, quantity);
            break;

        case 4:
            paperStock.listStock();
            break;

        case 0:
            cout << "Returning to Main Menu...\n";
            break;

        default:
            cout << "Invalid menu option.\n";
        }

    } while (choice != 0);
}
int main() {
    int choice = -1;
    CustomerList customers;
    PrintQueue queue;
    CompletedHistory history;
    ServiceManager services;
    PaperStock paperStock;
    int nextJobID = 101;
    do {
        showMenu();
        cout << "Choice: ";
        cin >> choice;
        if (cin.fail()) {
            if (cin.eof()) {        // المدخلات خلصت فبنخرج بدل ما نلف على الفاضي
                break;
            }
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input; please enter a menu number." << endl;
            choice = -1;
            continue;
        }
        switch (choice) {
            case 1:
            {
                registerCustomer(customers);
                break;
            }
            case 2:
            {
                findCustomer(customers);
                break;
            }
            case 3:
            {
                listCustomers(customers);
                break;
            }
            case 4:
            {
                showServices(services);
                break;
            }
            case 5:
            {
                submitPrintJob(customers, queue, services, nextJobID);
                break;
            }
            case 6:
            {
                showWaitingJobs(queue, services);
                break;
            }
            case 7:
            {
                cancelWaitingJob(queue);
                break;
            }
            case 8:
            {
                processNextJob(queue, history);
                break;
            }
            case 9:
            {
                showOldestHistory(history, services);
                break;
            }
            case 10:
            {
                showNewestHistory(history, services);
                break;
            }
            case 11:
            {
                changeServicePrice(services);
                break;
            }
            case 12:
            {
                undoPriceChange(services);
                break;
            }
            case 13:
            {
                paperStockMenu(paperStock);
                break;
            }
            case 0:
            {
                cout << "Thank you for using the Print Shop. Goodbye." << endl;
                break;
            }
            default:
            {
                cout << "Invalid menu option." << endl;
                break;
            }
        }
    } while (choice != 0);

    return 0;
}
