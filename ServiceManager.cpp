#include <iostream>
using namespace std;
#include "ServiceManager.h"
//constractor
ServiceManager::ServiceManager() 
{
    top = -1;
    services[0] = {1 , "Black-and-white" , 2};
    services[1] = {2 , "Colour" , 5};
    services[2] = {3 , "Photo printing" , 10};
}

//Display Services

void ServiceManager::displayServices() {
    cout << "ID  Service             Price per page" << endl;

    cout << services[0].serviceID << "   " << services[0].serviceName
         << "     " << "EGP " << services[0].pricePerPage << endl;

    cout << services[1].serviceID << "   " << services[1].serviceName
         << "              " << "EGP " << services[1].pricePerPage << endl;

    cout << services[2].serviceID << "   " << services[2].serviceName
         << "      " << "EGP " << services[2].pricePerPage << endl;
}
//getting servise's price
double ServiceManager::getPrice(int id){
    for(int i = 0 ; i < 3 ; i++){
        if(services[i].serviceID == id){
            return services[i].pricePerPage;
        }
    }
    return -1;
}
//chick the stack if it full
bool ServiceManager::isStackFull(){
    return top == 19;
}
//chick the stack if it empty
bool ServiceManager::isStackEmpty(){
    return top == -1;
}
// Updating Service Price 
void ServiceManager::updatePrice(int serviceIDv, double newPrice){
    //chicking price limit
    if(newPrice <= 0){
        cout<<"invalid price ya 7ehlw"<<endl;
        return;
    }
    //chicking the stack statues
    if (isStackFull()) {
        cout << "Undo history is full! No more actions can be undone." << endl;
        return;
}
    for(int i = 0 ; i < 3 ; i++){
        if(services[i].serviceID == serviceIDv){
            //saving privious price
            top++;
            priceChanges[top].serviceID = serviceIDv;
            priceChanges[top].previousPrice = services[i].pricePerPage;
            //recording the new price
            services[i].pricePerPage = newPrice;
            cout<<"price added successfully!"<<endl;
            return;
        }
    }
    //if the id of service didn't have found
    cout<<"Invalid Service Id!"<<endl;
}


// Undo Last Price Change
void ServiceManager::undoPriceChange() {
    // check if stack is empty
    if (isStackEmpty()) {
        cout << "No price changes to undo." << endl;
        return;
    }

    // get the last price change (peek)
    int serviceIdv2 = priceChanges[top].serviceID;
    int previous_price = priceChanges[top].previousPrice;

    // restore the old price
    for (int i = 0; i < 3; i++) {
        if (services[i].serviceID == serviceIdv2) {
            services[i].pricePerPage = previous_price;
            break;
        }
    }

    top--;   // pop to remove the change and open space.

    cout << "Undo complete: service " << serviceIdv2
         << " restored to EGP " << previous_price << endl;
}
//getting service name
string ServiceManager::getServiceName(int id){
    for(int i = 0 ; i < 3 ; i++){
        if(services[i].serviceID == id){
            return services[i].serviceName;
        }
    }
    return "Unknown";
}
