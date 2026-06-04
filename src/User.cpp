#include "../include/User.h"
#include "../include/ItemDAO.h"
#include "../include/OrderDAO.h"
#include "../include/Restaurant.h"

int getValInt() {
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

User::User(string n, int ID) : name(n), userID(ID) {}

string User::getName() {
    return name;
}

int User::getID() {
    return userID;
}

Customer::Customer(string n, int ID, DatabaseConnection* cn) : User(n, ID), connect(cn) {}

Customer::~Customer() {
    for (auto order : orderHistory)
        delete order;

    orderHistory.clear();
    shoppingCart.clear();
}

void Customer::addToSC(Item* item) {
    shoppingCart.push_back(item);
    cout << item->getName() << " added successfully!\n";
}

void Customer::removeFromSC(int ItemID) {
    for (int i = 0; i < shoppingCart.size(); ++i)
        if (shoppingCart[i]->getID() == ItemID) {
            cout << shoppingCart[i]->getName() << " removed from Shopping Cart.\n";
            shoppingCart.erase(shoppingCart.begin() + i);
            return;
        }
        
    cout << "Sorry! This item wasn't found.\n";
}

void Customer::showSC() {
    if(shoppingCart.empty()) {
        cout << "Oops! Shopping Cart is empty.\n";
        return;
    }

    cout << "\n" << getName() << "'s Shopping Cart: \n";
    cout << "=======================================\n";
    
    for (auto item : shoppingCart) {
        cout <<  "ID: " << item->getID() << "\n";
        cout <<  "Name: " << item->getName() << "\n";
        cout <<  "Info: " << item->getInfo() << "\n";
        cout <<  "Cost: " << item->getCost() << "\n";
        cout <<  "Type: " << item->getType() << "\n";
        cout <<  "Is available: " << (item->getAvailable() ? "YES" : "NO") << "\n";

        if (item->getID() == shoppingCart[shoppingCart.size() - 1]->getID())
            cout << "=======================================\n";
        else
            cout << "- - - - - - - - - - - - - - - - - - - -\n";
    }
}

void Customer::clearSC() {
    shoppingCart.clear();
    cout <<"Shopping Cart cleared successfully!\n";
}

void Customer::finalizeOrder(Restaurant* r) {
    if (shoppingCart.empty()) {
        cout << "Oops! Shopping Cart is empty, please add some items.\n";
        return;
    }

    Order* newOrder = new Order(this, r);

    for (auto item : shoppingCart)
        newOrder->addItem(item);

    newOrder->setStatus("Preparing...");

    OrderDAO orderDAO(*connect);

    int realOrderID = orderDAO.saveOrder(newOrder);

    if(realOrderID != -1)
        newOrder->setOrderID(realOrderID);

    for(auto item : shoppingCart)
        orderDAO.saveOrderItem(realOrderID, item->getID(), 1, item->getCost());

    r->addOrder(newOrder);
    orderHistory.push_back(newOrder);
    shoppingCart.clear();

    cout << "Your order with the number " << newOrder->getOrderID() 
    << " has been registered.\n";
    newOrder->display();
}

void Customer::getOrderHistory() {
    OrderDAO orderDAO(*connect);
    vector <Order*> dbOrders = orderDAO.getOrdersByCustomer(getID());

    for (auto dbOrder : dbOrders) {
        bool found = 0;

        for (auto member : orderHistory)
            if (member->getOrderID() == dbOrder->getOrderID()) {
                found = 1;
                break;
            }

        if (!found)
            orderHistory.push_back(dbOrder);

        else
            delete dbOrder;
    }

    if (orderHistory.empty()) {
        cout << "Oops! No orders found!\n";
        return;
    }

    int counter = 1;

    cout << getName() << "'s order history: \n";
    
    cout << "=====================================\n";

    for(auto Order : orderHistory) {
        if (counter == 1)
            cout << "1st order:\n";
        else if (counter == 2)
            cout << "2nd order:\n";
        else if (counter == 3)
            cout << "3rd order:\n";
        else 
            cout << counter << "th order:\n";

        cout << "Order's status: " << Order->getStatus() << "\n";
        cout << "Order's ID: " << Order->getOrderID() << "\n";
        cout << "- - - - - - - - - - - - - - - - - - -\n";
        
        for (auto item : Order->getItems()) {
            cout <<  "ID: " << item->getID() << "\n";
            cout <<  "Name: " << item->getName() << "\n";
            cout <<  "Info: " << item->getInfo() << "\n";
            cout <<  "Cost: " << item->getCost() << "\n";
            cout <<  "Type: " << item->getType() << "\n";
            cout <<  "Is available: " << (item->getAvailable() ? "YES" : "NO") << "\n";

            if (item->getID() != Order->getItems()[Order->getItems().size() - 1]->getID())
                cout << "- - - - - - - - - - - - - - - - - - -\n";
        }

        cout << "=====================================\n";

        counter++;
    }
}

Manager::Manager(string n, int ID, Restaurant* r, DatabaseConnection* cn) 
: User(n, ID), myRest(r), connect(cn) {}

void Manager::editRestaurantInfo(string i) {
    myRest->setInfo(i);
}

void Manager::addToRestMenu(Item* item) {
    myRest->addMenuItem(item);

    ItemDAO itemDAO(*connect);
    itemDAO.addItem(item, myRest->getID());
}

void Manager::remFromRestMenu(int itemID) {
    myRest->remMenuItem(itemID);
}

void Manager::getOrders() {
    OrderDAO orderDAO(*connect);
    vector <Order*> dbOrders = orderDAO.getOrdersByRestaurant(myRest->getID());

    if (dbOrders.empty()) {
        cout << "Oops! No orders found!\n";
        return;
    }

    cout << myRest->getName() << "'s restaurant orders:\n";
    cout << "------------------------------\n";
    
    for (auto order : dbOrders) {
        cout << "Order ID: " << order->getOrderID() << "\n";
        cout << "Customer: " << order->getCustomer()->getName() << "\n";
        cout << "Status: " << order->getStatus() << "\n";
        cout << "------------------------------\n";
    }

    for (auto order : dbOrders) {
        delete order->getCustomer();
        delete order;
    }
}

void Manager::updateOrder(int orderID, string s) {
    OrderDAO orderDAO(*connect);
    orderDAO.updateOrderStatus(orderID, s);
    // myRest->setOrderStatus(orderID, s);
}

Restaurant* Manager::getRestaurant() const {
    return myRest;
}

SystemAdmin::SystemAdmin(string n, int ID, DatabaseConnection* cn) : User(n, ID) {
    connect = cn;
    restDAO = new RestaurantDAO(*connect);
}

SystemAdmin::~SystemAdmin() {
    delete restDAO;
}

void SystemAdmin::addRestaurant(int ID) {
    string name, address, phoneNumber, info;
    int prepTime;

    cout << "Enter restaurant name: \n";
    // cin >> name; cin.ignore();
    cin.ignore();
    getline(cin, name);

    cout << "Enter address: \n";
    getline(cin, address);

    cout << "Enter phone number: \n";
    // cin >> phoneNumber; cin.ignore();
    getline(cin, phoneNumber);

    cout << "Enter information: \n";
    getline(cin, info);

    cout << "Enter preparaion time: \n";
    prepTime = getValInt();

    Restaurant newRest(ID, name, address, 1, prepTime, phoneNumber, info);

    cout << (restDAO->addRestaurant(newRest) ? 
    "Restaurant added successfully!\n" : "Failed to add restaurant.\n");
}

void SystemAdmin::changeRestStatus(int ID, bool s) {
    cout << (restDAO->changeRestaurantStatus(ID, s) ? 
    "Restaurant status updated!\n" : "Failed to update status.\n");
}

void SystemAdmin::report() {
    auto rests = restDAO->getAllRestaurants();

    cout << "======== Restaurants's Report ========\n";
    
    cout << "Number of restaurants: " << rests.size() << "\n";

    int actives = 0;

    for (auto rest : rests)
        actives += (rest->getStatus());

    cout << "Active restaurants: " << actives << "\n";
    cout << "Inactive restaurants: " << rests.size() - actives << "\n";

    for (auto rest : rests) 
        delete rest;

    double sales = restDAO->getTotalSales();
    int orders = restDAO->getTotalOrders();
    // cout << "======================================\n";
    
    cout << "\n=========== User Activity ============\n";

    
    auto userActivity = restDAO->getUserActivity();
    
    if (userActivity.empty()) {
        cout << "No users found.\n";
    }
    
    else {
        cout << "Top customers by order count:\n";
        int rank = 1;
        
        for (auto& [name, count] : userActivity)
        cout << ' ' << rank++ << '.' << name << ": " << count << " orders\n";
    }
    
    // cout << "======================================\n";
}