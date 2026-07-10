#include "../include/Restaurant.h"
#include "../include/Order.h"
#include "../include/Color.h"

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

void Restaurant::setName(string n) {
    restaurantName = n;
}

void Restaurant::setAddress(string a) {
    restaurantAddress = a;
}

void Restaurant::setStatus(bool s) {
    restaurantStatus = s;
}

void Restaurant::setInfo(string i) {
    restaurantInfo = i;
}

void Restaurant::setPrepTime(int pt) {
    preparationTime = pt;
}

void Restaurant::setPhoneNumber(string pn) {
    restaurantPhoneNumber = pn;
}

const vector<Item *> &Restaurant::getMenu() const {
    return menu;
}

void Restaurant::displayMenu() const {
    if (menu.empty()) {
        cout << Color::RED << "Oops! Menu is empty.\n"
             << Color::RESET;
        return;
    }

    cout << Color::BLUE << "\n"
         << restaurantName << "'s menu: \n";
    cout << "=======================================\n";

    for (auto item : menu) {
        cout << Color::BLUE << "ID: " << item->getID() << "\n";
        cout << "Name: " << item->getName() << "\n";
        cout << "Info: " << item->getInfo() << "\n";
        cout << "Cost: " << item->getCost() << "$\n";
        cout << "Type: " << item->getType() << "\n";

        if (item->getAvailable())
            cout << Color::GREEN << "Available\n";
        else
            cout << Color::RED << "Unavailable\n";

        if (item->getID() == menu[menu.size() - 1]->getID())
            cout << Color::BLUE << "=======================================\n"
                 << Color::RESET;
        else
            cout << Color::BLUE << "- - - - - - - - - - - - - - - - - - - -\n"
                 << Color::RESET;
    }
}

void Restaurant::addMenuItem(Item *item) {
    menu.push_back(item);
}

void Restaurant::remMenuItem(int itemID) {

    for (int i = 0; i < menu.size(); ++i)
        if (menu[i]->getID() == itemID) {
            cout << Color::GREEN << menu[i]->getName()
                 << " has been deleted from menu.\n"
                 << Color::RESET;
            delete menu[i];
            menu.erase(menu.begin() + i);
            return;
        }

    cout << Color::RED << "Sorry! This item wasn't found.\n"
         << Color::RESET;
}

void Restaurant::addOrder(Order *o) {
    orders.push_back(o);
}

const vector<Order *> &Restaurant::getOrders() const {
    return orders;
}

void Restaurant::setOrderStatus(int oid, string s) {
    for (auto order : orders)
        if (order->getOrderID() == oid) {
            order->setStatus(s);
            return;
        }

    cout << Color::RED << "Order not found!\n"
         << Color::RESET;
}