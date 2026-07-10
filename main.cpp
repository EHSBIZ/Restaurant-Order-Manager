/*In The Name Of God*/

#include <windows.h>
#include <bits/stdc++.h>
#include "include/Item.h"
#include "include/User.h"
#include "include/Order.h"
#include "include/Color.h"
#include "include/ItemDAO.h"
#include "include/UserDAO.h"
#include "include/OrderDAO.h"
#include "include/Restaurant.h"
#include "include/DatabaseConnection.h"
using namespace std;

const int N = 1e5 + 5, M = 1e9 + 7, inf = 1e18 + 8;

void createTables(DatabaseConnection &db) {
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
            role TEXT NOT NULL,
            loyalty_points INTEGER DEFAULT 0,
            membership_level TEXT DEFAULT 'Normal'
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
            order_date TEXT DEFAULT (datetime('now', 'localtime')),
            total_price REAL DEFAULT 0,
            base_price REAL DEFAULT 0,
            discount REAL DEFAULT 0,
            shipping_cost REAL DEFAULT 0,
            earned_points INTEGER DEFAULT 0,
            level_at_order TEXT DEFAULT 'Normal'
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

    string createLevelHistory = R"(
        CREATE TABLE IF NOT EXISTS level_history (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            user_id INTEGER NOT NULL,
            old_level TEXT NOT NULL,
            new_level TEXT NOT NULL,
            change_date TEXT DEFAULT CURRENT_TIMESTAMP
        );
    )";

    string createCoupons = R"(
        CREATE TABLE IF NOT EXISTS coupons (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            user_id INTEGER NOT NULL,
            code TEXT NOT NULL,
            discount_percent REAL NOT NULL,
            is_used INTEGER DEFAULT 0,
            issued_date TEXT DEFAULT (datetime('now', 'localtime'))
        );
    )";

    db.execute(createRestaurants);
    db.execute(createUsers);
    db.execute(createItems);
    db.execute(createOrders);
    db.execute(createOrderItems);
    db.execute(createLevelHistory);
    db.execute(createCoupons);
}

Item *findItemByID(Restaurant *rest, int itemID) {
    for (auto item : rest->getMenu())
        if (item->getID() == itemID)
            return item;

    return nullptr;
}

void waitForEnter(bool active) {
    cout << Color::BLUE << "\nPress Enter to continue..." << Color::RESET;

    if (active)
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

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

        cout << Color::RED << "Invalid input! Please enter a number.\n"
             << Color::RESET;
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

        cout << Color::RED << "Invalid input! Please enter a number.\n"
             << Color::RESET;
    }
}

void activeStatus(double st) {
    if (st)
        cout << Color::GREEN << "Active\n"
             << Color::RESET;
    else
        cout << Color::RED << "Inactive\n"
             << Color::RESET;
}

int cnt_item = 10001;
int cnt_user = 10001;
int cnt_order = 10001;
int cnt_restaurant = 10001;

string name;
string space[40];

string intWithSpace(int n, int sz) {
    string s = to_string(n);
    int len = sz - s.size();

    return s + space[max(len, 0)];
}

string strWithSpace(string s, int sz) {
    int len = sz - s.size();

    return s + space[max(len, 0)];
}

vector<string> badges;
string lastBadge;

string printBadges() {
    lastBadge = "";
    if (badges.empty())
        return "";

    lastBadge = badges.back();
    badges.pop_back();

    return lastBadge;
}

string badgeColor(string s) {
    if (s == "Frequent Buyer")
        return "\033[32m";

    else if (s == "Loyal Customer")
        return "\033[35m";

    else if (s == "Big Spender")
        return "\033[33m";

    else if (s == "Night Customer")
        return "\033[94m";

    else
        return "\033[97m";
}

void customerSection(DatabaseConnection &db, int userID) {
    cout << Color::GREEN << "Hello " << name << "! You have successfully logged in as customer!\n"
         << Color::RESET;

    Customer customer(name, userID, &db);
    customer.updateBadges();
    customer.checkAndIssueMonthlyCoupons();
    customer.checkForDowngrade();

    RestaurantDAO restDAO(db);
    vector<Restaurant *> rests = restDAO.getAllRestaurants();

    auto cleanupRests = [&rests]() {
        for (auto rest : rests)
            delete rest;
    };

    if (rests.empty()) {
        cout << Color::RED << "\nOops! Restaurants list is empty.\n"
             << Color::RESET;

        waitForEnter(0);
        return;
    }

    cout << Color::YELLOW << "\n----------- RESTAURANTS LIST ------------\n";

    for (auto rest : rests) {
        cout << Color::YELLOW << "Name : " << rest->getName() << " | ID: "
             << rest->getID() << " | Preparation: " << rest->getPrepTime()
             << "min\n"
             << "Address: " << rest->getAddress() << " | ";

        activeStatus(rest->getStatus());

        if (rests[rests.size() - 1]->getID() != rest->getID())
            cout << Color::YELLOW << "- - - - - - - - - - - - - - - - - - - - -\n";
    }

    cout << Color::YELLOW << "-----------------------------------------\n\n"
         << Color::RESET;

    int myRestID;
    Restaurant *myRest = nullptr;

    cout << Color::BLUE << "Enter a restaurantID (0 for exit): \n"
         << Color::RESET;

    while (true) {
        myRestID = getValidInt();
        bool inactiveRest = 0;

        if (myRestID == 0) {
            cleanupRests();
            return;
        }

        for (auto rest : rests)
            if (rest->getID() == myRestID) {
                if (!rest->getStatus()) {
                    cout << Color::RED << "Oops! This restaurant is inactive.\n"
                         << Color::RESET;

                    inactiveRest = 1;
                }

                else
                    myRest = rest;

                break;
            }

        if (myRest != nullptr)
            break;

        if (!inactiveRest)
            cout << Color::RED << "Invalid restaurant ID! Try again.\n"
                 << Color::RESET;
    }

    ItemDAO itemDAO(db);
    vector<Item *> menu = itemDAO.getItemsByRest(myRest->getID());

    for (auto item : menu)
        myRest->addMenuItem(item);

    while (true) {
        system("cls");

        string levelColor = customer.getLevelColor();
        badges = customer.getBadges();

        string actionSecColor = Color::YELLOW;
        string infoSecColor = Color::WHITE;
        string badgeSecColor = Color::BLUE;

        cout << actionSecColor
             << " ------------- ACTIONS ------------- \n";
        cout << "| Enter your action's number:       |\n";

        cout << " -----------------------------------    " << infoSecColor
             << " ----------- INFO ----------- \n"
             << actionSecColor;

        cout << "| 1.Show restaurant's menu          |   " << infoSecColor
             << "| Name: " << levelColor << strWithSpace(name, 20) << infoSecColor << " |\n"
             << actionSecColor;

        cout << "| 2.Add item to shopping cart       |   " << infoSecColor
             << "| Level: " << levelColor << strWithSpace(customer.getCurrentLevel(), 19) << infoSecColor << " |\n"
             << actionSecColor;

        cout << "| 3.Remove item from shopping cart  |   " << infoSecColor
             << "| Points: " << intWithSpace(customer.getLoyaltyPoints(), 18) << " |\n"
             << actionSecColor;

        cout << "| 4.Show shopping cart              |   " << infoSecColor
             << "| Points to next level: " << intWithSpace(customer.getPointstoNextLevel(), 4) << " |\n"
             << actionSecColor;

        cout << "| 5.Clear shopping cart             |   " << infoSecColor
             << " ---------------------------- \n"
             << actionSecColor;

        cout << "| 6.Finalize order                  |  \n";

        cout << "| 7.Get order history               |   " << badgeSecColor
             << " ---------- BADGES ---------- \n"
             << actionSecColor;

        cout << "| 8.Show coupons                    |   " << badgeSecColor
             << "| " << badgeColor(printBadges()) << strWithSpace(lastBadge, 26) << badgeSecColor << " |\n"
             << actionSecColor;

        cout << "| 9.Exit                            |   " << badgeSecColor
             << "| " << badgeColor(printBadges()) << strWithSpace(lastBadge, 26) << badgeSecColor << " |\n"
             << actionSecColor;

        cout << " -----------------------------------    " << badgeSecColor
             << "| " << badgeColor(printBadges()) << strWithSpace(lastBadge, 26) << badgeSecColor << " |\n"
             << actionSecColor;

        cout << "| Shopping cart total: " << intWithSpace(customer.getTotalCost(), 12) << " |   " << badgeSecColor
             << "| " << badgeColor(printBadges()) << strWithSpace(lastBadge, 26) << badgeSecColor << " |\n"
             << actionSecColor;

        cout << " -----------------------------------    " << badgeSecColor
             << " ---------------------------- \n"
             << actionSecColor;

        int action, itemID;
        action = getValidInt();

        while (action < 1 || action > 9) {
            cout << Color::RED << "Try again! Enter from 1 to 9.\n"
                 << Color::RESET;

            action = getValidInt();
        }

        if (action == 1)
            myRest->displayMenu();

        else if (action == 2) {
            cout << Color::BLUE << "Enter item id: \n"
                 << Color::RESET;

            itemID = getValidInt();

            Item *found = findItemByID(myRest, itemID);

            if (found == nullptr)
                cout << Color::RED << "Oops! There is no item with this id.\n"
                     << Color::RESET;

            else if (!found->getAvailable())
                cout << Color::RED << "Oops! This item is unavailable.\n"
                     << Color::RESET;

            else
                customer.addToSC(found);
        }

        else if (action == 3) {
            cout << Color::BLUE << "Enter item id: \n"
                 << Color::RESET;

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

        else if (action == 8)
            customer.showCoupons();

        else
            break;

        waitForEnter(1);
    }

    cleanupRests();
}

void managerSection(DatabaseConnection &db, int userID) {
    cout << Color::GREEN << "Hello " << name << "! You have successfully logged in as manager!\n"
         << Color::RESET;

    RestaurantDAO restDAO(db);
    vector<Restaurant *> rests = restDAO.getAllRestaurants();

    auto cleanupRests = [&rests]() {
        for (auto rest : rests)
            delete rest;
    };

    if (rests.empty()) {
        cout << Color::RED << "Oops! Restaurants list is empty.\n"
             << Color::RESET;

        waitForEnter(0);
        return;
    }

    cout << Color::YELLOW << "\n----------- RESTAURANTS LIST -----------\n";

    for (auto rest : rests) {
        cout << Color::YELLOW << "Name : " << rest->getName()
             << " | ID: " << rest->getID() << " | ";

        activeStatus(rest->getStatus());
    }

    cout << Color::YELLOW << "----------------------------------------\n\n"
         << Color::RESET;

    int myRestID;
    Restaurant *myRest = nullptr;
    cout << Color::BLUE << "Enter a restaurantID (0 for exit): \n"
         << Color::RESET;

    while (true) {
        myRestID = getValidInt();
        bool inactiveRest = 0;

        if (myRestID == 0) {
            cleanupRests();
            return;
        }

        for (auto rest : rests)
            if (rest->getID() == myRestID) {
                if (!rest->getStatus()) {
                    cout << Color::RED << "This restaurant is inactive!\n"
                         << Color::RESET;

                    inactiveRest = 1;
                }

                else
                    myRest = rest;

                break;
            }

        if (myRest != nullptr)
            break;

        if (!inactiveRest)
            cout << Color::RED << "Invalid restaurant ID! Try again.\n"
                 << Color::RESET;
    }

    Manager manager(name, userID, myRest, &db);

    ItemDAO itemDAO(db);
    vector<Item *> menu = itemDAO.getItemsByRest(myRest->getID());

    for (auto item : menu)
        myRest->addMenuItem(item);

    while (true) {
        system("cls");
        cout << Color::YELLOW
             << " ------------- ACTIONS ------------- \n";
        cout << "| Enter your action's number:       |\n";
        cout << " ----------------------------------- \n";
        cout << "| 1.Show restaurant info            |\n";
        cout << "| 2.Edit restaurant info            |\n";
        cout << "| 3.Add item to menu                |\n";
        cout << "| 4.Remove item from menu           |\n";
        cout << "| 5.Edit menu item                  |\n";
        cout << "| 6.Get orders                      |\n";
        cout << "| 7.Update order status             |\n";
        cout << "| 8.Exit                            |\n";
        cout << " ----------------------------------- \n"
             << Color::RESET;

        int action;
        action = getValidInt();
        bool active = 0;

        while (action < 1 || action > 8) {
            cout << Color::RED << "Try again! Enter from 1 to 8.\n"
                 << Color::RESET;

            action = getValidInt();
        }

        if (action == 1) {
            active = 1;

            cout << Color::BLUE
                 << myRest->getName() << "'s info: \n"
                 << "- Name: " << myRest->getName() << "\n"
                 << "- ID: " << myRest->getID() << "\n"
                 << "- Status: ";

            activeStatus(myRest->getStatus());

            cout << Color ::BLUE
                 << "- Address: " << myRest->getAddress() << "\n"
                 << "- Preparation: " << myRest->getPrepTime() << "min\n"
                 << "- Phone Number: " << myRest->getPhoneNumber() << "\n"
                 << "- Description: " << myRest->getInfo() << "\n"
                 << Color::RESET;
        }

        else if (action == 2) {
            system("cls");

            cout << Color::YELLOW
                 << " ---------- EDITING PAGE ---------- \n";
            cout << "| Enter a number for editing:      |\n";
            cout << " ---------------------------------- \n";
            cout << "| 1.Name                           |\n";
            cout << "| 2.Address                        |\n";
            cout << "| 3.Preparation time               |\n";
            cout << "| 4.Phone Number                   |\n";
            cout << "| 5.Description                    |\n";
            cout << " ---------------------------------- \n"
                 << Color::RESET;

            int choice;
            choice = getValidInt();

            while (choice < 1 || choice > 5) {
                cout << Color::RED << "Try again! Enter from 1 to 5.\n"
                     << Color::RESET;
                choice = getValidInt();
            }

            active = (choice == 3);

            manager.editRestaurantInfo(choice);
        }

        else if (action == 3) {
            active = 1;

            string itemType, itemName, itemInfo;
            double itemCost;
            bool isAvailable;

            cout << Color::BLUE << "Enter item's type (drink/food/else): \n";
            cin >> itemType;

            cout << "Enter " << itemType << "'s name: \n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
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

                Food *myFood = new Food(cnt_item++, itemName, itemInfo, itemCost, itemType, isAvailable, foodPreTime);

                manager.addToRestMenu(myFood);
            }

            else if (itemType == "drink") {
                int drinkVolume;

                cout << "Enter food's preparing time: \n";
                drinkVolume = getValidInt();

                Drink *myDrink = new Drink(cnt_item++, itemName, itemInfo, itemCost, itemType, isAvailable, drinkVolume);

                manager.addToRestMenu(myDrink);
            }

            else {
                Other *myOther = new Other(cnt_item++, itemName, itemInfo, itemCost, itemType, isAvailable);

                manager.addToRestMenu(myOther);
            }

            cout << Color::GREEN << itemType << " added successfully!\n"
                 << Color::RESET;
        }

        else if (action == 4) {
            active = 1;

            cout << Color::BLUE << "Enter item id: \n"
                 << Color::RESET;

            int itemID;
            itemID = getValidInt();

            manager.remFromRestMenu(itemID);
        }

        else if (action == 5) {
            cout << Color::BLUE << "Enter item id: \n"
                 << Color::RESET;

            int itemID;
            itemID = getValidInt();

            bool foundItem = 0;

            for (auto item : manager.getRestaurant()->getMenu())
                if (item->getID() == itemID) {
                    foundItem = 1;
                    break;
                }

            if (foundItem) {
                system("cls");

                cout << Color::YELLOW
                     << " ---------- EDITING PAGE ---------- \n";
                cout << "| Enter a number for editing:      |\n";
                cout << " ---------------------------------- \n";
                cout << "| 1.Cost                           |\n";
                cout << "| 2.Description                    |\n";
                cout << "| 3.Availability                   |\n";
                cout << " ---------------------------------- \n"
                     << Color::RESET;

                int choice;
                choice = getValidInt();

                while (choice < 1 || choice > 3) {
                    cout << Color::RED << "Try again! Enter from 1 to 3.\n"
                         << Color::RESET;
                    choice = getValidInt();
                }

                active = (choice != 2);

                manager.editMenuItem(itemID, choice);
            }

            else {
                cout << Color::RED << "Oops! This item-ID doesn't exist.\n"
                     << Color::RESET;

                active = 1;
            }
        }

        else if (action == 6) {
            active = 1;

            manager.getOrders();
        }

        else if (action == 7) {
            cout << Color::BLUE << "Enter order's id: \n";

            int orderID;
            orderID = getValidInt();

            OrderDAO orderDAO(db);
            Order *foundOrder = orderDAO.getOrder(orderID);

            if (foundOrder != nullptr) {
                cout << "Choose new status: \n"
                     << "1. preparing\n"
                     << "2. ready\n"
                     << "3. delivered\n"
                     << "4. cancelled\n"
                     << Color::RESET;

                int status = getValidInt();
                string newst;

                switch (status) {
                    case 1:
                        newst = "preparing";
                        break;
                    case 2:
                        newst = "ready";
                        break;
                    case 3:
                        newst = "delivered";
                        break;
                    case 4:
                        newst = "cancelled";
                        break;
                    default:
                        cout << Color::RED << "Invalid choice!\n"
                            << Color::RESET;
                        delete foundOrder;
                        waitForEnter(1);
                        continue;
                }

                manager.updateOrder(orderID, newst);

                cout << Color::GREEN << "Order status updated successfully!\n"
                     << Color::RESET;
            }

            else
                cout << Color::RED << "Oops! This order-ID doesn't exist.\n"
                     << Color::RESET;

            delete foundOrder;
        }

        else
            break;

        waitForEnter(1);
    }

    cleanupRests();
}

void systemAdminSection(DatabaseConnection &db, int userID) {
    cout << Color::GREEN << "Hello " << name << "! You have successfully logged in as system admin!\n"
         << Color::RESET;

    SystemAdmin systemAdmin(name, userID, &db);

    while (true) {
        system("cls");

        cout << Color::YELLOW
             << " ------------- ACTIONS ------------- \n";
        cout << "| Enter your action's number:       |\n";
        cout << " ----------------------------------- \n";
        cout << "| 1.Add restaurant                  |\n";
        cout << "| 2.Change restaurant status        |\n";
        cout << "| 3.Report of system                |\n";
        cout << "| 4.Adjust user level/score         |\n";
        cout << "| 5.Show level change logs          |\n";
        cout << "| 6.Run down graded check           |\n";
        cout << "| 7.Exit                            |\n";
        cout << " ----------------------------------- \n"
             << Color::RESET;

        int action;
        action = getValidInt();

        while (action < 1 || action > 7) {
            cout << Color::RED << "Try again! Enter from 1 to 7.\n"
                 << Color::RESET;

            action = getValidInt();
        }

        if (action == 1)
            systemAdmin.addRestaurant(cnt_restaurant++);

        else if (action == 2) {
            int id, status;

            cout << Color::BLUE << "Enter the id:\n";
            id = getValidInt();

            RestaurantDAO restDAO(db);

            Restaurant *found = restDAO.getRestaurant(id);

            if (found == nullptr)
                cout << Color::RED << "Oops! There is no restaurant with this id.\n"
                     << Color::RESET;

            else {
                delete found;

                cout << "Enter the status (1 for active and 0 for inactive):\n"
                     << Color::RESET;
                     
                status = getValidInt();

                while (status != 0 && status != 1) {
                    cout << Color::RED << "Try again! Enter 0 or 1.\n"
                         << Color::RESET;

                    status = getValidInt();
                }

                systemAdmin.changeRestStatus(id, status);
            }
        }

        else if (action == 3)
            systemAdmin.report();

        else if (action == 4) {
            int id, newP;

            cout << Color::BLUE << "Enter userID:\n";
            id = getValidInt();

            UserDAO userDAO(db);

            if (!userDAO.userIDExists(id))
                cout << Color::RED << "Oops! There is no user with this id.\n"
                     << Color::RESET;

            else if (userDAO.getUserRoleByID(id) != "customer")
                cout << Color::RED << "Oops! Only customers have loyalty points/levels.\n"
                     << Color::RESET;

            else {
                cout << "Enter new point:\n";
                newP = getValidInt();

                systemAdmin.adjustUserPoints(id, newP);
            }
        }

        else if (action == 5)
            systemAdmin.showLevelChangeLogs();

        else if (action == 6)
            systemAdmin.runDowngradeCheck();

        else
            break;

        waitForEnter(1);
    }
}

signed main()
{
    SetConsoleMode(GetStdHandle(STD_OUTPUT_HANDLE),
                   ENABLE_PROCESSED_OUTPUT | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    DatabaseConnection db("database/restaurant_manager.db");

    if (!db.open()) {
        cerr << "Can't connect to database!\n";
        return 1;
    }

    createTables(db);

    space[1] = " ";

    for (int i = 2; i <= 35; ++i)
        space[i] = space[i - 1] + " ";

    //------------------------------------------------------------------//

    while (true) {
        system("cls");

        cout << Color::YELLOW
             << " ---- WECLOME TO RESTAURANT MANAGER SYSTEM ---- \n";
        cout << "| What do you want to do:                      |\n";
        cout << " ---------------------------------------------- \n";
        cout << "| 1.Sign In                                    |\n";
        cout << "| 2.Sign Up                                    |\n";
        cout << "| 3.Exit                                       |\n";
        cout << " ---------------------------------------------- \n"
             << Color::RESET;

        int action;

        while (true) {
            action = getValidInt();

            if (1 <= action && action <= 3)
                break;

            cout << Color::RED << "Try again! Enter 1 to 3.\n"
                 << Color::RESET;
        }

        if (action == 3)
            return 0;

        cout << Color::BLUE << "Enter your name:\n"
             << Color::RESET;

        cin >> name;

        UserDAO userDAO(db);
        int userID = -1;
        string userRole;

        if (action == 1) {
            if (!userDAO.userExists(name)) {
                cout << Color::RED << "User not found! Please Sign Up first.\n"
                     << Color::RESET;

                waitForEnter(1);
                continue;
            }

            userID = userDAO.getUserByName(name);
            userRole = userDAO.getUserRole(name);

            cout << Color::BLUE << "\nWelcome back " << name << "!\n"
                 << Color::RESET;

            waitForEnter(1);
        }

        else if (action == 2) {
            if (userDAO.userExists(name)) {
                cout << Color::BLUE << "User already exists! Please Sign In.\n"
                     << Color::RESET;

                waitForEnter(1);
                continue;
            }

            cout << Color::BLUE
                 << "Enter your role's for sign up:\n";
            cout << "1.Customer\n";
            cout << "2.Manager\n";
            cout << "3.System Admin\n"
                 << Color::RESET;

            int role;

            while (true) {
                role = getValidInt();

                if (1 <= role && role <= 3)
                    break;

                cout << Color::RED << "Try again! Enter 1 to 3.\n"
                     << Color::RESET;
            }

            User newUser(name, 0);

            userRole = (role == 1 ? "customer" : (role == 2 ? "manager" : "admin"));

            if (userDAO.addUser(&newUser, userRole)) {
                cout << Color::GREEN << "User registered successfully!\n"
                     << Color::RESET;

                userID = userDAO.getUserByName(name);
                waitForEnter(1);
            }

            else {
                cout << Color::RED << "Registration failed!\n"
                     << Color::RESET;
                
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