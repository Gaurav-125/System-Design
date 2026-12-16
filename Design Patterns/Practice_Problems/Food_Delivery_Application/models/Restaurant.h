#ifndef RESTAURANT_H
#define RESTAURANT_H

#include<iostream>
#include<string>
#include<vector>
#include "MenuItem.h"

using namespace std;

class Restaurant{
private:
    static int nextRestaurantId;
    int restaurantId;
    string name;
    string location;
    vector<MenuItem> menu;
public:
    Restaurant(const string& name,const string& location){
        this->name=name;
        this->location=location;
        this->restaurantId=++nextRestaurantId;
    }

    ~Restaurant(){
        cout<<"Destroying Restaurant: "<<this->name<<'\n';
        menu.clear();
    }

    string getName(){
        return this->name;
    }

    void setName(const string& name){
        this->name=name;
    }

    string getLocation(){
        return this->location;
    }

    void setLocation(const string& location){
        this->location=location;
    }

    void addMenuItem(const MenuItem& item){
        menu.push_back(item);
    }

    const vector<MenuItem> getMenu(){
        return menu;
    }
};

int Restaurant:: nextRestaurantId=0;

#endif