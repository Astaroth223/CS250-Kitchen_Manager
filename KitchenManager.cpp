#include "KitchenManager.h"
#include <iostream>

KitchenManager::KitchenManager() : nextOrderID(1), currentOrder(nullptr) {}

void KitchenManager::addNewOrder(const std::string& desc, OrderType type) {
    auto order = std::make_shared<Order>(nextOrderID++, desc, type);
    prepQueue.push(order);
    std::cout << "\nOrder added to prep queue.\n";
}

void KitchenManager::startPreparingNextOrder() {
    if (currentOrder != nullptr) {
        std::cout << "\nAn order is already being prepared.\n";
        return;
    }

    if (prepQueue.empty()) {
        std::cout << "\nNo orders in the prep queue.\n";
        return;
    }

    currentOrder = prepQueue.front();
    prepQueue.pop();
    currentOrder->setStatus(OrderStatus::Preparing);

    std::cout << "\nStarted preparing Order #" << currentOrder->getId() << ".\n";
}

void KitchenManager::markOrderAsComplete() {
    if (currentOrder == nullptr) {
        std::cout << "\nNo order is currently being prepared.\n";
        return;
    }

    currentOrder->setStatus(OrderStatus::Ready);
    completedOrders.push(currentOrder);
    std::cout << "\nOrder #" << currentOrder->getId() << " marked as READY.\n";

    currentOrder = nullptr;
}

void KitchenManager::servePickupOrder() {
    if (completedOrders.empty()) {
        std::cout << "\nNo completed orders available for pickup.\n";
        return;
    }

    auto order = completedOrders.top();
    completedOrders.pop();
    order->setStatus(OrderStatus::Served);

    std::cout << "\nServing Order:\n";
    order->print();
}

void KitchenManager::viewPrepQueue() const {
    if (prepQueue.empty()) {
        std::cout << "\nPrep queue is empty.\n";
        return;
    }

    std::cout << "\n--- Prep Queue (FIFO) ---\n";
    std::queue<std::shared_ptr<Order>> temp = prepQueue;

    while (!temp.empty()) {
        temp.front()->print();
        temp.pop();
    }
}

void KitchenManager::viewCompletedStack() const {
    if (completedOrders.empty()) {
        std::cout << "\nCompleted orders stack is empty.\n";
        return;
    }

    std::cout << "\n--- Completed Orders Stack (LIFO, Top First) ---\n";
    std::stack<std::shared_ptr<Order>> temp = completedOrders;

    while (!temp.empty()) {
        temp.top()->print();
        temp.pop();
    }
}
