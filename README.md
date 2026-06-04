# 🍽️ Restaurant Order Manager
![Project Preview](screenshot.png)

A console-based restaurant order management system similar to SnappFood, developed in C++ with SQLite database and colorful UI.

## 📝 Description

A complete restaurant management system developed for the **Advanced Programming** course. Features three user roles (Customer, Manager, Admin), full database persistence using SQLite, and an intuitive color-coded console interface.


## 📥 Download (Ready to Run)

You don't need to compile the code! Download the latest portable version for Windows:

👉 **[Download Latest Release](https://github.com/EHSBIZ/Restaurant-Order-Manager/releases/tag/v1.0.0)**

*Note: Place `sqlite3.dll` in the same folder as the executable.*

## ✨ Features

- **Three User Roles**: Customer, Manager, System Admin with different access levels
- **Shopping Cart**: Add/remove items, real-time price calculation
- **Order Management**: Place orders, track status, view history
- **Menu Management**: Managers can add/remove food and drink items
- **System Reports**: Admin can view sales statistics and user activity
- **Database Persistence**: All data saved to SQLite (survives restart)
- **Colorful UI**: ANSI color codes for better user experience
- **Input Validation**: Robust error handling for all user inputs

## 🛠️ Technologies Used

| Technology | Purpose |
|------------|---------|
| **C++17** | Core language |
| **SQLite3** | Database |
| **OOP** | Classes, inheritance, polymorphism |
| **DAO Pattern** | Database abstraction |
| **STL** | Vectors, strings, maps |

## 📁 Project Structure

```
RestaurantSystem/
├── include/          # Header files (.h)
├── src/              # Source files (.cpp)
├── database/         # SQLite database
└── main.cpp          # Entry point
```

## 🚀 How to Run (For Developers)

### Prerequisites
- C++ compiler (GCC/MinGW)
- SQLite3 library

### Compilation
```bash
# Clone the repository
git clone https://github.com/EHSBIZ/Restaurant-Order-Manager.git

# Compile
g++ -o food_app main.cpp src/*.cpp -I include -lsqlite3

# Run
./food_app
```

### Windows (Static Build - No DLL)
```bash
g++ -o food_app.exe main.cpp src/*.cpp src/sqlite3.c -I include -static-libgcc -static-libstdc++
```

## 👥 User Roles

| Role | Access |
|------|--------|
| **Customer** | Browse restaurants, order food, view history |
| **Manager** | Manage menu, view/update orders |
| **Admin** | Add restaurants, system reports |

## 🗄️ Database Schema

| Table | Purpose |
|-------|---------|
| `restaurants` | Restaurant information |
| `users` | User credentials & roles |
| `items` | Menu items (food/drink/other) |
| `orders` | Order headers |
| `order_items` | Items per order |

## 🎨 Color Coding

| Color | Meaning |
|-------|---------|
| 🟢 Green | Success |
| 🔴 Red | Errors |
| 🔵 Blue | Information |
| 🟡 Yellow | Menus |

<!-- ## 👨‍💻 Author

**Ehsan**  
Ferdowsi University of Mashhad - Advanced Programming Course

---

*Made with ❤️ in Mashhad* -->
