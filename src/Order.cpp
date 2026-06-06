#include "../include/Restaurant.h"
#include "../include/Color.h"
#include "../include/Order.h"
#include "../include/User.h"
#include "../include/Item.h"

Order::Order(Customer* c, Restaurant* r) : customer(c), restaurant(r), totalCost(0) {}

Order::Order(int id, Customer* c, Restaurant* r, string s) 
: orderID(id), customer(c), restaurant(r), status(s) {}

Order::~Order() {
    items.clear();
}

void Order::addItem(Item* item) {
    items.push_back(item);
    totalCost += item->getCost();
}

void Order::remItem(int itemID) {
    for (int i = 0; i < items.size(); ++i) 
        if (items[i]->getID() == itemID) {
            totalCost -= items[i]->getCost();
            cout << Color::GREEN << items[i]->getName() << " has been deleted from order.\n" << Color::RESET;
            items.erase(items.begin() + i);
            return;
        }

    cout << Color::RED << "Sorry! This item wasn't found.\n" << Color::RESET;
}

void Order::clearItems() {
    items.clear();
}

void Order::setStatus(string s) {
    status = s;
}

void Order::setOrderID(int i) {
    orderID = i;
}

const vector <Item*>& Order::getItems() const {
    return items;
}

string Order::getStatus() {
    return status;
}

int Order::getOrderID() {
    return orderID;
}

double Order::getTotalCost() {
    return totalCost;
}

Customer* Order::getCustomer() {
    return customer;
}

Restaurant* Order::getRestaurant() {
    return restaurant;
}

void Order::display() {
    cout << Color::BLUE << "\n" << customer->getName() << "'s order: \n";
    cout << "=======================================\n";
    
    for (auto item : items) {
        cout << Color::BLUE
             <<  "ID: " << item->getID() << "\n";
        cout <<  "Name: " << item->getName() << "\n";
        cout <<  "Info: " << item->getInfo() << "\n";
        cout <<  "Cost: " << item->getCost() << "$\n";
        cout <<  "Type: " << item->getType() << "\n";
        cout <<  "Is available: " << (item->getAvailable() ? "YES" : "NO") << "\n";

        if (item->getID() == items[items.size() - 1]->getID())
            cout << "=======================================\n" << Color::RESET;
        else
            cout << "- - - - - - - - - - - - - - - - - - - -\n" << Color::RESET;
    }
}