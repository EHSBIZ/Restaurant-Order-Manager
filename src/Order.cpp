#include "../include/Restaurant.h"
#include "../include/Color.h"
#include "../include/Order.h"
#include "../include/User.h"
#include "../include/Item.h"

Order::Order(Customer* c, Restaurant* r) : customer(c), restaurant(r), totalCost(0) {}

Order::Order(int id, Customer* c, Restaurant* r, string s) 
: orderID(id), customer(c), restaurant(r), status(s) {}

Order::~Order() {
    if (ownItems)
        for (auto item : items)
            delete item;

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

void Order::setOwnItems(bool o) {
    ownItems = o;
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

double Order::getTotalCost() const {
    return totalCost;
}

Customer* Order::getCustomer() const {
    return customer;
}

Restaurant* Order::getRestaurant() const {
    return restaurant;
}

void Order::display() const {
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

void Order::setBasePrice(double p) {
    basePrice = p;
}

void Order::setDiscount(double b) {
    discount = b;
}

void Order::setShippingCost(double s) {
    shippingCost = s;
}

void Order::setEarnedPoints(int p) {
    earnedPoints = p;
}

void Order::setLevelAtOrder(const string& level) {
    levelAtOrder = level;
}

void Order::setTotalCost(double cost) {
    totalCost = cost;
}

void Order::displayDetailedInvoice() const {
    cout << Color::YELLOW 
    <<  "\n---------- INVOICE ----------"
    // <<  "\nLevel: " << levelAtOrder
    // <<  "\n-----------------------------"
    <<  "\n - Base Price: " << basePrice
    << "$\n - Discount (" << discount << "%): -" << (basePrice * discount / 100)
    << "$\n - Shipping cost: " << shippingCost
    <<  "$\n - Total: " << totalCost
    << "$\n - Points Earned: " << earnedPoints
    <<  "\n"
    // <<  "\n-----------------------------\n"
    << Color::RESET;
}

double Order::getBasePrice() const {
    return basePrice;
}

double Order::getDiscount() const {
    return discount;
}

double Order::getShippingCost() const {
    return shippingCost;
}

int Order::getEarnedPoints() const {
    return earnedPoints;
}

string Order::getLevelAtOrder() const {
    return levelAtOrder;
}