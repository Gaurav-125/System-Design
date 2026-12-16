#ifndef ORDER_MANAGER_H
#define ORDER_MANAGER_H

#include "../models/Order.h"
#include<vector>
#include<iostream>
using namespace std;

class OrderManager{
private:
    vector<Order*> orders;
    static OrderManager* instance;

    OrderManager(){
        // private constructor, so only single instance can be created
    }
public:
    static OrderManager* getInstance(){
        if(!instance){
            instance=new OrderManager();
        }
        return instance;
    }

    void addOrder(Order* order){
        orders.push_back(order);
    }

    void listOrder(){
        cout<<"------ALL ORDERS----";
        for(auto order:orders){
                cout<<order->getType()<<" Order for "<<order->getUser()->getName()
                                <<" Total amount: "<<order->getTotal()
                                <<" at: "<<order->getSchedule()<<'\n';
        }
    }
};

OrderManager* OrderManager::instance=nullptr;

#endif