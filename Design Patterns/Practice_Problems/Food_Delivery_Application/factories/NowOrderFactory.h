#ifndef NOW_ORDER_FACTORY
#define NOW_ORDER_FACTORY

#include "OrderFactory.h"
#include "../models/DeliveryOrder.h"
#include "../models/PickupOrder.h"
#include "../utils/TimeUtils.h"

using namespace std;

class NowOrderFactory: public OrderFactory{
public:
    Order* createOrder(User* user, Cart* cart, Restaurant* restaurant, vector<MenuItem>& menuItems,
                    PaymentStrategy* paymentstarategy, double total, const string& orderType ){
            Order* order=nullptr;
            if(orderType=="Delivery"){
                auto deliveryOrder=new DeliveryOrder();
                deliveryOrder->setAddress(user->getAddress());
                order=deliveryOrder;
            }else{
                auto pickupOrder=new PickupOrder();
                pickupOrder->setRestaurantAddress(restaurant->getLocation());
                order=pickupOrder;
            }
            order->setUser(user);
            order->setRestaurant(restaurant);
            order->setItems(menuItems);
            order->setPaymentStrategy(paymentstarategy);
            order->setSchedule(TimeUtils::getCurrentTime());
            order->setTotal(total);
            
            return order;
    }
};

#endif