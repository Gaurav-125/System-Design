#ifndef ORDER_FACTORY_H
#define ORDER_FACTORY_H

#include<iostream>
#include<vector>
#include<string>
#include "../models/Order.h"
#include "../models/Cart.h"
#include "../models/Restaurant.h"
#include "../strategies/PaymentStrategy.h"

using namespace std;

class OrderFactory{
public:
    virtual Order* createOrder(User* user, Cart* cart, Restaurant* restaurant, vector<MenuItem>& menu,
                            PaymentStrategy* paymentstrategy, double total, const string& orderType) = 0;
    virtual ~OrderFactory() {}
};

#endif