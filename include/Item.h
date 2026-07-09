#ifndef ITEM_H
#define ITEM_H
#include <bits/stdc++.h>
using namespace std;

class Item {
    private:
        int itemID;
        string itemName;
        string itemInfo;
        double itemCost;
        string itemType;
        bool isAvailable;

    public:
        Item(int id, string n, string i, double c, string t, bool av);

        int getID() const;
        string getName() const;
        string getInfo() const;
        double getCost() const;
        bool getAvailable() const;
        string getType() const;

        void setAvailable(bool a);
        void setCost(double c);
        void setInfo(string i);
        void setID(int ID);

        virtual ~Item();
};

class Food : public Item {
    private:
        int foodPreTime;

    public:
        Food(int id, string n, string i, double c, string t, bool av, int fpt);
        int getFoodPreTime() const;
        ~Food() override;

};

class Drink : public Item {
    private:
        int drinkVolume;

    public:
        Drink(int id, string n, string i, double c, string t, bool av, int dv);
        int getDrinkVolume() const;

};

class Other : public Item {
    private:

    public:
        Other(int id, string n, string i, double c, string t, bool av);

};

#endif