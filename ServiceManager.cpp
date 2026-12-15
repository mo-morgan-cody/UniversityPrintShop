#include <iostream>
using namespace std;
#include "ServiceManager.h"

ServiceManager::ServiceManager()
{
    top = -1;
    services[0] = {1, "Black-and-white", 2};
    services[1] = {2, "Colour", 5};
    services[2] = {3, "Photo printing", 10};
}

void ServiceManager::displayServices() {
    cout << "ID  Service             Price per page" << endl;

    cout << services[0].serviceID << "   " << services[0].serviceName
         << "     " << "EGP " << services[0].pricePerPage << endl;

    cout << services[1].serviceID << "   " << services[1].serviceName
         << "              " << "EGP " << services[1].pricePerPage << endl;

    cout << services[2].serviceID << "   " << services[2].serviceName
         << "      " << "EGP " << services[2].pricePerPage << endl;
}

int ServiceManager::getPrice(int id){
    for(int i = 0; i < 3; i++){
        if(services[i].serviceID == id){
            return services[i].pricePerPage;
        }
    }
    return -1;
}

string ServiceManager::getServiceName(int id){
    for(int i = 0; i < 3; i++){
        if(services[i].serviceID == id){
            return services[i].serviceName;
        }
    }
    return "Unknown";
}

bool ServiceManager::isStackFull(){
    return top == 19;
}

bool ServiceManager::isStackEmpty(){
    return top == -1;
}

// بنحفظ السعر القديم الاول وبعد كده نغيره
void ServiceManager::updatePrice(int serviceIDv, int newPrice){
    // الاول نتأكد ان الخدمه موجوده
    int index = -1;
    for(int i = 0; i < 3; i++){
        if(services[i].serviceID == serviceIDv){
            index = i;
        }
    }
    if(index == -1){
        cout << "Invalid service ID." << endl;
        return;
    }
    // وبعدها نتأكد ان السعر موجب
    if(newPrice <= 0){
        cout << "Price must be positive." << endl;
        return;
    }
    // وكمان نشوف الستاك مش مليان
    if(isStackFull()){
        cout << "Undo history is full. Price change rejected." << endl;
        return;
    }
    int oldPrice = services[index].pricePerPage;
    top++;
    priceChanges[top].serviceID = serviceIDv;
    priceChanges[top].previousPrice = oldPrice;
    services[index].pricePerPage = newPrice;
    cout << "Service " << serviceIDv << " price changed: EGP " << oldPrice
         << " to EGP " << newPrice << endl;
}

// بنرجع السعر القديم ونشيله من الستاك بس من غير ما نسجل حاجه جديده
void ServiceManager::undoPriceChange() {
    if(isStackEmpty()){
        cout << "No price changes to undo." << endl;
        return;
    }
    int id = priceChanges[top].serviceID;
    int previous = priceChanges[top].previousPrice;

    for(int i = 0; i < 3; i++){
        if(services[i].serviceID == id){
            services[i].pricePerPage = previous;
            break;
        }
    }
    top--;
    cout << "Undo complete: service " << id << " restored to EGP " << previous << endl;
}
