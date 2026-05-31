/*               In The Name Of God                */
#include                              <bits/stdc++.h>
#include                             "include/Item.h"
#include                             "include/User.h"
#include                            "include/Order.h"
#include                       "include/Restaurant.h"
using                                  namespace std;
#define int                                 long long
#define sw                            sync_with_stdio
#pragma GCC       optimize("Ofast, unroll-loops, O3")
#define fast       ios::sw(0),cin.tie(0),cout.tie(0);
const int   N = 1e5 + 5, M = 1e9 + 7, inf = 1e18 + 8;


signed main() {
    fast; 

    srand(time(nullptr));

    //cout << yekseri tozihat

    int role;
    string name;

    cout << "Enter your name:\n";

    cin >> name;

    cout << "Enter a number for your role (1.Customer/2.Manager/3.System admin):\n";


    while (true) {
        cin >> role;

        if (1 <= role && role <= 3)
            break;

        cout << "Try again! enter 1 or 2 or 3.\n";
    }

    Restaurant myRest(1001, "myRest", "Mashhad, Ahmadabad", 1, 35, "05176459872", "best restaurant in mashhad!");
    Drink drink1(1, "Soda", "just a drink", 5, "Drink", 1, 900);

    if (role == 1) {
        cout << "Hello " << name << "! You have successfully logged in as customer!\n";
        Customer customer(name);

        cout << "Actions:\n";
        cout << "shopping cart: (1.add item/2.remove item/3.show/4.clear)\n";
        cout << "5.finalize order/6.get order history/7.exit\n";

        // cout << "1.add item to shopping cart\n";
        // cout << "2.remove item from shopping cart\n";
        // cout << "3.show shopping cart\n";
        // cout << "4.clear shopping cart\n";

        
        while (true) {
            cout << "so what do you want to do?:\n";

            int action;
            cin >> action;

            while (action < 1 || action > 7) {
                cout << "Try again! enter from 1 to 7.\n";
                cin >> action;
            }

            if (action == 1) {
                customer.addToSC(&drink1);
                // inja dorost beshe
            }

            else if (action == 2) {
                cout << "Enter item id: \n";
                int itemID;
                cin >> itemID;
                customer.removeFromSC(itemID);
            }

            else if (action == 3) 
                customer.showSC();

            else if (action == 4)
                customer.clearSC();

            else if (action == 5)
                customer.finalizeOrder(&myRest);

            else if (action == 6)
                customer.getOrderHistory();

            else
                break;
        }
    }
    
    else if (role == 2) {
        cout << "Hello " << name << "! You have successfully logged in as manager!\n";
        Manager manager(name, &myRest);

        cout << "Actions:\n";
        cout << "1.edit restaurant info/2.add to menu/3.remove from menu\n/4.get orders/5.update order/6.exit\n";
        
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
                cin >> newinfo;
                manager.editRestaurantInfo(newinfo);
            }

            else if (action == 2) {
                manager.addToRestMenu(&drink1);
                // inja dorost beshe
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
        SystemAdmin systemAdmin(name);

        cout << "Actions:\n";
        cout << "1.add restaurant/2.change restaurant status/3.report of selling/4.exit\n";
        
        while (true) {
            cout << "so what do you want to do?:\n";

            int action;
            cin >> action;

            while (action < 1 || action > 4) {
                cout << "Try again! enter from 1 to 4.\n";
                cin >> action;
            }

            if (action == 1) 
                systemAdmin.addRestaurant();
                
            else if (action == 2) {
                cout << "Enter the new status:\n";
                string newst;
                cin >> newst;
                systemAdmin.changeRestaurantStatus(newst);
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