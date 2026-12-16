#ifndef CART_H
#define CART_H

#include<iostream>
#include<string>
#include<vector>
#include "MenuItem.h"
#include "Restaurant.h"

using namespace std;

class Cart{
private:
    Restaurant* restaurant;
    vector<MenuItem> items;
public:
    Cart(){
        restaurant=nullptr;
    }

    void addItem(const MenuItem& item){
        if(!restaurant){
            cerr<<"Select a restaurant before adding item in cart.......\n";
            return;
        }
        items.push_back(item);
    }

    double getTotalCost(){
        double total=0;
        for(auto it:items){
            total+=it.getPrice();
        }
        return total;
    }

    bool isempty(){
        return (!restaurant || items.empty());
    }

    void clear(){
        items.clear();
        restaurant=nullptr;
    }

    void setRestaurant(Restaurant* r){
        restaurant=r;
    }

    Restaurant* getRestaurant(){
        return restaurant;
    }

    const vector<MenuItem> getItems() const{
        return items;
    }
};

#endif