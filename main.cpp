
#include <iostream>
using namespace std;

#include "CustomerList.h"
#include "PrintQueue.h"
#include "CompletedHistory.h"
#include "ServiceManager.h"

// display main menu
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
    cout << "7. Process next job" << endl;
    cout << "8. History oldest first" << endl;
    cout << "9. History newest first" << endl;
    cout << "10. Change service price" << endl;
    cout << "11. Undo price change" << endl;
    cout << "0. Exit" << endl;
    cout << "========================================" << endl;
}


// register customer
void registerCustomer(CustomerList& customers) {
    Customer c;
    cout << "Enter Customer ID: ";
    cin >> c.id;
    cout << "Enter Customer Name: ";
    cin >> c.name;
    customers.addCustomer(c);
}
// find customer
void findCustomer(CustomerList& customers) {
    int id;
    cout << "Enter Customer ID: ";
    cin >> id;
    if (customers.findCustomer(id)) {
        cout << "Customer Found!" << endl;
    }
    else {
        cout << "Customer Not Found!" << endl;
    }
}
//display customers
void listCustomers(CustomerList& customers) {
    customers.displayCustomers();
}
//show services
void showServices(ServiceManager& services) {
    services.displayServices();
}
//submit print job
void submitPrintJob(CustomerList& customers, PrintQueue& queue,ServiceManager& services, int& nextJobID) {
    PrintQueue::PrintJob job;
    if (queue.isFull()) {
        cout << "Print Queue is Full!" << endl;
        return;
    }
    cout << "Enter Customer ID: ";
    cin >> job.customerID;
    if (!customers.findCustomer(job.customerID)) {
        cout << "Customer Not Found!" << endl;
        return;
    }
    services.displayServices();
    cout << "Enter Service ID: ";
    cin >> job.serviceID;
    job.unitPrice = services.getPrice(job.serviceID);
    if (job.unitPrice < 0) {
        cout << "Invalid Service ID!" << endl;
        return;
    }
    cout << "Enter Number of Pages: ";
    cin >> job.pages;
    if (job.pages <= 0) {
        cout << "Invalid Number of Pages!" << endl;
        return;
    }
    job.jobID = nextJobID++;
    job.total = job.pages * job.unitPrice;
    queue.enqueue(job);
    cout << "Print Job Added Successfully!" << endl;
    cout << "Job ID: " << job.jobID << endl;
    cout << "Total Cost: " << job.total << " EGP" << endl;
}
// show waiting jobs
void showWaitingJobs(PrintQueue& queue) {
    queue.displayQueue();
}
// Process Next Job
void processNextJob(PrintQueue& queue, CompletedHistory& history) {
    if (queue.isEmpty()) {
        cout << "No Waiting Jobs!" << endl;
        return;
    }
    PrintQueue::PrintJob job = queue.dequeue();
    history.addCompletedJob(job);
    cout << "Job Processed Successfully!" << endl;
    cout << "Job ID: " << job.jobID << endl;
}
// Show History Oldest First
void showOldestHistory(CompletedHistory& history, ServiceManager& services){
    history.printForward(services);
}
// Show History Newest First
void showNewestHistory(CompletedHistory& history, ServiceManager& services){
    history.printBackward(services);
}

// Change Service Price
void changeServicePrice(ServiceManager& services) {
    int serviceID;
    double newPrice;
    services.displayServices();
    cout << "Enter Service ID: ";
    cin >> serviceID;
    cout << "Enter New Price: ";
    cin >> newPrice;
    services.updatePrice(serviceID, newPrice);
}
// Undo Price Change
void undoPriceChange(ServiceManager& services) {
    services.undoPriceChange();
}

int main() {
    int choice;
    
    CustomerList customers;
    PrintQueue queue;
    CompletedHistory history;
    ServiceManager services;
    int nextJobID = 101;

    do {
        showMenu();
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1: {
                registerCustomer(customers);
                break;
            }
            case 2: {
                findCustomer(customers);
                break;
            }
            case 3: {
                listCustomers(customers);
                break;
            }
            case 4: {
                showServices(services);
                break;
            }
            case 5: {
                submitPrintJob(customers, queue, services, nextJobID);
                break;
            }
            case 6: {
                showWaitingJobs(queue);
                break;
            }
            case 7: {
                processNextJob(queue, history);
                break;
            }
            case 8: {
                showOldestHistory(history, services);
                break;
            }
            case 9: {
                showNewestHistory(history, services);
                break;
            }
            case 10: {
                changeServicePrice(services);
                break;
            }
            case 11: {
                undoPriceChange(services);
                break;
            }
            case 0: {
                cout << "Thank You For Using Print Shop App!"
                     << "Goodbye." << endl;
                break;
            }
            default: {
                cout << "Invalid choice." << endl;
                break;
            }
        }
    } while (choice != 0);
    return 0;
}
