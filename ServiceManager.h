#pragma once
#include <iostream>
#include <string>
using namespace std;

class ServiceManager {
private:
    struct Service {
        int serviceID;
        string serviceName;
        int pricePerPage;
    };

    struct PriceChange {
        int serviceID;
        int previousPrice;
    };

    Service services[3];            // الخدمات كلها في مصفوفه
    PriceChange priceChanges[20];   // ستاك بنسجل فيه السعر القديم قبل ما نغيره
    int top;                        // -1 = empty --- 19 = full

public:
    ServiceManager();

    void displayServices();
    void updatePrice(int serviceIDv, int newPrice);
    void undoPriceChange();

    string getServiceName(int id);
    int getPrice(int id);           // لو الخدمه مش موجوده بترجع -1

    bool isStackEmpty();
    bool isStackFull();
};
