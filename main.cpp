/*               In The Name Of God                */
#include                              <bits/stdc++.h>
#include                             "include/Item.h"
#include                             "include/User.h"
#include                            "include/Order.h"
#include                          "include/ItemDAO.h"
#include                       "include/Restaurant.h"
#include               "include/DatabaseConnection.h"
using                                  namespace std;
const int   N = 1e5 + 5, M = 1e9 + 7, inf = 1e18 + 8;

void createTables(DatabaseConnection& db) {
    string createRestaurants = R"(
        CREATE TABLE IF NOT EXISTS restaurants (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            NAME TEXT NOT NULL,
            address TEXT NOT NULL,
            status INTEGER DEFAULT 1,
            prep_time INTEGER NOT NULL,
            phone TEXT,
            info TEXT
            );
    )";

    string createUsers = R"(
        CREATE TABLE IF NOT EXISTS users (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            role TEXT NOT NULL
        );
    )";

    string createItems = R"(
        CREATE TABLE IF NOT EXISTS items (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            restaurant_id INTEGER NOT NULL,
            name TEXT NOT NULL,
            info TEXT,
            cost REAL NOT NULL,
            type TEXT NOT NULL,
            is_available INTEGER DEFAULT 1,
            food_prep_time INTEGER,
            drink_volume INTEGER
        );
    )";

    string createOrders = R"(
        CREATE TABLE IF NOT EXISTS orders (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            customer_id INTEGER NOT NULL,
            restaurant_id INTEGER NOT NULL,
            status TEXT DEFAULT 'Preparing',
            order_date TEXT DEFAULT CURRENT_TIMESTAMP,
            total_price REAL DEFAULT 0
        );
    )";

    string createOrderItems = R"(
        CREATE TABLE IF NOT EXISTS order_items (
            order_id INTEGER NOT NULL,
            item_id INTEGER NOT NULL,
            quantity INTEGER DEFAULT 1,
            price_at_order REAL NOT NULL,
            PRIMARY KEY (order_id, item_id)
        );
    )";

    db.execute(createRestaurants);
    db.execute(createUsers);
    db.execute(createItems);
    db.execute(createOrders);
    db.execute(createOrderItems);
}

Item* findItemByID(Restaurant* rest, int itemID) {
    for (auto item : rest->getMenu())
        if (item->getID() == itemID)
            return item;

    return nullptr;
}

int cnt_item = 10001;
int cnt_user = 10001;
int cnt_order = 10001;
int cnt_restaurant = 10001;

signed main() {
    cout << "------WECLOME TO RESTAURANT MANAGER SYSTEM------\n";

    DatabaseConnection db("database/restaurant_manager.db");

    if (!db.open()) {
        cerr << "Can't connect to database!\n";
        return 1;
    }

    createTables(db);

    int role;
    string name;

    cout << "Enter your name:\n";

    getline(cin, name);

    cout << "Enter a number for your role (1.Customer / 2.Manager / 3.System admin):\n";

    while (true) {
        cin >> role;

        if (1 <= role && role <= 3)
            break;

        cout << "Try again! enter 1 or 2 or 3.\n";
    }

    if (role == 1) {
        cout << "Hello " << name << "! You have successfully logged in as customer!\n";
        Customer customer(name, cnt_user++, &db);

        RestaurantDAO restDAO(db);
        vector <Restaurant*> rests = restDAO.getAllRestaurants();

        cout << "----------RESTAURANTS LIST----------\n";
        

        if (rests.empty()) {
            cout << "Oops! no restaurants available.\n";
            return 0;
        }

        else {
            for (auto rest : rests) 
                cout << "Name : " << rest->getName() << " | ID: " << rest->getID() << "\n";
        }

        cout << "------------------------------------\n";

        int myRestID;
        Restaurant* myRest = nullptr;
        cout << "Now please enter ID of one restaurant: \n";

        while (true) {
            cin >> myRestID;
    
            for (auto rest : rests)
                if (rest->getID() == myRestID) {
                    myRest = rest;
                    break;
                }

            if (myRest != nullptr)
                break;

            cout << "Invalid restaurant ID! try again\n";
        }

        ItemDAO itemDAO(db);
        vector <Item*> menu = itemDAO.getItemsByRest(myRest->getID());

        for (auto item : menu)
            myRest->addMenuItem(item);

        myRest->displayMenu();

        if(myRest->getMenu().empty())
            return 0;

        cout << "\n--------ACTIONS--------\n";
        cout << "1.add item to shopping cart\n";
        cout << "2.remove item from shopping cart\n";
        cout << "3.show shopping cart\n";
        cout << "4.clear shopping cart\n";
        cout << "5.finalize order\n6.get order history\n7.exit\n";

        
        while (true) {
            cout << "so what do you want to do?:\n";

            int action, itemID;
            cin >> action;

            while (action < 1 || action > 7) {
                cout << "Try again! enter from 1 to 7.\n";
                cin >> action;
            }

            if (action == 1) {
                cout << "Enter item id: \n";
                cin >> itemID;
                customer.addToSC(findItemByID(myRest, itemID));
            }

            else if (action == 2) {
                cout << "Enter item id: \n";
                cin >> itemID;
                customer.removeFromSC(itemID);
            }

            else if (action == 3) 
                customer.showSC();

            else if (action == 4)
                customer.clearSC();

            else if (action == 5) 
                customer.finalizeOrder(myRest);

            else if (action == 6)
                customer.getOrderHistory();

            else
                break;
        }
    }
    
    else if (role == 2) {
        cout << "Hello " << name << "! You have successfully logged in as manager!\n";

        RestaurantDAO restDAO(db);
        vector <Restaurant*> rests = restDAO.getAllRestaurants();

        cout << "----------RESTAURANTS LIST----------\n";
        

        if (rests.empty()) {
            cout << "Oops! no restaurants available.\n";
            return 0;
        }

        else {
            for (auto rest : rests) 
                cout << "Name : " << rest->getName() << " | ID: " << rest->getID() << "\n";
        }

        cout << "------------------------------------\n";

        int myRestID;
        Restaurant* myRest = nullptr;
        cout << "Now please enter ID of one restaurant: \n";

        while (true) {
            cin >> myRestID;
    
            for (auto rest : rests)
                if (rest->getID() == myRestID) {
                    myRest = rest;
                    break;
                }

            if (myRest != nullptr)
                break;

            cout << "Invalid restaurant ID! try again\n";
        }

        Manager manager(name, cnt_user++, myRest, &db);

        cout << "--------ACTIONS--------\n";
        cout << "1.edit restaurant info\n2.add to menu\n3.remove from menu\n4.get orders\n5.update order\n6.exit\n";
        
        while (true) {
            cout << "so what do you want to do?:\n";

            int action;
            cin >> action; 

            while (action < 1 || action > 6) {
                cout << "Try again! enter from 1 to 6.\n";
                cin >> action;
            }

            if (action == 1) {
                cout << "Enter the new info for restaurant:\n";
                string newinfo;
                cin.ignore();
                getline(cin, newinfo);
                manager.editRestaurantInfo(newinfo);
            }

            else if (action == 2) {
                string itemType, itemName, itemInfo;
                double itemCost;
                bool isAvailable;

                cout << "Enter item's type (drink/food/else): \n";
                cin >> itemType;

                cout << "Enter " << itemType << "'s name: \n";
                cin.ignore();
                getline(cin, itemName);

                cout << "Enter " << itemType << "'s info: \n";
                getline(cin, itemInfo);

                cout << "Enter " << itemType << "'s cost: \n";
                cin >> itemCost;

                cout << "Enter " << itemType << "'s availablity: \n";
                cin >> isAvailable;
                
                if (itemType == "food") {
                    int foodPreTime;
                    cout << "Enter food's preparing time: \n";
                    cin >> foodPreTime;

                    Food* myFood = new Food(cnt_item++, itemName, itemInfo, itemCost, itemType, isAvailable, foodPreTime);
                    
                    manager.addToRestMenu(myFood);
                }
                
                else if (itemType == "drink") {
                    int drinkVolume;
                    cout << "Enter food's preparing time: \n";
                    cin >> drinkVolume;
                    
                    Drink* myDrink = new Drink(cnt_item++, itemName, itemInfo, itemCost, itemType, isAvailable, drinkVolume);

                    manager.addToRestMenu(myDrink);
                }
                
                else {
                    Other* myOther = new Other(cnt_item++, itemName, itemInfo, itemCost, itemType, isAvailable);
    
                    manager.addToRestMenu(myOther);
                }
            }

            else if (action == 3)  {
                cout << "Enter item id: \n";
                int itemID;
                cin >> itemID;
                manager.remFromRestMenu(itemID);
            }
            
            else if (action == 4) 
            manager.getOrders();
            
            else if (action == 5) {
                cout << "Enter order id and new status: \n";
                int orderID;
                string newst;
                cin >> orderID >> newst;
                manager.updateOrder(orderID, newst);
            }

            else
                break;
        }
    }
    
    else {
        cout << "Hello " << name << "! You have successfully logged in as system admin!\n";
        SystemAdmin systemAdmin(name, cnt_user++, &db);

        cout << "--------ACTIONS--------\n";
        cout << "1.add restaurant\n2.change restaurant status\n3.report of selling\n4.exit\n";
        
        while (true) {
            cout << "so what do you want to do?:\n";

            int action;
            cin >> action;

            while (action < 1 || action > 4) {
                cout << "Try again! enter from 1 to 4.\n";
                cin >> action;
            }

            if (action == 1) 
                systemAdmin.addRestaurant(cnt_restaurant++);
                
            else if (action == 2) {
                int id; bool status;

                cout << "Enter the id:\n";
                cin >> id;

                cout << "Enter the status (1 for active and 0 for inactive):\n";
                cin >> status;

                systemAdmin.changeRestStatus(id, status);
            }
                
            else if (action == 3)
                systemAdmin.report();

            else
                break;
        }
    }

}

/* 


    .---.    .    .--.         
    |        |    |   ) o      
    |--- .--.|--. |--:  .  ---.
    |    `--.|  | |   ) |   .' 
    '---'`--''  `-'--'-' `-'--- 

*/