#include "../include/User.h"
#include "../include/Color.h"
#include "../include/UserDAO.h"
#include "../include/ItemDAO.h"
#include "../include/OrderDAO.h"
#include "../include/CouponDAO.h"
#include "../include/Restaurant.h"

int getValInt() {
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

double getValDouble() {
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

User::User(string n, int ID) : name(n), userID(ID) {}

string User::getName() const {
    return name;
}

int User::getID() const {
    return userID;
}

Customer::Customer(string n, int ID, DatabaseConnection *cn)
    : User(n, ID), connect(cn), totalCost(0) {

    if (ID < 1) {
        loyaltyPoints = 0;
        levelStrategy = new NormalLevel();
        return;
    }

    string sql = "SELECT loyalty_points, membership_level FROM users WHERE id = " + to_string(ID) + ";";

    sqlite3_stmt *stmt;

    sqlite3_prepare_v2(connect->getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        loyaltyPoints = sqlite3_column_int(stmt, 0);
        string loadedLevel = (const char *)sqlite3_column_text(stmt, 1);

        if (loadedLevel == "Silver")
            levelStrategy = new SilverLevel();
        else if (loadedLevel == "Gold")
            levelStrategy = new GoldLevel();
        else if (loadedLevel == "VIP")
            levelStrategy = new VIPLevel();
        else
            levelStrategy = new NormalLevel();
    }

    else {
        loyaltyPoints = 0;
        levelStrategy = new NormalLevel();
    }

    sqlite3_finalize(stmt);
}

Customer::~Customer() {
    for (auto order : orderHistory)
        delete order;

    delete levelStrategy;

    levelHistory.clear();
    orderHistory.clear();
    shoppingCart.clear();
}

void Customer::addToSC(Item *item) {
    shoppingCart.push_back(item);
    totalCost += item->getCost();
    cout << Color::GREEN << item->getName() << " added successfully!\n"
         << Color::RESET;
}

void Customer::removeFromSC(int ItemID) {
    for (int i = 0; i < shoppingCart.size(); ++i)
        if (shoppingCart[i]->getID() == ItemID) {
            totalCost -= shoppingCart[i]->getCost();
            cout << Color::GREEN << shoppingCart[i]->getName()
                 << " removed from Shopping Cart.\n"
                 << Color::RESET;
            shoppingCart.erase(shoppingCart.begin() + i);
            return;
        }

    cout << Color::RED << "Sorry! This item wasn't found.\n"
         << Color::RESET;
}

void Customer::showSC() const {
    if (shoppingCart.empty()) {
        cout << Color::RED << "Oops! Shopping Cart is empty.\n"
             << Color::RESET;
        return;
    }

    cout << Color::BLUE << "\n"
         << getName() << "'s Shopping Cart: \n";
    cout << "=======================================\n"
         << Color::RESET;

    for (auto item : shoppingCart) {
        cout << Color::BLUE << "ID: " << item->getID() << "\n";
        cout << "Name: " << item->getName() << "\n";
        cout << "Info: " << item->getInfo() << "\n";
        cout << "Cost: " << item->getCost() << "$\n";
        cout << "Type: " << item->getType() << "\n";
        cout << "Is available: " << (item->getAvailable() ? "YES" : "NO") << "\n";

        if (item->getID() == shoppingCart[shoppingCart.size() - 1]->getID())
            cout << "=======================================\n"
                 << Color::RESET;
        else
            cout << "- - - - - - - - - - - - - - - - - - - -\n"
                 << Color::RESET;
    }
}

void Customer::clearSC() {
    shoppingCart.clear();
    totalCost = 0;
    cout << Color::GREEN << "Shopping Cart cleared successfully!\n"
         << Color::RESET;
}

double Customer::getTotalCost() const {
    return totalCost;
}

void Customer::finalizeOrder(Restaurant *r) {
    if (shoppingCart.empty()) {
        cout << Color::RED
             << "Oops! Shopping Cart is empty, please add some items.\n"
             << Color::RESET;
        return;
    }

    double basePrice = 0;

    for (auto item : shoppingCart)
        basePrice += item->getCost();

    double discountPercent = levelStrategy->getDiscount();
    double discountAmount = basePrice * (discountPercent / 100);
    double discountedPrice = basePrice - discountAmount;
    double shippingCost = levelStrategy->getShippingCost();
    double finalPrice = discountedPrice + shippingCost;

    int earnedPoints = (int)(basePrice * levelStrategy->getMultiplier());

    Order *newOrder = new Order(this, r);

    newOrder->setBasePrice(basePrice);
    newOrder->setDiscount(discountPercent);
    newOrder->setShippingCost(shippingCost);
    newOrder->setEarnedPoints(earnedPoints);
    newOrder->setLevelAtOrder(levelStrategy->getLevelName());

    for (auto item : shoppingCart)
        newOrder->addItem(item);

    newOrder->setStatus("preparing");
    newOrder->setTotalCost(finalPrice);

    OrderDAO orderDAO(*connect);

    int realOrderID = orderDAO.saveOrder(newOrder);

    if (realOrderID != -1)
        newOrder->setOrderID(realOrderID);

    map<int, int> itemCnt;

    for (auto item : shoppingCart)
        itemCnt[item->getID()]++;

    for (auto &[itemID, count] : itemCnt) {
        Item *itemPtr = nullptr;

        for (auto item : shoppingCart)
            if (item->getID() == itemID) {
                itemPtr = item;
                break;
            }

        if (itemPtr != nullptr)
            orderDAO.saveOrderItem(realOrderID, itemID, count, itemPtr->getCost());
    }

    r->addOrder(newOrder);
    orderHistory.push_back(newOrder);
    shoppingCart.clear();

    loyaltyPoints += earnedPoints;
    updateLevel();

    UserDAO userDAO(*connect);
    userDAO.updateUserLevel(getID(), loyaltyPoints, levelStrategy->getLevelName());

    cout << Color::GREEN << "Your order with the number " << newOrder->getOrderID()
         << " has been registered.\n"
         << Color::RESET;
    newOrder->display();

    newOrder->displayDetailedInvoice();

    totalCost = 0;

    updateBadges();
}

void Customer::syncOrderHistory() {
    OrderDAO orderDAO(*connect);
    vector<Order *> dbOrders = orderDAO.getOrdersByCustomer(getID());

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
}

void Customer::getOrderHistory() {
    syncOrderHistory();

    if (orderHistory.empty()) {
        cout << Color::RED << "Oops! No orders found!\n"
             << Color::RESET;
        return;
    }

    reverse(orderHistory.begin(), orderHistory.end());

    int counter = 1;

    cout << Color::BLUE << getName() << "'s order history: \n";

    cout << "=====================================\n"
         << Color::RESET;

    for (auto Order : orderHistory) {
        if (counter == 1)
            cout << Color::BLUE << "1st order:\n";
        else if (counter == 2)
            cout << Color::BLUE << "2nd order:\n";
        else if (counter == 3)
            cout << Color::BLUE << "3rd order:\n";
        else
            cout << Color::BLUE << counter << "th order:\n";

        cout << "Order's ID: " << Order->getOrderID() << "\n";
        cout << "Order's status: " << Order->getStatus() << "\n";
        cout << "Order's total cost: " << Order->getTotalCost() << "$\n";
        cout << "- - - - - - - - - - - - - - - - - - -\n";

        for (auto item : Order->getItems()) {
            cout << "ID: " << item->getID() << "\n";
            cout << "Name: " << item->getName() << "\n";
            cout << "Info: " << item->getInfo() << "\n";
            cout << "Cost: " << item->getCost() << "$\n";
            cout << "Type: " << item->getType() << "\n";

            if (item->getID() != Order->getItems()[Order->getItems().size() - 1]->getID())
                cout << "- - - - - - - - - - - - - - - - - - -\n";
        }

        cout << "=====================================\n"
             << Color::RESET;

        counter++;
    }

    reverse(orderHistory.begin(), orderHistory.end());
}

int Customer::getLoyaltyPoints() const {
    return loyaltyPoints;
}

int Customer::getPointstoNextLevel() const {
    int points = loyaltyPoints;

    if (points < 100)
        return 100 - points;

    else if (points < 300)
        return 300 - points;

    else if (points < 700)
        return 700 - points;

    else
        return 0;
}

string Customer::getCurrentLevel() const {
    return levelStrategy->getLevelName();
}

void Customer::addPoints(int p) {
    loyaltyPoints += p;
    updateLevel();
}

void Customer::setLevel(MembershipLevel *newLevel) {
    if (newLevel == nullptr)
        return;

    string oldLevel = levelStrategy->getLevelName();
    string newLevelName = newLevel->getLevelName();

    if (oldLevel != newLevelName) {
        levelHistory.push_back(oldLevel + " -> " + newLevelName);

        bool isUp = newLevel->getRequiredPoints() > levelStrategy->getRequiredPoints();

        if (isUp)
            cout << Color::GREEN << "Congratulations! You've been upgraded to "
                 << newLevelName << " level!\n"
                 << Color::RESET;

        else
            cout << Color::YELLOW << "Your membership level has been downgraded to "
                 << newLevelName << ".\n"
                 << Color::RESET;

        UserDAO userDAO(*connect);
        userDAO.updateUserLevel(getID(), loyaltyPoints, newLevelName);
        userDAO.saveLevelHistory(getID(), oldLevel, newLevelName);
    }

    delete levelStrategy;
    levelStrategy = newLevel;
}

void Customer::updateLevel() {
    MembershipLevel *newLevel = nullptr;

    int points = loyaltyPoints;

    if (points >= 700)
        newLevel = new VIPLevel();
    else if (points >= 300)
        newLevel = new GoldLevel();
    else if (points >= 100)
        newLevel = new SilverLevel();
    else
        newLevel = new NormalLevel();

    if (levelStrategy->getLevelName() != newLevel->getLevelName())
        setLevel(newLevel);

    else
        delete newLevel;
}

void Customer::showLevelInfo() const {
    cout << Color::BLUE
         << "\n---------- LEVEL INFO ----------"
         << "\nLevel: " << levelStrategy->getLevelName()
         << "\nPoints: " << loyaltyPoints
         << "\nMultiplier: " << levelStrategy->getMultiplier()
         << "x\nDiscount: " << levelStrategy->getDiscount()
         << "%\nShipping: " << levelStrategy->getShippingCost()
         << "$\n";

    int nxtLvlPoints = 0;
    string nxtLvlName = "MAX";

    if (loyaltyPoints < 100) {
        nxtLvlPoints = 100 - loyaltyPoints;
        nxtLvlName = "Silver";
    }

    else if (loyaltyPoints < 300) {
        nxtLvlPoints = 300 - loyaltyPoints;
        nxtLvlName = "Gold";
    }

    else if (loyaltyPoints < 700) {
        nxtLvlPoints = 700 - loyaltyPoints;
        nxtLvlName = "VIP";
    }

    if (nxtLvlPoints > 0)
        cout << "Next level: " << nxtLvlName
             << " (need " << nxtLvlPoints << " more points)\n";
    else
        cout << "Congratulations! You're at the highest level!\n";

    cout << "--------------------------------\n"
         << Color::RESET;
}

void Customer::setLoyaltyPoints(int p) {
    loyaltyPoints = p;
}

void Customer::setMemberShipLevel(const string &level) {
    delete levelStrategy;

    if (level == "Silver")
        levelStrategy = new SilverLevel();

    else if (level == "Gold")
        levelStrategy = new GoldLevel();

    else if (level == "VIP")
        levelStrategy = new VIPLevel();

    else
        levelStrategy = new NormalLevel();
}

string Customer::getLevelColor() const {
    return levelStrategy->getLevelColor();
}

void Customer::updateBadges() {
    syncOrderHistory();

    badges.clear();

    if (orderHistory.size() >= 3)
        badges.push_back("Frequent Buyer");

    if (orderHistory.size() >= 10)
        badges.push_back("Loyal Customer");

    double total = 0;

    for (auto order : orderHistory)
        total += order->getTotalCost();

    if (total > 1000)
        badges.push_back("Big Spender");

    if (connect != nullptr) {
        OrderDAO orderDAO(*connect);

        if (orderDAO.hasNightOrder(getID()))
            badges.push_back("Night Customer");
    }
}

const vector<string> &Customer::getBadges() const {
    return badges;
}

void Customer::checkAndIssueMonthlyCoupons() {
    if (connect == nullptr)
        return;

    CouponDAO couponDAO(*connect);

    int count = 0;
    double disPercent = 0;

    string level = levelStrategy->getLevelName();

    if (level == "Silver")
        count = 1, disPercent = 10;
    else if (level == "Gold")
        count = 1, disPercent = 15;
    else if (level == "VIP")
        count = 3, disPercent = 20;
    else
        return;

    int alrdIssued = couponDAO.getIssuedCountofMonth(getID());

    for (int i = alrdIssued; i < count; ++i) {
        string code = "CPN-" + to_string(getID()) + '-' + to_string(rand() % 9000 + 1000);
        
        if (couponDAO.issueCoupon(getID(), disPercent, code))
            cout << Color::GREEN << "You received a new coupon: " << code
                << " (" << disPercent << "% off)\n"
                << Color::RESET;
    }
}

void Customer::showCoupons() const {
    if (connect == nullptr)
        return;

    CouponDAO couponDAO(*connect);

    auto coupons = couponDAO.getUnusedCoup(getID());

    if (coupons.empty()) {
        cout << Color::RED << "You have no unused coupons.\n"
             << Color::RESET;

        return;
    }

    cout << Color::YELLOW << "\n-------- YOUR COUPONS --------\n";

    for (auto &[cpID, cpDis] : coupons)
        cout << " Coupon ID: " << cpID << "| Discount: " << cpDis << "%\n";

    cout << "------------------------------\n"
         << Color::RESET;
}

void Customer::checkForDowngrade() {
    if (connect == nullptr)
        return;

    string cur = levelStrategy->getLevelName();

    if (cur == "Normal")
        return;

    OrderDAO orderDAO(*connect);
    int daysSince = orderDAO.getDaysSinceLastOrder(getID());

    const int PERIOD = 30;

    if (daysSince == -1 || daysSince >= PERIOD) {
        MembershipLevel *down = nullptr;

        if (cur == "VIP")
            down = new GoldLevel();

        else if (cur == "Gold")
            down = new SilverLevel();

        else if (cur == "Silver")
            down = new NormalLevel();

        if (down != nullptr)
            setLevel(down);
    }
}

Manager::Manager(string n, int ID, Restaurant *r, DatabaseConnection *cn)
    : User(n, ID), myRest(r), connect(cn) {}

void Manager::editRestaurantInfo(int choice) {
    if (choice == 1) {
        cout << "Enter new name: \n";
        string newName;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, newName);
        myRest->setName(newName);
    }

    else if (choice == 2) {
        cout << "Enter new address: \n";
        string newAddress;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, newAddress);
        myRest->setAddress(newAddress);
    }

    else if (choice == 3) {
        cout << "Enter new preparation time: \n";
        int newPrepTime;
        newPrepTime = getValInt();
        myRest->setPrepTime(newPrepTime);
    }

    else if (choice == 4) {
        cout << "Enter new phone number: \n";
        string newPN;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, newPN);
        myRest->setPhoneNumber(newPN);
    }

    else {
        cout << "Enter new description: \n";
        string newDesc;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, newDesc);
        myRest->setInfo(newDesc);
    }

    RestaurantDAO restDAO(*connect);
    restDAO.updateRestaurant(*myRest);

    cout << Color::GREEN << "Information successfully edited!\n"
         << Color::RESET;
}

void Manager::addToRestMenu(Item *item) {
    ItemDAO itemDAO(*connect);
    int realID = itemDAO.addItem(item, myRest->getID());

    if (realID != -1)
        item->setID(realID);

    myRest->addMenuItem(item);
}

void Manager::remFromRestMenu(int itemID) {
    myRest->remMenuItem(itemID);

    ItemDAO itemDAO(*connect);
    itemDAO.deleteItem(itemID);
}

void Manager::editMenuItem(int itemID, int choice) {
    ItemDAO itemDAO(*connect);
    Item *myItem = nullptr;

    for (auto item : myRest->getMenu())
        if (item->getID() == itemID) {
            myItem = item;
            break;
        }

    if (!myItem) {
        cout << Color::RED << "Oops! Item not found.\n"
             << Color::RESET;
        return;
    }

    if (choice == 1) {
        cout << "Enter new cost: \n";
        double newCost;
        newCost = getValDouble();
        myItem->setCost(newCost);
        itemDAO.updateItem(myItem);
    }

    else if (choice == 2) {
        cout << "Enter new description: \n";
        string newDesc;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, newDesc);
        myItem->setInfo(newDesc);
        itemDAO.updateItem(myItem);
    }

    else {
        cout << "Is available? (1 for yes and 0 for no): \n";
        bool avail;
        avail = getValInt();
        myItem->setAvailable(avail);
        itemDAO.changeAvailability(itemID, avail);
    }

    cout << Color::GREEN << "Item successfully edited!\n"
         << Color::RESET;
}

void Manager::getOrders() const {
    OrderDAO orderDAO(*connect);
    vector<Order *> dbOrders = orderDAO.getOrdersByRestaurant(myRest->getID());

    if (dbOrders.empty()) {
        cout << Color::RED << "Oops! No orders found!\n"
             << Color::RESET;
        return;
    }

    cout << Color::BLUE << myRest->getName() << "'s restaurant orders:\n";
    cout << "------------------------------\n"
         << Color::RESET;

    for (auto order : dbOrders) {
        cout << Color::BLUE << "Order ID: " << order->getOrderID() << "\n";
        cout << "Customer: " << order->getCustomer()->getName() << "\n";
        cout << "Status: " << order->getStatus() << "\n";
        cout << "------------------------------\n"
             << Color::RESET;
    }

    for (auto order : dbOrders) {
        delete order->getCustomer();
        delete order;
    }
}

void Manager::updateOrder(int orderID, string s) {
    OrderDAO orderDAO(*connect);

    Order *exis = orderDAO.getOrder(orderID);

    string oldStat = (exis != nullptr) ? exis->getStatus() : "";

    delete exis;

    orderDAO.updateOrderStatus(orderID, s);

    if (s == "cancelled" && oldStat != "cancelled") {
        int customerID, earnedP;

        if (orderDAO.getOrderPointsInfo(orderID, customerID, earnedP) && earnedP > 0) {
            UserDAO userDAO(*connect);

            User *use = userDAO.getUserByID(customerID);
            Customer *cust = dynamic_cast<Customer *>(use);

            if (cust != nullptr) {
                int newP = cust->getLoyaltyPoints() - earnedP;

                if (newP < 0)
                    newP = 0;

                cust->setLoyaltyPoints(newP);
                cust->updateLevel();

                userDAO.updateUserLevel(customerID, newP, cust->getCurrentLevel());

                cout << Color::YELLOW << "Note: " << earnedP << " loyalty points have been deducted from "
                     << "the customer due to order cancellation.\n"
                     << Color::RESET;
            }

            delete use;
        }
    }
}

Restaurant *Manager::getRestaurant() const {
    return myRest;
}

SystemAdmin::SystemAdmin(string n, int ID, DatabaseConnection *cn) : User(n, ID) {
    connect = cn;
    restDAO = new RestaurantDAO(*connect);
}

SystemAdmin::~SystemAdmin() {
    delete restDAO;
}

void SystemAdmin::addRestaurant(int ID) {
    string name, address, phoneNumber, info;
    int prepTime;

    cout << Color::BLUE << "Enter restaurant name: \n";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, name);

    cout << "Enter address: \n";
    getline(cin, address);

    cout << "Enter phone number: \n";

    getline(cin, phoneNumber);

    cout << "Enter information: \n";
    getline(cin, info);

    cout << "Enter preparaion time: \n"
         << Color::RESET;
    prepTime = getValInt();

    Restaurant newRest(ID, name, address, 1, prepTime, phoneNumber, info);

    if (restDAO->addRestaurant(newRest))
        cout << Color::GREEN << "Restaurant added successfully!\n"
             << Color::RESET;
    else
        cout << Color::RED << "Failed to add restaurant.\n"
             << Color::RESET;
}

void SystemAdmin::changeRestStatus(int ID, bool s) {
    if (restDAO->changeRestaurantStatus(ID, s))
        cout << Color::GREEN << "Restaurant status updated!\n"
             << Color::RESET;
    else
        cout << Color::RED << "Failed to update status.\n"
             << Color::RESET;
}

void SystemAdmin::report() const {
    auto rests = restDAO->getAllRestaurants();

    cout << Color::BLUE << "======== Restaurants's Report ========\n";

    cout << "Number of restaurants: " << rests.size() << "\n";

    int actives = 0;

    for (auto rest : rests)
        actives += (rest->getStatus());

    cout << "Active restaurants: " << actives << "\n";
    cout << "Inactive restaurants: " << rests.size() - actives << "\n"
         << Color::RESET;

    for (auto rest : rests)
        delete rest;

    double sales = restDAO->getTotalSales();
    int orders = restDAO->getTotalOrders();

    cout << Color::BLUE << "\n============ Sales report ============\n";
    cout << " Total sales: " << sales << "$\n";
    cout << " Total orders: " << orders << "\n";

    cout << Color::BLUE << "\n=========== User activity ============\n"
         << Color::RESET;

    auto userActivity = restDAO->getUserActivity();

    if (userActivity.empty()) {
        cout << Color::RED << "No users found.\n"
             << Color::RESET;
    }

    else {
        cout << Color::BLUE << "Top customers by order count:\n"
             << Color::RESET;
        int rank = 1;

        for (auto &[name, count] : userActivity)
            cout << Color::BLUE << ' ' << rank++ << '.' << name
                 << ": " << count << " orders\n"
                 << Color::RESET;
    }

    UserDAO userDAO(*connect);
    map<string, int> levelDist = userDAO.getLevelDistribution();

    cout << Color::BLUE << "\n========= Membership levels ==========\n"
         << Color::RESET;

    vector<string> levels = {"Normal", "Silver", "Gold", "VIP"};

    for (auto &lvl : levels) {
        int count = levelDist.count(lvl) ? levelDist[lvl] : 0;
        cout << Color::BLUE << " - " << lvl << ": " << count << " user(s)\n"
             << Color::RESET;
    }
}

void SystemAdmin::adjustUserPoints(int userID, int newP) {
    if (newP < 0) {
        cout << Color::RED << "Points can't be negative!\n"
             << Color::RESET;
        return;
    }

    UserDAO userDAO(*connect);

    string sql = "SELECT loyalty_points, membership_level FROM users WHERE id = " + to_string(userID);

    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(connect->getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    int oldPoints = 0;
    string oldLevel = "Normal";

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        oldPoints = sqlite3_column_int(stmt, 0);
        oldLevel = (const char *)sqlite3_column_text(stmt, 1);
    }

    sqlite3_finalize(stmt);

    string newLevel = userDAO.calculateLevel(newP);

    if (userDAO.updateUserPoints(userID, newP)) {
        userDAO.updateUserLevel(userID, newLevel);
        userDAO.saveLevelHistory(userID, oldLevel, newLevel);

        cout << Color::GREEN << "User points updated successfully!\n"
             << "old points: " << oldPoints << " -> new points: " << newP << "\n"
             << "Level changed from " << oldLevel << " to " << newLevel << "\n"
             << Color::RESET;
    }

    else
        cout << Color::RED << "Failed to update user points!\n"
             << Color::RESET;
}

void SystemAdmin::showLevelChangeLogs() const {
    string sql = "SELECT id, user_id, old_level, new_level, change_date FROM level_history ORDER BY change_date DESC;";

    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(connect->getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    bool hasRecords = false;

    cout << Color::BLUE << "\n------------ LEVEL CHANGE HISTORY ------------\n";
    cout << " ID | UserID | Old Level | New Level | Date\n";
    cout << "----------------------------------------------\n"
         << Color::RESET;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        hasRecords = true;
        int id = sqlite3_column_int(stmt, 0);
        int userId = sqlite3_column_int(stmt, 1);
        string oldLevel = (const char *)sqlite3_column_text(stmt, 2);
        string newLevel = (const char *)sqlite3_column_text(stmt, 3);
        string date = (const char *)sqlite3_column_text(stmt, 4);

        cout << ' ' << id << " | " << userId << " | " << oldLevel << " | " << newLevel << " | " << date << "\n";
    }

    sqlite3_finalize(stmt);

    if (!hasRecords)
        cout << Color::YELLOW << "No level change history found.\n"
             << Color::RESET;
}

void SystemAdmin::runDowngradeCheck() {
    UserDAO userDAO(*connect);
    vector<int> customerIDs = userDAO.getAllCustomerIDs();

    int downCnt = 0;

    for (int id : customerIDs) {
        User *usr = userDAO.getUserByID(id);
        Customer *cust = dynamic_cast<Customer *>(usr);

        if (cust != nullptr) {
            string before = cust->getCurrentLevel();
            cust->checkForDowngrade();

            if (cust->getCurrentLevel() != before)
                downCnt++;
        }

        delete usr;
    }

    cout << Color::YELLOW << downCnt << " customer(s) were downgraded due to inactivity.\n"
         << Color::RESET;
}