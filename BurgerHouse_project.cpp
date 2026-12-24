#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

// ============ Item (base class) ============
class Item {
protected:
    string name;
    double price;
public:
    Item(string n = "", double p = 0);
    string getName();
    double getPrice();
};

// ============ Ingredient (inherits Item) ============
class Ingredient : public Item {     // price = cost of one unit
private:
    double qty;
public:
    Ingredient(string n = "", double c = 0, double q = 0);
    double getQty();
    void consume(double a);
    void restore(double a);
};

// ============ MenuItem (inherits Item) ============
class MenuItem : public Item {
private:
    vector<Ingredient*> parts;       // aggregation
    vector<double> amounts;
    int sold;
public:
    MenuItem(string n = "", double p = 0);
    void addIngredient(Ingredient* i, double a);
    int getSold();
    double getCost();
    bool canPrepare(int q);
    void prepare(int q);
    void cancel(int q);
    void print(int i);
};

// ============ Invoice ============
class Invoice {
private:
    int id;
    double discountRate, taxRate;
    vector<string> names;
    vector<int> qtys;
    vector<double> prices;
public:
    Invoice(int i = 0);
    void addLine(string n, int q, double p);
    void setQty(int i, int q);
    void removeLine(int i);
    int getId();
    int getLinesCount();
    string getName(int i);
    int getQty(int i);
    double getDiscountRate();
    void setDiscountRate(double r);
    bool isEmpty();
    double subtotal();
    double discount();
    double tax();
    double total();
    void print();
};

// ============ Restaurant ============
class Restaurant {
private:
    string name;
    vector<Ingredient*> stock;       // composition
    vector<MenuItem*> menu;
    vector<Invoice*> orders;
    int nextId, invoices;
    double sales, cost, discounts;

    int findItem(string n);
    int findOrder(int id);
    double invoiceCost(Invoice* inv);
    void addFinancials(Invoice* inv);
    void removeFinancials(Invoice* inv);
public:
    Restaurant(string n);
    ~Restaurant();
    Ingredient* addIngredient(string n, double c, double q);
    MenuItem* addMenuItem(string n, double p);
    void showMenu();
    void showStock();
    void takeOrder();
    void showOrders();
    void viewOrder();
    void cancelOrder();
    void editOrder();
    void report();
};

// ==================== Item ====================
Item::Item(string n, double p) : name(n), price(p) {}
string Item::getName() { return name; }
double Item::getPrice() { return price; }

// ==================== Ingredient ====================
Ingredient::Ingredient(string n, double c, double q) : Item(n, c), qty(q) {}
double Ingredient::getQty() { return qty; }
void Ingredient::consume(double a) { qty -= a; }
void Ingredient::restore(double a) { qty += a; }

// ==================== MenuItem ====================
MenuItem::MenuItem(string n, double p) : Item(n, p), sold(0) {}

void MenuItem::addIngredient(Ingredient* i, double a) {
    parts.push_back(i);
    amounts.push_back(a);
}

int MenuItem::getSold() { return sold; }

double MenuItem::getCost() {
    double c = 0;
    for (int i = 0; i < (int)parts.size(); i++)
        c += parts[i]->getPrice() * amounts[i];
    return c;
}

bool MenuItem::canPrepare(int q) {
    for (int i = 0; i < (int)parts.size(); i++)
        if (parts[i]->getQty() < amounts[i] * q) return false;
    return true;
}

void MenuItem::prepare(int q) {
    for (int i = 0; i < (int)parts.size(); i++)
        parts[i]->consume(amounts[i] * q);
    sold += q;
}

void MenuItem::cancel(int q) {
    for (int i = 0; i < (int)parts.size(); i++)
        parts[i]->restore(amounts[i] * q);
    sold -= q;
}

void MenuItem::print(int i) {
    cout << fixed << setprecision(2)
         << " " << left << setw(4) << i
         << setw(18) << name
         << right << setw(6) << price << " $   " << left;
    for (int k = 0; k < (int)parts.size(); k++) {
        cout << parts[k]->getName();
        if (k < (int)parts.size() - 1) cout << ", ";
    }
    cout << endl;
}

// ==================== Invoice ====================
Invoice::Invoice(int i) : id(i), discountRate(0), taxRate(0.05) {}

void Invoice::addLine(string n, int q, double p) {
    for (int i = 0; i < (int)names.size(); i++)
        if (names[i] == n) { qtys[i] += q; return; }   // same item: just add quantity
    names.push_back(n);
    qtys.push_back(q);
    prices.push_back(p);
}
void Invoice::setQty(int i, int q) { qtys[i] = q; }
void Invoice::removeLine(int i) {
    names.erase(names.begin() + i);
    qtys.erase(qtys.begin() + i);
    prices.erase(prices.begin() + i);
}

int Invoice::getId() { return id; }
int Invoice::getLinesCount() { return names.size(); }
string Invoice::getName(int i) { return names[i]; }
int Invoice::getQty(int i) { return qtys[i]; }
double Invoice::getDiscountRate() { return discountRate; }
void Invoice::setDiscountRate(double r) { discountRate = r; }
bool Invoice::isEmpty() { return names.empty(); }

double Invoice::subtotal() {
    double s = 0;
    for (int i = 0; i < (int)names.size(); i++) s += prices[i] * qtys[i];
    return s;
}
double Invoice::discount() { return subtotal() * discountRate; }
double Invoice::tax() { return (subtotal() - discount()) * taxRate; }
double Invoice::total() { return subtotal() - discount() + tax(); }

void Invoice::print() {
    cout << fixed << setprecision(2);
    cout << "\n" << "==========================================" << endl;
    cout << "              INVOICE #" << id << endl;
    cout << "==========================================" << endl;
    cout << left << setw(18) << " Item" << right << setw(5) << "Qty"
         << setw(9) << "Price" << setw(10) << "Total" << endl;
    cout << "------------------------------------------" << endl;

    for (int i = 0; i < (int)names.size(); i++)
        cout << left << setw(18) << (" " + names[i])
             << right << setw(5) << qtys[i]
             << setw(9) << prices[i]
             << setw(10) << prices[i] * qtys[i] << endl;

    cout << "------------------------------------------" << endl;
    cout << left << setw(32) << " Subtotal:" << right << setw(10) << subtotal() << endl;
    if (discountRate > 0)
        cout << left << setw(32) << " Discount:" << right << setw(10) << -discount() << endl;
    cout << left << setw(32) << " Tax:" << right << setw(10) << tax() << endl;
    cout << "==========================================" << endl;
    cout << left << setw(32) << " TOTAL:" << right << setw(10) << total() << endl;
    cout << "==========================================" << endl;
    cout << "      Thank you for visiting us!" << endl;
}

// ==================== Restaurant ====================
Restaurant::Restaurant(string n)
    : name(n), nextId(1), invoices(0), sales(0), cost(0), discounts(0) {}

Restaurant::~Restaurant() {
    for (int i = 0; i < (int)orders.size(); i++) delete orders[i];
    for (int i = 0; i < (int)menu.size(); i++) delete menu[i];
    for (int i = 0; i < (int)stock.size(); i++) delete stock[i];
    cout << "Restaurant closed. Memory released.\n";
}

// ---------- helpers ----------
int Restaurant::findItem(string n) {
    for (int i = 0; i < (int)menu.size(); i++)
        if (menu[i]->getName() == n) return i;
    return -1;
}
int Restaurant::findOrder(int id) {
    for (int i = 0; i < (int)orders.size(); i++)
        if (orders[i]->getId() == id) return i;
    return -1;
}
double Restaurant::invoiceCost(Invoice* inv) {
    double c = 0;
    for (int i = 0; i < inv->getLinesCount(); i++)
        c += menu[findItem(inv->getName(i))]->getCost() * inv->getQty(i);
    return c;
}
void Restaurant::addFinancials(Invoice* inv) {
    sales += inv->subtotal() - inv->discount();
    discounts += inv->discount();
    cost += invoiceCost(inv);
}
void Restaurant::removeFinancials(Invoice* inv) {
    sales -= inv->subtotal() - inv->discount();
    discounts -= inv->discount();
    cost -= invoiceCost(inv);
}

// ---------- setup ----------
Ingredient* Restaurant::addIngredient(string n, double c, double q) {
    stock.push_back(new Ingredient(n, c, q));
    return stock.back();
}
MenuItem* Restaurant::addMenuItem(string n, double p) {
    menu.push_back(new MenuItem(n, p));
    return menu.back();
}

// ---------- show ----------
void Restaurant::showMenu() {
    cout << "\n" << "=======================================================" << endl;
    cout << "              " << name << " MENU" << endl;
    cout << "=======================================================" << endl;
    cout << " No  Item               Price     Ingredients" << endl;
    cout << "-------------------------------------------------------" << endl;
    for (int i = 0; i < (int)menu.size(); i++) menu[i]->print(i + 1);
    cout << "=======================================================" << endl;
}
void Restaurant::showStock() {
    cout << "\n------- STOCK -------\n";
    for (int i = 0; i < (int)stock.size(); i++)
        cout << left << setw(15) << stock[i]->getName() << stock[i]->getQty() << endl;
}

// ---------- NEW ORDER ----------
void Restaurant::takeOrder() {
    Invoice* inv = new Invoice(nextId);      // number is given by the system
    char more;
    do {
        showMenu();
        int c, q;
        cout << "Item number: "; cin >> c;
        cout << "Quantity: ";    cin >> q;
        if (c < 1 || c > (int)menu.size() || q <= 0)
            cout << "Invalid input.\n";
        else if (!menu[c - 1]->canPrepare(q))
            cout << "Not enough ingredients!\n";
        else {
            menu[c - 1]->prepare(q);
            inv->addLine(menu[c - 1]->getName(), q, menu[c - 1]->getPrice());
        }
        cout << "Add more? (y/n): "; cin >> more;
    } while (more == 'y' || more == 'Y');

    if (inv->isEmpty()) {
        delete inv;
        cout << "Order cancelled.\n";
        return;
    }

    if (inv->subtotal() >= 50) {
        char d;
        cout << "Eligible for 10% discount. Apply? (y/n): "; cin >> d;
        if (d == 'y' || d == 'Y') inv->setDiscountRate(0.10);
    }
    inv->print();
    orders.push_back(inv);                   // order is saved
    nextId++;                                // number is used only when saved
    addFinancials(inv);
    invoices++;
}

// ---------- ORDERS LIST ----------
void Restaurant::showOrders() {
    if (orders.empty()) { cout << "\nNo saved orders.\n"; return; }
    cout << fixed << setprecision(2);
    cout << "\n" << "====================================" << endl;
    cout << " Order No   Items       Total" << endl;
    cout << "------------------------------------" << endl;
    for (int i = 0; i < (int)orders.size(); i++)
        cout << " " << left << setw(10) << orders[i]->getId()
             << setw(8) << orders[i]->getLinesCount()
             << right << setw(12) << orders[i]->total() << endl;
    cout << "====================================" << endl;
}

// ---------- VIEW ONE ORDER ----------
void Restaurant::viewOrder() {
    int id;
    cout << "Order number: "; cin >> id;
    int idx = findOrder(id);
    if (idx == -1) { cout << "Order not found.\n"; return; }
    orders[idx]->print();
}

// ---------- CANCEL ORDER ----------
void Restaurant::cancelOrder() {
    int id;
    cout << "Order number to cancel: "; cin >> id;
    int idx = findOrder(id);
    if (idx == -1) { cout << "Order not found.\n"; return; }
    Invoice* inv = orders[idx];

    removeFinancials(inv);
    for (int i = 0; i < inv->getLinesCount(); i++)
        menu[findItem(inv->getName(i))]->cancel(inv->getQty(i));   // stock comes back
    invoices--;
    delete inv;
    orders.erase(orders.begin() + idx);
    cout << "Order #" << id << " cancelled.\n";
}

// ---------- EDIT ORDER ----------
void Restaurant::editOrder() {
    int id;
    cout << "Order number to edit: "; cin >> id;
    int idx = findOrder(id);
    if (idx == -1) { cout << "Order not found.\n"; return; }
    Invoice* inv = orders[idx];

    removeFinancials(inv);        // take the old order out of today's totals
    int ch;
    do {
        inv->print();
        cout << "\n1.Add item 2.Change quantity 3.Remove item 0.Done\nChoice: ";
        cin >> ch;

        if (ch == 1) {
            showMenu();
            int c, q;
            cout << "Item number: "; cin >> c;
            cout << "Quantity: ";    cin >> q;
            if (c < 1 || c > (int)menu.size() || q <= 0)
                cout << "Invalid input.\n";
            else if (!menu[c - 1]->canPrepare(q))
                cout << "Not enough ingredients!\n";
            else {
                menu[c - 1]->prepare(q);
                inv->addLine(menu[c - 1]->getName(), q, menu[c - 1]->getPrice());
            }
        }
        else if (ch == 2) {
            int n, q;
            cout << "Line number: ";   cin >> n;
            cout << "New quantity: ";  cin >> q;
            if (n < 1 || n > inv->getLinesCount() || q <= 0)
                cout << "Invalid input.\n";
            else {
                MenuItem* m = menu[findItem(inv->getName(n - 1))];
                int diff = q - inv->getQty(n - 1);
                if (diff > 0 && !m->canPrepare(diff))
                    cout << "Not enough ingredients!\n";
                else {
                    if (diff > 0) m->prepare(diff);
                    else if (diff < 0) m->cancel(-diff);
                    inv->setQty(n - 1, q);
                }
            }
        }
        else if (ch == 3) {
            int n;
            cout << "Line number: "; cin >> n;
            if (n < 1 || n > inv->getLinesCount())
                cout << "Invalid input.\n";
            else {
                menu[findItem(inv->getName(n - 1))]->cancel(inv->getQty(n - 1));
                inv->removeLine(n - 1);
            }
        }
    } while (ch != 0 && !inv->isEmpty());

    if (inv->isEmpty()) {         // everything removed = order cancelled
        delete inv;
        orders.erase(orders.begin() + idx);
        invoices--;
        cout << "Order is empty, so it was cancelled.\n";
        return;
    }

    // discount rule is checked again after the changes
    if (inv->subtotal() < 50) inv->setDiscountRate(0);
    else if (inv->getDiscountRate() == 0) {
        char d;
        cout << "Eligible for 10% discount. Apply? (y/n): "; cin >> d;
        if (d == 'y' || d == 'Y') inv->setDiscountRate(0.10);
    }
    addFinancials(inv);           // put the updated order back in the totals
    cout << "Order updated.";
    inv->print();
}

// ---------- DAILY REPORT ----------
void Restaurant::report() {
    cout << fixed << setprecision(2)
         << "\n======= DAILY REPORT =======\n"
         << "Invoices : " << invoices << "\nSales    : " << sales
         << "\nDiscounts: " << discounts << "\nCost     : " << cost
         << "\nProfit   : " << sales - cost << endl;
    MenuItem* best = NULL;
    for (int i = 0; i < (int)menu.size(); i++)
        if (best == NULL || menu[i]->getSold() > best->getSold()) best = menu[i];
    if (best && best->getSold() > 0)
        cout << "Best seller: " << best->getName()
             << " (" << best->getSold() << ")\n";
    cout << "============================\n";
}

// ============ main ============
int main() {
    Restaurant r("Burger House");
    Ingredient* bun = r.addIngredient("Bun", 0.30, 100);
    Ingredient* beef = r.addIngredient("Beef", 1.50, 80);
    Ingredient* chicken = r.addIngredient("Chicken", 1.20, 60);
    Ingredient* cheese = r.addIngredient("Cheese", 0.40, 100);
    Ingredient* lettuce = r.addIngredient("Lettuce", 0.10, 100);
    Ingredient* potato = r.addIngredient("Potato", 0.50, 100);

    MenuItem* b1 = r.addMenuItem("Classic Burger", 6.50);
    b1->addIngredient(bun, 1); b1->addIngredient(beef, 1); b1->addIngredient(lettuce, 1);
    MenuItem* b2 = r.addMenuItem("Cheese Burger", 7.50);
    b2->addIngredient(bun, 1); b2->addIngredient(beef, 1); b2->addIngredient(cheese, 1);
    MenuItem* b3 = r.addMenuItem("Chicken Burger", 7.00);
    b3->addIngredient(bun, 1); b3->addIngredient(chicken, 1); b3->addIngredient(lettuce, 1);
    MenuItem* f = r.addMenuItem("French Fries", 3.00);
    f->addIngredient(potato, 2);

    int ch;
    do {
        cout << "\n1.Menu  2.New order  3.Orders list  4.View order\n"
             << "5.Edit order  6.Cancel order  7.Stock  8.Report  0.Exit\nChoice: ";
        cin >> ch;
        switch (ch) {
            case 1: r.showMenu(); break;
            case 2: r.takeOrder(); break;
            case 3: r.showOrders(); break;
            case 4: r.viewOrder(); break;
            case 5: r.editOrder(); break;
            case 6: r.cancelOrder(); break;
            case 7: r.showStock(); break;
            case 8: r.report(); break;
        }
    } while (ch != 0);
}
