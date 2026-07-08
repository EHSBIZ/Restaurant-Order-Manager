#ifndef DAO_H
#define DAO_H
#include <bits/stdc++.h>

#include "DatabaseConnection.h"
#include "Item.h"

class ItemDAO {
    private:
        DatabaseConnection& connect;

    public:
        ItemDAO(DatabaseConnection& cn);

        bool addItem(Item* item, int restID);
        vector <Item*> getItemsByRest(int restID) const;
        bool updateItem(Item* item);
        bool deleteItem(int itemID);
        bool changeAvailability(int itemID, bool avai);
        Item* getItemById(int itemID) const;
};

#endif