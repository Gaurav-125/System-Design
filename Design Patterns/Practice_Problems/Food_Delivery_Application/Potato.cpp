#include<vector>
#include<string>
#include "models/User.h"
#include "models/Cart.h"
#include "models/Restaurant.h"
#include "managers/OrderManager.h"
#include "managers/RestaurantManager.h"
#include "strategies/PaymentStrategy.h"
#include "strategies/UPIpaymentStrategy.h"
#include "factories/NowOrderFactory.h"
#include "factories/ScheduledOrderFactory.h"
#include "services/NotificationService.h"
#include "utils/TimeUtils.h"

using namespace std;

class Potato{
public:
    Potato(){

    }

    void initializeRestaurant(){
        Restaurant* restaurant1=new Restaurant("Taj","Delhi");
        restaurant1->addMenuItem(MenuItem("1","Pizza",120));
        restaurant1->addMenuItem(MenuItem("2","Noodles",150));

        Restaurant* restaurant2=new Restaurant("Merigold","Mumbai");
        restaurant2->addMenuItem(MenuItem("1","Pasta",200));
        restaurant2->addMenuItem(MenuItem("2","Maggie",130));
        
        Restaurant* restaurant3=new Restaurant("FoodJunction","Chennai");
        restaurant3->addMenuItem(MenuItem("1","Dosa",250));
        restaurant3->addMenuItem(MenuItem("2","Idli",50));

        Restaurant* restaurant4=new Restaurant("VTR","Bhubaneswar");
        restaurant4->addMenuItem(MenuItem("1","Masala Dosa",70));
        restaurant4->addMenuItem(MenuItem("2","Chole Bhature",50));

        RestaurantManager* restaurantManager=RestaurantManager::getInstance();
        restaurantManager->addRestaurant(restaurant1);
        restaurantManager->addRestaurant(restaurant2);
        restaurantManager->addRestaurant(restaurant3);
        restaurantManager->addRestaurant(restaurant4);
    }

    vector<Restaurant*> searchRestaurants(const string& location){
        return RestaurantManager::getInstance()->searchByLocation(location);
    }

    void selectRestaurant(User* user,Restaurant* restaurant){
        Cart* cart=user->getCart();
        cart->setRestaurant(restaurant);
    }

    void addToCart(User* user,const string itemCode){
        Restaurant* restaurant=user->getCart()->getRestaurant();
        if(!restaurant){
            cout<<"Please select a restaurant first....\n";
            return;
        }
        vector<MenuItem> menuitems=restaurant->getMenu();

        for(const auto item: menuitems){
            if(item.getCode()==itemCode){
                user->getCart()->addItem(item);
                break;
            }
        }
    }

    Order* checkOutNow(User* user, const string& orderType, PaymentStrategy* paymentstrategy){
        return checkOut(user, orderType, paymentstrategy, new NowOrderFactory());
    }

    Order* checkOutScheduled(User* user, const string& orderType, PaymentStrategy* paymentStrategy, const string& scheduleTime){
        return checkOut(user, orderType, paymentStrategy, new ScheduledOrderFactory(scheduleTime));
    }

    Order* checkOut(User* user, const string& orderType,
                PaymentStrategy* paymentstrategy, OrderFactory* orderFactory){
        
        if(user->getCart()->isempty()) return nullptr;

        Cart* userCart=user->getCart();
        Restaurant* orderRestaurant=userCart->getRestaurant();
        vector<MenuItem> itemsOrdered=userCart->getItems();
        double totalcost=userCart->getTotalCost();

        Order* order=orderFactory->createOrder(user, userCart, orderRestaurant, itemsOrdered, paymentstrategy, totalcost, orderType);
        OrderManager::getInstance()->addOrder(order);
        return order;
    }

    void payForOrder(User* user, Order* order){
        bool isPaymentSuccess=order->processPayment();

        if(isPaymentSuccess){
            NotificationService* notification=new NotificationService();
            notification->notify(order);
            user->getCart()->clear();
        }
    }

    void printUserCart(User* user){
        cout<<"Cart Items......\n";
        for(const auto& item:user->getCart()->getItems()){
            cout<<item.getCode()<<": "<<item.getName()<<" Price: "<<item.getPrice()<<'\n';
        }
        cout<<"Total cost: "<<user->getCart()->getTotalCost()<<'\n';
    }
};