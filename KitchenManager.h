#ifndef KITCHEN_MANAGER_H
#define KITCHEN_MANAGER_H

#include <queue>
#include <stack>
#include <memory>
#include "Order.h"

class KitchenManager {
private:
    std::queue<std::shared_ptr<Order>> prepQueue;
    std::stack<std::shared_ptr<Order>> completedOrders;

    std::shared_ptr<Order> currentOrder;
    int nextOrderID;

public:
    KitchenManager();

    void addNewOrder(const std::string& desc, OrderType type);
    void startPreparingNextOrder();
    void markOrderAsComplete();
    void servePickupOrder();

    void viewPrepQueue() const;
    void viewCompletedStack() const;
};

#endif
