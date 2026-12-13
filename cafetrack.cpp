#include <iostream>
#include <fstream>
#include <cstring>
#include <string>

using namespace std;
// PF Assignment 3//
enum Category {
    DRINK,
    SNACK,
    MEAL,
    DESSERT
};

struct Date {
    int day;
    int month;
    int year;
};

struct MenuItem {
    int code;
    char name[40];
    double price;
    int stock;
    Category category;
    Date dateAdded;
};

const char ADMIN_PASS[] = "cafe123";
const int MAX_TRIES = 3;
const int LOW_STOCK = 5;
const double MIN_FOR_DISCOUNT = 1000.0;
const double DISC_RATE = 0.10;
const double TAX_RATE = 0.05;
const int DAYS = 7;
const int CATS = 4;
const char FILE_NAME[] = "menu.txt";

int getInt(const char msg[]);
double getDouble(const char msg[]);
void getLineText(const char msg[], char buf[], int size);
void getStrLine(const char msg[], string& out);

bool doLogin(int& role);
void adminLoop(MenuItem*& menu, int& count, int& cap, double sales[][CATS]);
void waiterLoop(MenuItem* menu, int count, double sales[][CATS]);

int countAdded(int add = 0);
MenuItem* expandMenu(MenuItem* oldMenu, int& cap, int count);
void addItem(MenuItem*& menu, int& count, int& cap);
void updateItem(MenuItem* menu, int count);
void showMenu(const MenuItem* menu, int count);

int searchCode(const MenuItem* menu, int count, int code, int i = 0);
void makeOrder(MenuItem* menu, int count, double sales[][CATS]);
void printReceipt(string cust, string lines, double sub, double disc, double tax, double tot);
double calcBill(double sub, double& disc, double& tax);
double calcBill(double sub);

void loadFile(MenuItem*& menu, int& count, int& cap);
void saveFile(const MenuItem* menu, int count);

void reportsMenu(const MenuItem* menu, int count, const double sales[][CATS]);
void showSortedPrice(const MenuItem* menu, int count);
void showLowStock(const MenuItem* menu, int count, int limit = LOW_STOCK);
void showSalesTable(const double sales[][CATS]);
string catName(Category c);

int main() {
    int cap = 2;
    int count = 0;
    MenuItem* menu = new MenuItem[cap];
    double sales[DAYS][CATS] = {0};

    loadFile(menu, count, cap);

    int role = 0;
    while (doLogin(role)) {
        if (role == 1) {
            adminLoop(menu, count, cap, sales);
        } else if (role == 2) {
            waiterLoop(menu, count, sales);
        }
    }

    saveFile(menu, count);
    delete[] menu;
    return 0;
}

int getInt(const char msg[]) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x) {
            cin.ignore(1000, '\n');
            return x;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Wrong input." << endl;
    }
}

double getDouble(const char msg[]) {
    double x;
    while (true) {
        cout << msg;
        if (cin >> x) {
            cin.ignore(1000, '\n');
            return x;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Wrong input." << endl;
    }
}

void getLineText(const char msg[], char buf[], int size) {
    while (true) {
        cout << msg;
        cin.getline(buf, size);
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        if (strlen(buf) > 0) {
            return;
        }
        cout << "Empty input." << endl;
    }
}

void getStrLine(const char msg[], string& out) {
    while (true) {
        cout << msg;
        getline(cin, out);
        if (out.length() > 0) {
            return;
        }
        cout << "Empty input." << endl;
    }
}

bool doLogin(int& role) {
    while (true) {
        cout << endl << "1. Admin" << endl << "2. Waiter" << endl << "0. Exit" << endl;
        int ch = getInt("Choice: ");
        if (ch == 0) {
            return false;
        } else if (ch == 2) {
            role = 2;
            return true;
        } else if (ch == 1) {
            int tries = 0;
            char pass[40];
            while (tries < MAX_TRIES) {
                getLineText("Password: ", pass, 40);
                if (strcmp(pass, ADMIN_PASS) == 0) {
                    role = 1;
                    return true;
                }
                tries++;
                cout << "Wrong password." << endl;
            }
            cout << "Back to start." << endl;
        } else {
            cout << "Invalid choice." << endl;
        }
    }
}

void adminLoop(MenuItem*& menu, int& count, int& cap, double sales[][CATS]) {
    int ch = 0;
    do {
        cout << endl << "--- Admin ---" << endl;
        cout << "1. Add item" << endl << "2. Update price/stock" << endl << "3. View menu" << endl << "4. Reports" << endl << "5. Logout" << endl;
        ch = getInt("Choice: ");
        switch (ch) {
            case 1:
                addItem(menu, count, cap);
                break;
            case 2:
                updateItem(menu, count);
                break;
            case 3:
                showMenu(menu, count);
                break;
            case 4:
                reportsMenu(menu, count, sales);
                break;
            case 5:
                break;
            default:
                cout << "Invalid choice." << endl;
        }
    } while (ch != 5);
}

void waiterLoop(MenuItem* menu, int count, double sales[][CATS]) {
    int ch = 0;
    do {
        cout << endl << "--- Waiter ---" << endl;
        cout << "1. View menu" << endl << "2. Take order" << endl << "3. Logout" << endl;
        ch = getInt("Choice: ");
        switch (ch) {
            case 1:
                showMenu(menu, count);
                break;
            case 2:
                makeOrder(menu, count, sales);
                break;
            case 3:
                break;
            default:
                cout << "Invalid choice." << endl;
        }
    } while (ch != 3);
}

int countAdded(int add) {
    static int total = 0;
    if (add > 0) {
        total += add;
    }
    return total;
}

MenuItem* expandMenu(MenuItem* oldMenu, int& cap, int count) {
    int newCap = cap * 2;
    MenuItem* newMenu = new MenuItem[newCap];
    for (int i = 0; i < count; i++) {
        *(newMenu + i) = *(oldMenu + i);
    }
    delete[] oldMenu;
    cap = newCap;
    return newMenu;
}

void addItem(MenuItem*& menu, int& count, int& cap) {
    if (count == cap) {
        menu = expandMenu(menu, cap, count);
    }

    MenuItem item;
    while (true) {
        int c = getInt("Code: ");
        if (c > 0 && searchCode(menu, count, c) == -1) {
            item.code = c;
            break;
        }
        cout << "Bad or duplicate code.\n";
    }

    getLineText("Name: ", item.name, 40);

    while (true) {
        item.price = getDouble("Price: ");
        if (item.price > 0) break;
        cout << "Price must be positive.\n";
    }

    while (true) {
        item.stock = getInt("Stock: ");
        if (item.stock >= 0) break;
        cout << "Stock cannot be negative.\n";
    }

    while (true) {
        int cat = getInt("Category (0=Drink, 1=Snack, 2=Meal, 3=Dessert): ");
        if (cat >= 0 && cat <= 3) {
            if (cat == 0) item.category = DRINK;
            else if (cat == 1) item.category = SNACK;
            else if (cat == 2) item.category = MEAL;
            else item.category = DESSERT;
            break;
        }
        cout << "Invalid category.\n";
    }

    while (true) {
        item.dateAdded.day = getInt("Day (1-31): ");
        item.dateAdded.month = getInt("Month (1-12): ");
        item.dateAdded.year = getInt("Year: ");
        if (item.dateAdded.day >= 1 && item.dateAdded.day <= 31 &&
            item.dateAdded.month >= 1 && item.dateAdded.month <= 12 &&
            item.dateAdded.year >= 2000) {
            break;
        }
        cout << "Invalid date.\n";
    }

    *(menu + count) = item;
    count++;
    countAdded(1);
    cout << "Added.\n";
}

void updateItem(MenuItem* menu, int count) {
    if (count == 0) {
        cout << "Menu empty.\n";
        return;
    }
    int code = getInt("Item code: ");
    int idx = searchCode(menu, count, code);
    if (idx == -1) {
        cout << "Not found.\n";
        return;
    }

    int ch = getInt("1. Price  2. Stock: ");
    if (ch == 1) {
        while (true) {
            double p = getDouble("New price: ");
            if (p > 0) {
                (menu + idx)->price = p;
                cout << "Updated.\n";
                break;
            }
            cout << "Invalid price.\n";
        }
    } else if (ch == 2) {
        while (true) {
            int s = getInt("New stock: ");
            if (s >= 0) {
                (menu + idx)->stock = s;
                cout << "Updated.\n";
                break;
            }
            cout << "Invalid stock.\n";
        }
    } else {
        cout << "Invalid choice.\n";
    }
}

void showMenu(const MenuItem* menu, int count) {
    cout << "\n--- Menu (Added so far: " << countAdded(0) << ") ---\n";
    if (count == 0) {
        cout << "No items.\n";
        return;
    }
    for (int i = 0; i < count; i++) {
        const MenuItem* p = menu + i;
        cout << p->code << " | " << p->name << " | " << p->price
             << " | Stock: " << p->stock << " | " << catName(p->category)
             << " | " << p->dateAdded.day << "/" << p->dateAdded.month << "/" << p->dateAdded.year << "\n";
    }
}

int searchCode(const MenuItem* menu, int count, int code, int i) {
    if (i >= count) {
        return -1;
    }
    if ((menu + i)->code == code) {
        return i;
    }
    return searchCode(menu, count, code, i + 1);
}

double calcBill(double sub, double& disc, double& tax) {
    disc = (sub >= MIN_FOR_DISCOUNT) ? sub * DISC_RATE : 0.0;
    double afterDisc = sub - disc;
    tax = afterDisc * TAX_RATE;
    return afterDisc + tax;
}

double calcBill(double sub) {
    double d = 0.0;
    double t = 0.0;
    return calcBill(sub, d, t);
}

void printReceipt(string cust, string lines, double sub, double disc, double tax, double tot) {
    string info = "Customer: " + cust + "\n";
    cout << "\n--- Receipt ---\n";
    cout << info << lines;
    cout << "Subtotal: " << sub << "\n";
    cout << "Discount: " << disc << "\n";
    cout << "Tax: " << tax << "\n";
    cout << "Total: " << tot << "\n";
}

void makeOrder(MenuItem* menu, int count, double sales[][CATS]) {
    if (count == 0) {
        cout << "Menu empty.\n";
        return;
    }

    int day;
    while (true) {
        day = getInt("Day (0=Mon..6=Sun): ");
        if (day >= 0 && day < DAYS) break;
        cout << "Invalid day.\n";
    }

    string cust;
    getStrLine("Customer name: ", cust);

    string lines = "";
    double sub = 0.0;
    bool any = false;

    while (true) {
        int code = getInt("Item code (-1 to stop): ");
        if (code == -1) break;

        int idx = searchCode(menu, count, code);
        if (idx == -1) {
            cout << "Wrong code.\n";
            continue;
        }

        MenuItem* item = menu + idx;
        if (item->stock <= 0) {
            cout << "Out of stock.\n";
            continue;
        }

        int qty = getInt("Quantity: ");
        if (qty <= 0 || qty > item->stock) {
            cout << "Invalid or excess quantity.\n";
            continue;
        }

        item->stock -= qty;
        double cost = item->price * qty;
        sub += cost;
        sales[day][item->category] += cost;
        any = true;

        lines += string(item->name) + " x" + to_string(qty) + " = " + to_string(cost) + "\n";
    }

    if (!any) {
        cout << "No items ordered.\n";
        return;
    }

    double disc = 0.0;
    double tax = 0.0;
    double tot = calcBill(sub, disc, tax);
    printReceipt(cust, lines, sub, disc, tax, tot);
}

void loadFile(MenuItem*& menu, int& count, int& cap) {
    ifstream fin(FILE_NAME);
    if (!fin.is_open()) {
        cout << "No save file found.\n";
        return;
    }

    int n = 0;
    if (!(fin >> n) || n < 0) {
        cout << "File damaged.\n";
        fin.close();
        return;
    }
    fin.ignore(1000, '\n');

    for (int i = 0; i < n; i++) {
        MenuItem temp;
        int cat = 0;
        if (!(fin >> temp.code)) break;
        fin.ignore(1000, '\n');
        fin.getline(temp.name, 40);
        if (!(fin >> temp.price >> temp.stock >> cat
              >> temp.dateAdded.day >> temp.dateAdded.month >> temp.dateAdded.year)) {
            break;
        }
        fin.ignore(1000, '\n');

        if (temp.code <= 0 || temp.price <= 0 || temp.stock < 0 || cat < 0 || cat > 3) {
            continue;
        }
        if (searchCode(menu, count, temp.code) != -1) {
            continue;
        }

        if (count == cap) {
            menu = expandMenu(menu, cap, count);
        }

        if (cat == 0) temp.category = DRINK;
        else if (cat == 1) temp.category = SNACK;
        else if (cat == 2) temp.category = MEAL;
        else temp.category = DESSERT;

        *(menu + count) = temp;
        count++;
        countAdded(1);
    }

    fin.close();
}

void saveFile(const MenuItem* menu, int count) {
    ofstream fout(FILE_NAME);
    if (!fout.is_open()) {
        cout << "Could not save file.\n";
        return;
    }

    fout << count << "\n";
    for (int i = 0; i < count; i++) {
        const MenuItem* p = menu + i;
        int c = 0;
        if (p->category == SNACK) c = 1;
        else if (p->category == MEAL) c = 2;
        else if (p->category == DESSERT) c = 3;

        fout << p->code << "\n"
             << p->name << "\n"
             << p->price << " " << p->stock << " " << c << " "
             << p->dateAdded.day << " " << p->dateAdded.month << " " << p->dateAdded.year << "\n";
    }
    fout.close();
}

void reportsMenu(const MenuItem* menu, int count, const double sales[][CATS]) {
    int ch = 0;
    do {
        cout << "\n--- Reports ---\n";
        cout << "1. Sorted by price\n2. Low stock\n3. Weekly sales\n4. Back\n";
        ch = getInt("Choice: ");
        if (ch == 1) {
            showSortedPrice(menu, count);
        } else if (ch == 2) {
            showLowStock(menu, count);
        } else if (ch == 3) {
            showSalesTable(sales);
        } else if (ch != 4) {
            cout << "Invalid choice.\n";
        }
    } while (ch != 4);
}

void showSortedPrice(const MenuItem* menu, int count) {
    if (count == 0) {
        cout << "Menu empty.\n";
        return;
    }
    MenuItem* copyArr = new MenuItem[count];
    for (int i = 0; i < count; i++) {
        *(copyArr + i) = *(menu + i);
    }
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if ((copyArr + j)->price > (copyArr + j + 1)->price) {
                MenuItem t = *(copyArr + j);
                *(copyArr + j) = *(copyArr + j + 1);
                *(copyArr + j + 1) = t;
            }
        }
    }
    showMenu(copyArr, count);
    delete[] copyArr;
}

void showLowStock(const MenuItem* menu, int count, int limit) {
    cout << "\n--- Low Stock (<= " << limit << ") ---\n";
    bool found = false;
    for (int i = 0; i < count; i++) {
        const MenuItem* p = menu + i;
        if (p->stock <= limit) {
            cout << p->code << " | " << p->name << " | Stock: " << p->stock << "\n";
            found = true;
        }
    }
    if (!found) {
        cout << "None.\n";
    }
}

void showSalesTable(const double sales[][CATS]) {
    const char days[DAYS][10] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    cout << "\n--- Weekly Sales (Drink  Snack  Meal  Dessert) ---\n";
    for (int i = 0; i < DAYS; i++) {
        cout << days[i] << ": ";
        for (int j = 0; j < CATS; j++) {
            cout << sales[i][j] << "  ";
        }
        cout << "\n";
    }
}

string catName(Category c) {
    if (c == DRINK) return "Drink";
    if (c == SNACK) return "Snack";
    if (c == MEAL) return "Meal";
    return "Dessert";
}
