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

    Service services[3];            // Array: الخدمات
    PriceChange priceChanges[20];   // Array Stack: تغييرات الأسعار
    int top;                        // -1 = empty --- 19 = full

public:
    ServiceManager();

    void displayServices();
    void updatePrice(int serviceIDv, int newPrice);
    void undoPriceChange();

    string getServiceName(int id);
    int getPrice(int id);           // بترجّع -1 لو الخدمة مش موجودة

    bool isStackEmpty();
    bool isStackFull();
};
