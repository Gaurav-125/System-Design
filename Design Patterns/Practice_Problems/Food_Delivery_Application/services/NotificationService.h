#ifndef NOTIFICATION_SERVICE
#define NOTIFICATION_SERVICE

#include <iostream>
#include "../models/Order.h"
#include "../models/MenuItem.h"
using namespace std;

class NotificationService{
public:
    static void notify(Order* order){
        cout<<"\nNotification: new order: "<<order->getType()<<" order placed.\n";
        cout<<"Order id: "<<order->getOrderId()<<'\n';
        cout<<"Customer: "<<order->getUser()->getName()<<'\n';
        cout<<"Restaurant: "<<order->getRestaurant()->getName()<<'\n';
        cout<<"Items ordered..........\n";

        const vector<MenuItem>& items=order->getItems();
        for(const auto& item:items){
            // cout<<item.getName()<<"";
        }

        cout<<"Total: "<<order->getTotal()<<'\n';
        cout<<"Scheduled for: "<<order->getSchedule()<<'\n';
        cout<<"Payment Done\n";
    }
};

#endif