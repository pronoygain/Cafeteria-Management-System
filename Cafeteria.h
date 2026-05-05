#ifndef CAFETERIA_H
#define CAFETERIA_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <algorithm>
#include <stdexcept>
#include <iomanip>
#include <ctime>
#include <cstring>
#include <string>
#include <limits>

using namespace std;
const string MENU_FILE   = "menu.txt";
const string ORDERS_FILE = "orders.txt";
const string USERS_FILE  = "users.bin";

class Person {
protected:
    string name;
    string username;
    string password;

public:
    Person(const string& n, const string& u, const string& p)
        : name(n), username(u), password(p) {}

    virtual ~Person() {}

    string getName()     const { return name; }
    string getUsername() const { return username; }
    bool   checkPass(const string& p) const { return password == p; }

    virtual string getRole() const = 0;
    virtual void   showMenu()      = 0;
};

class MenuItem {
private:
    static int nextId;   

    int    id;
    string name;
    double price;
    string category;
    int    stock;

public:

    MenuItem() : id(0), price(0.0), stock(0) {}


    MenuItem(const string& n, double p, const string& cat, int s)
        : id(++nextId), name(n), price(p), category(cat), stock(s) {}


    MenuItem(int id_, const string& n, double p, const string& cat, int s)
        : id(id_), name(n), price(p), category(cat), stock(s) {
        if (id_ >= nextId) nextId = id_ + 1;
    }

    ~MenuItem() {}

    int    getId()       const { return id; }
    string getName()     const { return name; }
    double getPrice()    const { return price; }
    string getCategory() const { return category; }
    int    getStock()    const { return stock; }

    bool reduceStock(int qty) {
        if (stock < qty) return false;
        stock -= qty;
        return true;
    }

 
    bool operator<(const MenuItem& o) const { return price < o.price; }
    bool operator==(const MenuItem& o) const { return id == o.id; }

    void display() const {
        cout << "  " << left
             << setw(4)  << id
             << setw(20) << name
             << setw(13) << category
             << fixed << setprecision(2) << setw(8) << price
             << "Stock: " << stock << "\n";
    }


    void writeTxt(ofstream& f) const {
        f << id << "|" << name << "|" << price << "|"
          << category << "|" << stock << "\n";
    }

    static MenuItem readTxt(const string& line) {
        istringstream ss(line);
        string tok;
        int id, stock;
        double price;
        string name, cat;
        getline(ss, tok,  '|'); id    = stoi(tok);
        getline(ss, name, '|');
        getline(ss, tok,  '|'); price = stod(tok);
        getline(ss, cat,  '|');
        getline(ss, tok,  '|'); stock = stoi(tok);
        return MenuItem(id, name, price, cat, stock);
    }
};
int MenuItem::nextId = 0;   


struct OrderItem {
    int    itemId;
    string itemName;
    int    qty;
    double unitPrice;

    double subtotal() const { return qty * unitPrice; }
};


class Order {
private:
    static int nextId;

    int               id;
    string            staffName;
    vector<OrderItem> items;
    string            status;  // Pending | Ready | Completed
    string            date;    // YYYY-MM-DD

public:
    
    Order() : id(0) {}

    Order(const string& staff)
        : id(++nextId), staffName(staff), status("Pending") {
        time_t now = time(nullptr);
        char buf[11];
        strftime(buf, sizeof(buf), "%Y-%m-%d", localtime(&now));
        date = buf;
    }

    
    Order(int id_, const string& staff, const string& stat, const string& d)
        : id(id_), staffName(staff), status(stat), date(d) {
        if (id_ >= nextId) nextId = id_ + 1;
    }

    ~Order() {}

    void addItem(const OrderItem& oi) { items.push_back(oi); }

    double total() const {
        double t = 0;
        for (auto& i : items) t += i.subtotal();
        return t;
    }

    int    getId()     const { return id; }
    string getStaff()  const { return staffName; }
    string getStatus() const { return status; }
    string getDate()   const { return date; }
    const vector<OrderItem>& getItems() const { return items; }

    void setStatus(const string& s) { status = s; }

    void display() const {
        cout << "\n  Order #" << id << "  [" << status << "]"
             << "  Staff: " << staffName << "  Date: " << date << "\n";
        cout << "  " << string(52, '-') << "\n";
        for (auto& i : items)
            cout << "  " << left << setw(20) << i.itemName
                 << i.qty<< "x  " 
                 << fixed << setprecision(2) << i.unitPrice <<" "
                 <<i.subtotal() << "\n";
        cout << "  " << string(52, '-') << "\n";
        cout << "  TOTAL: " << fixed << setprecision(2) << total() << "\n";
    }


    void writeTxt(ofstream& f) const {
        f << "ORDER|" << id << "|" << staffName << "|" << status << "|" << date << "\n";
        for (auto& i : items)
            f << "ITEM|" << i.itemId << "|" << i.itemName << "|"
              << i.qty << "|" << i.unitPrice << "\n";
    }
};
int Order::nextId = 0;


class FileManager {
public:

    struct UserRecord {
        char username[32];
        char password[32];
        char role[8];    // "admin" or "staff"
        char name[32];
    };

    static void saveMenu(const vector<MenuItem>& items) {
        ofstream f(MENU_FILE);   
        if (!f) throw runtime_error("Cannot write " + MENU_FILE);
        for (auto& m : items) m.writeTxt(f);
    }

    static vector<MenuItem> loadMenu() {
        vector<MenuItem> items;
        ifstream f(MENU_FILE);
        if (!f) return items;   
        string line;
        while (getline(f, line))
            if (!line.empty()) items.push_back(MenuItem::readTxt(line));
        return items;
    }

    static void appendOrder(const Order& o) {
        ofstream f(ORDERS_FILE, ios::app); 
        if (!f) throw runtime_error("Cannot write " + ORDERS_FILE);
        o.writeTxt(f);
    }

    static void saveAllOrders(const vector<Order>& orders) {
        ofstream f(ORDERS_FILE); 
        if (!f) throw runtime_error("Cannot write " + ORDERS_FILE);
        for (auto& o : orders) o.writeTxt(f);
    }

    static vector<Order> loadOrders() {
        vector<Order> orders;
        ifstream f(ORDERS_FILE);
        if (!f) return orders;
        string line;
        while (getline(f, line)) {
            if (line.empty()) continue;
            istringstream ss(line);
            string type;
            getline(ss, type, '|');
            if (type == "ORDER") {
                string ids, staff, status, date;
                getline(ss, ids,    '|');
                getline(ss, staff,  '|');
                getline(ss, status, '|');
                getline(ss, date);
                orders.emplace_back(stoi(ids), staff, status, date);
            } else if (type == "ITEM" && !orders.empty()) {
                OrderItem oi;
                string ids, qty, price;
                getline(ss, ids,  '|');
                getline(ss, oi.itemName, '|');
                getline(ss, qty,  '|');
                getline(ss, price);
                oi.itemId    = stoi(ids);
                oi.qty       = stoi(qty);
                oi.unitPrice = stod(price);
                orders.back().addItem(oi);
            }
        }
        return orders;
    }

    static void saveUsers(const vector<UserRecord>& users) {
        ofstream f(USERS_FILE, ios::binary | ios::trunc);
        if (!f) throw runtime_error("Cannot write " + USERS_FILE);
        for (auto& u : users)
            f.write(reinterpret_cast<const char*>(&u), sizeof(UserRecord));
    }

    static vector<UserRecord> loadUsers() {
        vector<UserRecord> users;
        ifstream f(USERS_FILE, ios::binary);
        if (!f) return users;
        UserRecord u;
        while (f.read(reinterpret_cast<char*>(&u), sizeof(UserRecord)))
            users.push_back(u);
        return users;
    }

    static void seedUsers() {
        ifstream check(USERS_FILE, ios::binary | ios::ate);
        if (check && check.tellg() > 0) return;

        auto make = [](const char* u, const char* p,
                       const char* r, const char* n) {
            UserRecord rec{};
            strncpy(rec.username, u, 31);
            strncpy(rec.password, p, 31);
            strncpy(rec.role,     r, 7);
            strncpy(rec.name,     n, 31);
            return rec;
        };
        vector<UserRecord> defaults = {
            make("admin",  "admin123", "admin", "Administrator"),
            make("staff1", "staff123", "staff", "Alice"),
            make("staff2", "staff456", "staff", "Bob")
        };
        saveUsers(defaults);
    }
};

template<typename T>
T* findById(vector<T>& vec, int id) {
    for (auto& v : vec)
        if (v.getId() == id) return &v;
    return nullptr;
}

class Cafeteria {
private:
    vector<MenuItem> menu;    // STL vector
    vector<Order>    orders;  // STL vector

public:
    Cafeteria() {
        menu   = FileManager::loadMenu();
        orders = FileManager::loadOrders();
    }

    ~Cafeteria() {

        FileManager::saveMenu(menu);
        FileManager::saveAllOrders(orders);
    }

    void addItem(const string& name, double price,
                 const string& cat, int stock) {
        menu.emplace_back(name, price, cat, stock);
        FileManager::saveMenu(menu);
        cout << "  Item added successfully.\n";
    }

    bool removeItem(int id) {

        auto it = find_if(menu.begin(), menu.end(),
                          [id](const MenuItem& m){ return m.getId() == id; });
        if (it == menu.end()) return false;
        menu.erase(it);
        FileManager::saveMenu(menu);
        return true;
    }

    void viewMenu() const {
        if (menu.empty()) { cout << "  Menu is empty.\n"; return; }
        cout << "\n  " << string(58, '=') << "\n";
        cout << "  " << left << setw(4) << "ID" << setw(20) << "Name"
             << setw(13) << "Category" << setw(9) << "Price" << "Stock\n";
        cout << "  " << string(58, '-') << "\n";

        vector<MenuItem> sorted = menu;
        sort(sorted.begin(), sorted.end());
        for (auto& m : sorted) m.display();
        cout << "  " << string(58, '=') << "\n";
    }

    MenuItem* findItem(int id) { return findById(menu, id); }

    Order& newOrder(const string& staff) {
        orders.emplace_back(staff);
        return orders.back();
    }

    void confirmOrder(Order& o) {
        for (auto& oi : o.getItems()) {
            auto* m = findItem(oi.itemId);
            if (m) m->reduceStock(oi.qty);
        }
        FileManager::appendOrder(o);
        FileManager::saveMenu(menu);
    }

    void viewAllOrders() const {
        if (orders.empty()) { cout << "  No orders yet.\n"; return; }
        for (auto& o : orders) o.display();
    }

    void viewOrdersByStaff(const string& staff) const {
        bool found = false;
        for (auto& o : orders)
            if (o.getStaff() == staff) { o.display(); found = true; }
        if (!found) cout << "  No orders found.\n";
    }

    bool updateStatus(int id, const string& status) {
        auto* o = findById(orders, id);
        if (!o) return false;
        o->setStatus(status);
        FileManager::saveAllOrders(orders);
        return true;
    }

    Order* findOrder(int id) { return findById(orders, id); }


    void dailyReport(const string& date) const {
        double revenue = 0;
        int    count   = 0;
        map<string, int> freq;

        for (auto& o : orders) {
            if (o.getDate() == date) {
                revenue += o.total();
                count++;
                for (auto& i : o.getItems())
                    freq[i.itemName] += i.qty;
            }
        }

        cout << "\n  " << string(46, '=') << "\n";
        cout << "  DAILY REPORT  -  " << date << "\n";
        cout << "  " << string(46, '-') << "\n";
        cout << "  Total Orders  : " << count << "\n";
        cout << "  Total Revenue : " << fixed << setprecision(2) << revenue << "\n";
        cout << "  " << string(46, '-') << "\n";
        if (freq.empty()) {
            cout << "  No sales on this date.\n";
        } else {
            cout << "  Items Sold:\n";

            vector<pair<string,int>> sorted(freq.begin(), freq.end());
            sort(sorted.begin(), sorted.end(),
                 [](auto& a, auto& b){ return a.second > b.second; });
            for (auto& p : sorted)
                cout << "    " << left << setw(22) << p.first
                     << "x" << p.second << "\n";
        }
        cout << "  " << string(46, '=') << "\n";
    }
};


class Admin : public Person {
private:
    Cafeteria& cafe;

    void doAddItem() {
        string name, cat; double price; int stock;
        cout << "  Name     : "; cin.ignore(); getline(cin, name);
        cout << "  Category : "; getline(cin, cat);
        cout << "  Price   : "; cin >> price;
        cout << "  Stock    : "; cin >> stock;
        cafe.addItem(name, price, cat, stock);
    }

    void doRemoveItem() {
        cafe.viewMenu();
        cout << "  Enter ID to remove: "; int id; cin >> id;
        cout << (cafe.removeItem(id) ? "  Removed.\n" : "  ID not found.\n");
    }

    void doTrackOrder() {
        cout << "  Enter Order ID: "; int id; cin >> id;
        Order* o = cafe.findOrder(id);
        if (!o) { cout << "  Order not found.\n"; return; }
        o->display();
        cout << "  Change status? (1=Yes 0=No): "; int c; cin >> c;
        if (c == 1) {
            cout << "  New status (Pending/Ready/Completed): ";
            string s; cin >> s;
            cafe.updateStatus(id, s);
            cout << "  Status updated.\n";
        }
    }

    void doDailyReport() {
        time_t now = time(nullptr);
        char buf[11];
        strftime(buf, sizeof(buf), "%Y-%m-%d", localtime(&now));
        string date(buf);
        cout << "  Date [" << date << "] (press Enter to use today): ";
        string in; cin.ignore(); getline(cin, in);
        if (!in.empty()) date = in;
        cafe.dailyReport(date);
    }

public:
    Admin(const string& n, const string& u, const string& p, Cafeteria& c)
        : Person(n, u, p), cafe(c) {}
    ~Admin() override {}

    string getRole() const override { return "admin"; }  // Dynamic Polymorphism

    void showMenu() override {
        while (true) {
            cout << "\n Admin Menu \n"
                    "   1. View Menu                      \n"
                    "   2. Add Item                       \n"
                    "   3. Remove Item                    \n"
                    "   4. View All Orders                \n"
                    "   5. Track / Update Order           \n"
                    "   6. Daily Report                   \n"
                    "   0. Logout                         \n"

                    "  Choice: ";
            int ch; cin >> ch;
            try {
                switch (ch) {
                    case 1: cafe.viewMenu();      break;
                    case 2: doAddItem();           break;
                    case 3: doRemoveItem();        break;
                    case 4: cafe.viewAllOrders();  break;
                    case 5: doTrackOrder();        break;
                    case 6: doDailyReport();       break;
                    case 0: cout << "  Logged out.\n"; return;
                    default: cout << "  Invalid choice.\n";
                }
            } catch (exception& e) {
                cout << "  [Error] " << e.what() << "\n";
            }
        }
    }
};


class Staff : public Person {
private:
    Cafeteria& cafe;

    void doPlaceOrder() {
        cafe.viewMenu();
        Order& order = cafe.newOrder(name);
        cout << "  Add items (enter 0 to finish):\n";
        while (true) {
            cout << "  Item ID  : "; int id; cin >> id;
            if (id == 0) break;
            MenuItem* m = cafe.findItem(id);
            if (!m) { cout << "  Item not found.\n"; continue; }
            cout << "  Quantity : "; int qty; cin >> qty;
            if (qty <= 0) { cout << "  Invalid quantity.\n"; continue; }
            if (m->getStock() < qty) {
                cout << "  Only " << m->getStock() << " in stock.\n";
                continue;
            }
            order.addItem({ m->getId(), m->getName(), qty, m->getPrice() });
            cout << "  Added: " << m->getName() << " x" << qty << "\n";
        }
        if (order.getItems().empty()) {
            cout << "  Order cancelled.\n"; return;
        }
        order.display();
        cout << "  Confirm? (1=Yes 0=No): "; int c; cin >> c;
        if (c == 1) {
            cafe.confirmOrder(order);
            cout << "  Order #" << order.getId() << " placed!\n";
        } else {
            cout << "  Order discarded.\n";
        }
    }

public:
    Staff(const string& n, const string& u, const string& p, Cafeteria& c)
        : Person(n, u, p), cafe(c) {}
    ~Staff() override {}

    string getRole() const override { return "staff"; }  // Dynamic Polymorphism

    void showMenu() override {
        while (true) {
            cout << "\n  Staff Menu \n"
                    "   1. View Menu                      \n"
                    "   2. Place Order                    \n"
                    "   3. My Orders                      \n"
                    "   0. Logout                         \n"
                    "  Choice: ";
            int ch; cin >> ch;
            try {
                switch (ch) {
                    case 1: cafe.viewMenu();                   break;
                    case 2: doPlaceOrder();                    break;
                    case 3: cafe.viewOrdersByStaff(name);      break;
                    case 0: cout << "  Logged out.\n"; return;
                    default: cout << "  Invalid choice.\n";
                }
            } catch (exception& e) {
                cout << "  [Error] " << e.what() << "\n";
            }
        }
    }
};

class AuthManager {
public:
    static Person* login(Cafeteria& cafe) {
        cout << "  Username: "; string u; cin >> u;
        cout << "  Password: "; string p; cin >> p;

        auto users = FileManager::loadUsers();
        for (auto& rec : users) {
            if (string(rec.username) == u && string(rec.password) == p) {
                string role(rec.role), nm(rec.name);
                if (role == "admin") return new Admin(nm, u, p, cafe);
                else                 return new Staff(nm, u, p, cafe);
            }
        }
        throw runtime_error("Invalid username or password.");
    }
};

#endif 
