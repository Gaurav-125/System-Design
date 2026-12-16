#ifndef RESTAURANT_MANAGER_H
#define RESTAURANT_MANAGER_H

#include<vector>
#include<algorithm>
#include<string>
#include "../models/Restaurant.h"

using namespace std;

class RestaurantManager{
private:
    vector<Restaurant*> restaurants;
    static RestaurantManager* instance;

    RestaurantManager(){

    }
public:
    static RestaurantManager* getInstance(){
        if(!instance){
            instance=new RestaurantManager();
        }
        return instance;
    }

    void addRestaurant(Restaurant* r){
        restaurants.push_back(r);
    }

    vector<Restaurant*> searchByLocation(string loc){
        vector<Restaurant*> result;
        transform(loc.begin(), loc.end(), loc.begin(), ::tolower);
        for(auto r:restaurants){
            string l=r->getLocation();
            transform(l.begin(), l.end(), l.begin(), ::tolower);
            if(l==loc){
                result.push_back(r);
            }
        }
        return result;
    }
};

RestaurantManager* RestaurantManager::instance=nullptr;

#endif