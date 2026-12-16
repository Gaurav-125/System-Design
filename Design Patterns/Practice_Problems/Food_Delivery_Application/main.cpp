#include <iostream>
#include "Potato.cpp"

int main(){
    Potato* potato=new Potato();

    User* user=new User(1,"Aman","Delhi");
    cout<<"User: "<<user->getName();

    vector<Restaurant*> restauranlist=potato->searchRestaurants("Delhi");

    if(restauranlist.empty()){
        cout<<"No restaurant Found........\n";
        return 0;
    }

    cout<<"Found Restaurant.....\n";
    for(auto restaurant:restauranlist){
        cout<<restaurant->getName()<<'\n';
    }

    potato->selectRestaurant(user, restauranlist[0]);

    cout<<"Selected Restaurant: "<<restauranlist[0]->getName()<<'\n';

    potato->addToCart(user,"1");
    potato->addToCart(user,"2");

    potato->printUserCart(user);

    Order* order=potato->checkOutNow(user, "Delivery", new UPIpaymentStrategy("124456776544"));

    potato->payForOrder(user,order);

    delete potato;
    delete user;
    
    return 0;
}