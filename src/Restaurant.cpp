#include "../include/Restaurant.h"
#include "../include/Order.h"

Restaurant::Restaurant(int id, string n, string ad, bool st, int pt, string pn, string inf) 
: restaurantID(id), restaurantName(n), restaurantAddress(ad), restaurantStatus(st),
  preparationTime(pt), restaurantPhoneNumber(pn), restaurantInfo(inf) {}

Restaurant::~Restaurant() {
    for (auto item : menu) 
        delete item;
}

bool Restaurant::getStatus() const {
    return restaurantStatus;
}

int Restaurant::getID() const {
    return restaurantID;
}

int Restaurant::getPrepTime() const {
    return preparationTime;
}

string Restaurant::getName() const {
    return restaurantName;
}

string Restaurant::getAddress() const {
    return restaurantAddress;
}

string Restaurant::getPhoneNumber() const {
    return restaurantPhoneNumber;
}

string Restaurant::getInfo() const {
    return restaurantInfo;
}

void Restaurant::setStatus(bool s) {
    restaurantStatus = s;
}

void Restaurant::setInfo(string i) {
    restaurantInfo = i;
}

const vector <Item*>& Restaurant::getMenu() const {
    return menu;
}

void Restaurant::displayMenu() {
    cout << restaurantName << "'s menu:\n";

    for (auto item : menu) {
        cout << "------------------------------";
        cout <<  "\nID: " << item->getID();
        cout <<  "\nName: " << item->getName();
        cout <<  "\nInfo: " << item->getInfo();
        cout <<  "\nCost: " << item->getCost();
        cout <<  "\nType: " << item->getType();
        cout <<  "\nIs available?: " << item->getAvailable();
    }

    cout << "------------------------------\n";
}

void Restaurant::addMenuItem(Item* item) {
    menu.push_back(item);
}

void Restaurant::remMenuItem(int itemID) {

    for (int i = 0; i < menu.size(); ++i)
        if (menu[i]->getID() == itemID) {
            cout << menu[i]->getName() << " has been deleted from menu.\n";
            delete menu[i];
            menu.erase(menu.begin() + i);
            return;
        }

    cout << "Sorry! this item wasn't found.\n";
}

void Restaurant::addOrder(Order* o) {
    orders.push_back(o);
}

const vector <Order*>& Restaurant::getOrders() const {
    return orders;
}

void Restaurant::setOrderStatus(int oid, string s) {
    for (auto order : orders)
        if (order->getOrderID() == oid) {
            order->setStatus(s);
            return;
        }

    cout << "Order not found!\n";
}