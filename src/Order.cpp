#include "../include/Restaurant.h"
#include "../include/Order.h"
#include "../include/User.h"
#include "../include/Item.h"


Order::Order(Customer* c, Restaurant* r) : customer(c), restaurant(r) {}

Order::Order(int id, Customer* c, Restaurant* r, string s) 
: orderID(id), customer(c), restaurant(r), status(s) {}

Order::~Order() {
    items.clear();
}

void Order::addItem(Item* item) {
    items.push_back(item);
}

void Order::remItem(int itemID) {
    for (int i = 0; i < items.size(); ++i) 
        if (items[i]->getID() == itemID) {
            cout << items[i]->getName() << " has been deleted from order.\n";
            items.erase(items.begin() + i);
            return;
        }

    cout << "Sorry! this item wasn't found.\n";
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

string Order::getStatus() const {
    return status;
}

int Order::getOrderID() const {
    return orderID;
}

Customer* Order::getCustomer() const {
    return customer;
}

void Order::display() {
    cout << customer->getName() << "'s order:\n";

    for (auto item : items) {
        cout << "------------------------------";
        cout <<  "\nID: " << item->getID();
        cout <<  "\nName: " << item->getName();
        cout <<  "\nInfo: " << item->getInfo();
        cout <<  "\nCost: " << item->getCost();
        cout <<  "\nIs available?: " << item->getAvailable();
    }

    cout << "------------------------------\n";
}