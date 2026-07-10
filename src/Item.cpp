#include "../include/Item.h"

Item::Item(int id, string n, string i, double c, string t, bool av)
    : itemID(id), itemName(n), itemInfo(i), itemCost(c), itemType(t), isAvailable(av) {}

Item::~Item() {}

int Item::getID() const {
    return itemID;
}

string Item::getName() const {
    return itemName;
}

string Item::getInfo() const {
    return itemInfo;
}

double Item::getCost() const {
    return itemCost;
}

bool Item::getAvailable() const {
    return isAvailable;
}

string Item::getType() const {
    return itemType;
}

void Item::setAvailable(bool a) {
    isAvailable = a;
}

void Item::setCost(double c) {
    itemCost = c;
}
void Item::setInfo(string i) {
    itemInfo = i;
}

void Item::setID(int ID) {
    itemID = ID;
}

Food::Food(int id, string n, string i, double c, string t, bool av, int fpt)
    : Item(id, n, i, c, t, av), foodPreTime(fpt) {}

Food::~Food() {}

int Food::getFoodPreTime() const {
    return foodPreTime;
}

Drink::Drink(int id, string n, string i, double c, string t, bool av, int dv)
    : Item(id, n, i, c, t, av), drinkVolume(dv) {}

int Drink::getDrinkVolume() const {
    return drinkVolume;
}

Other::Other(int id, string n, string i, double c, string t, bool av)
    : Item(id, n, i, c, t, av) {}
