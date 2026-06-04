/*               In The Name Of God                */
#include                              <bits/stdc++.h>
#include                             "include/Item.h"
#include                             "include/User.h"
#include                            "include/Order.h"
#include                          "include/ItemDAO.h"
#include                          "include/UserDAO.h"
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

void waitForEnter() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

int getValidInt() {
    int value;

    while (true) {
        cin >> value;

        if (!cin.fail()) 
            return value;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Please enter a number.\n";
    }
}

double getValidDouble() {
    double value;
    
    while (true) {
        cin >> value;
    
        if (!cin.fail()) 
            return value;
    
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Please enter a number.\n";
    }
}

int cnt_item = 10001;
int cnt_user = 10001;
int cnt_order = 10001;
int cnt_restaurant = 10001;

string name;

void customerSection(DatabaseConnection& db, int userID) {
    cout << "Hello " << name << "! You have successfully logged in as customer!\n";
    Customer customer(name, userID, &db);

    RestaurantDAO restDAO(db);
    vector <Restaurant*> rests = restDAO.getAllRestaurants();

    cout << "\n----------- RESTAURANTS LIST -----------\n";

    if (rests.empty()) {
        cout << "Oops! Restaurants list is empty.\n";
        return;
    }

    else {
        for (auto rest : rests) 
            cout << "Name : " << rest->getName() << " | ID: " << rest->getID() << "\n";
    }

    cout << "----------------------------------------\n\n";

    int myRestID;
    Restaurant* myRest = nullptr;
    cout << "Now please enter ID of one restaurant: \n";

    while (true) {
        myRestID = getValidInt();

        for (auto rest : rests)
            if (rest->getID() == myRestID) {
                myRest = rest;
                break;
            }

        if (myRest != nullptr)
            break;

        cout << "Invalid restaurant ID! Try again\n";
    }

    ItemDAO itemDAO(db);
    vector <Item*> menu = itemDAO.getItemsByRest(myRest->getID());

    for (auto item : menu)
        myRest->addMenuItem(item);

    if(myRest->getMenu().empty()) {
        cout << "\nOops! Menu is empty, please choose another one restaurant.\n";
        waitForEnter();
        return;
    }
    
    while (true) {
        system("cls");
        
        cout << " ------------- ACTIONS ------------- \n";
        cout << "| Enter your action's number:       |\n";
        cout << " -----------------------------------\n";
        cout << "| 1.Show restaurant's menu          |\n";
        cout << "| 2.Add item to shopping cart       |\n";
        cout << "| 3.Remove item from shopping cart  |\n";
        cout << "| 4.Show shopping cart              |\n";
        cout << "| 5.Clear shopping cart             |\n";
        cout << "| 6.Finalize order                  |\n";
        cout << "| 7.Get order history               |\n";
        cout << "| 8.Exit                            |\n";
        cout << " -----------------------------------\n";

        int action, itemID;
        action = getValidInt();

        while (action < 1 || action > 8) {
            cout << "Try again! Enter from 1 to 8.\n";
            action = getValidInt();
        }

        if (action == 1) 
            myRest->displayMenu();

        else if (action == 2) {
            cout << "Enter item id: \n";
            itemID = getValidInt();

            Item* found = findItemByID(myRest, itemID);

            if (found == nullptr) 
                cout << "Oops! Ther is no item with this id.";

            else
                customer.addToSC(found);
        }

        else if (action == 3) {
            cout << "Enter item id: \n";
            itemID = getValidInt();
            customer.removeFromSC(itemID);
        }

        else if (action == 4) 
            customer.showSC();

        else if (action == 5)
            customer.clearSC();

        else if (action == 6) 
            customer.finalizeOrder(myRest);

        else if (action == 7)
            customer.getOrderHistory();

        else
            break;

        waitForEnter();
    }
}

void managerSection(DatabaseConnection& db, int userID) {
    cout << "Hello " << name << "! You have successfully logged in as manager!\n";

    RestaurantDAO restDAO(db);
    vector <Restaurant*> rests = restDAO.getAllRestaurants();

    cout << "\n----------- RESTAURANTS LIST -----------\n";

    if (rests.empty()) {
        cout << "Oops! Restaurants list is empty.\n";
        return;
    }

    else {
        for (auto rest : rests) 
            cout << "Name : " << rest->getName() << " | ID: " << rest->getID() << "\n";
    }

    cout << "----------------------------------------\n\n";

    int myRestID;
    Restaurant* myRest = nullptr;
    cout << "Now please enter ID of one restaurant: \n";

    while (true) {
        myRestID = getValidInt();

        for (auto rest : rests)
            if (rest->getID() == myRestID) {
                myRest = rest;
                break;
            }

        if (myRest != nullptr)
            break;

        cout << "Invalid restaurant ID! try again\n";
    }

    Manager manager(name, userID, myRest, &db);
    
    while (true) {
        system("cls");
        cout << " ------------- ACTIONS ------------- \n";
        cout << "| Enter your action's number:       |\n";
        cout << " ----------------------------------- \n";
        cout << "| 1.Edit restaurant info            |\n";
        cout << "| 2.Add item to menu                |\n";
        cout << "| 3.Remove item from menu           |\n";
        cout << "| 4.Get orders                      |\n";
        cout << "| 5.Update order status             |\n";
        cout << "| 6.Exit                            |\n";
        cout << " ----------------------------------- \n";

        int action;
        action = getValidInt(); 

        while (action < 1 || action > 6) {
            cout << "Try again! Enter from 1 to 6.\n";
            action = getValidInt();
        }

        if (action == 1) {
            cout << "Enter the new info for restaurant:\n";
            string newinfo;
            cin.clear();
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
            itemCost = getValidDouble();

            cout << "Enter " << itemType << "'s availablity: \n";
            isAvailable = getValidInt();
            
            if (itemType == "food") {
                int foodPreTime;
                cout << "Enter food's preparing time: \n";
                foodPreTime = getValidInt();

                Food* myFood = new Food(cnt_item++, itemName, itemInfo, itemCost, itemType, isAvailable, foodPreTime);
                
                manager.addToRestMenu(myFood);
            }
            
            else if (itemType == "drink") {
                int drinkVolume;
                cout << "Enter food's preparing time: \n";
                drinkVolume = getValidInt();
                
                Drink* myDrink = new Drink(cnt_item++, itemName, itemInfo, itemCost, itemType, isAvailable, drinkVolume);

                manager.addToRestMenu(myDrink);
            }
            
            else {
                Other* myOther = new Other(cnt_item++, itemName, itemInfo, itemCost, itemType, isAvailable);

                manager.addToRestMenu(myOther);
            }

            cout << itemType << " added successfully!\n";
        }

        else if (action == 3)  {
            cout << "Enter item id: \n";
            int itemID;
            itemID = getValidInt();
            manager.remFromRestMenu(itemID);
        }
        
        else if (action == 4) 
        manager.getOrders();
        
        else if (action == 5) {
            cout << "Enter order's id: \n";
            int orderID;
            orderID = getValidInt();

            cout << "Enter new status; \n";
            string newst;
            cin >> newst;

            manager.updateOrder(orderID, newst);
        }

        else
            break;

        waitForEnter();
    }
}

void systemAdminSection(DatabaseConnection& db, int userID) {
    cout << "Hello " << name << "! You have successfully logged in as system admin!\n";
        SystemAdmin systemAdmin(name, userID, &db);
    
    while (true) {
        system("cls");
        cout << " ------------- ACTIONS ------------- \n";
        cout << "| Enter your action's number:       |\n";
        cout << " ----------------------------------- \n";
        cout << "| 1.Add restaurant                  |\n";
        cout << "| 2.Change restaurant status        |\n";
        cout << "| 3.Report of system                |\n";
        cout << "| 4.Exit                            |\n";
        cout << " ----------------------------------- \n";

        int action;
        action = getValidInt();

        while (action < 1 || action > 4) {
            cout << "Try again! Enter from 1 to 4.\n";
            action = getValidInt();
        }

        if (action == 1) 
            systemAdmin.addRestaurant(cnt_restaurant++);
            
        else if (action == 2) {
            int id; bool status;

            cout << "Enter the id:\n";
            id = getValidInt();

            cout << "Enter the status (1 for active and 0 for inactive):\n";
            status = getValidInt();

            systemAdmin.changeRestStatus(id, status);
        }
            
        else if (action == 3)
            systemAdmin.report();

        else
            break;

        waitForEnter();
    }
}

signed main() {
    DatabaseConnection db("database/restaurant_manager.db");

    if (!db.open()) {
        cerr << "Can't connect to database!\n";
        return 1;
    }

    createTables(db);

    //-------------------------------------------------------------//
    
    while (true) {
        system("cls");
        cout << " ---- WECLOME TO RESTAURANT MANAGER SYSTEM ---- \n";
        cout << "| What do you want to do:                      |\n";
        cout << " ---------------------------------------------- \n";
        cout << "| 1.Sign In                                    |\n";
        cout << "| 2.Sign Up                                    |\n";
        cout << "| 3.Exit                                       |\n";
        cout << " ---------------------------------------------- \n";

        int action;
        
        while (true) {
            action = getValidInt();

            if (1<= action && action <= 3)
                break;

            cout << "Try again! Enter 1 or 2 or 3.\n";
        }

        if (action == 3)
            return 0;

        cout << "Enter your name:\n";
        // cin.ignore();
        cin >> name;

        UserDAO userDAO(db);
        int userID = -1;
        string userRole;

        if (action == 1) {
            if (!userDAO.userExists(name)) {
                cout << "User not found! Please Sign Up first.\n";
                cout << "Press Enter to continue...";
                cin.ignore();
                cin.get();
                continue;
            }

            userID = userDAO.getUserByName(name);
            userRole = userDAO.getUserRole(name);

            cout << "\nWelcome back " << name << "!\n";
            waitForEnter();
        }

        else if (action == 2) {
            if (userDAO.userExists(name)) {
                cout << "User already exists! Please Sign In.\n";
                waitForEnter();
                continue;
            }

            cout << "Enter your role's for sign up:\n";
            cout << "1.Customer\n";
            cout << "2.Manager\n";
            cout << "3.System Admin\n";

            int role;

            while (true) {
                role = getValidInt();
        
                if (1 <= role && role <= 3)
                    break;
        
                cout << "Try again! Enter 1 or 2 or 3.\n";
            }

            User newUser(name, cnt_user++);

            userRole = (role == 1 ? "customer" : (role == 2 ? "manager" : "admin"));

            if (userDAO.addUser(&newUser, userRole)) {
                cout << "User registered successfully!\n";
                userID = userDAO.getUserByName(name);
            }

            else {
                cout << "Registration failed!\n";
                continue;
            }
        }

        system("cls");
    
        if (userRole == "customer") 
            customerSection(db, userID);
        
        else if (userRole == "manager") 
            managerSection(db, userID);
        
        else 
            systemAdminSection(db, userID);
    }


}

/* 


    .---.    .    .--.         
    |        |    |   ) o      
    |--- .--.|--. |--:  .  ---.
    |    `--.|  | |   ) |   .' 
    '---'`--''  `-'--'-' `-'--- 

*/