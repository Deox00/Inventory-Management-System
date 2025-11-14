#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

// ==================== CLASS: Product ====================
class Product {
private:
    int id;
    string name;
    double price;
    int quantity;

public:
    Product() : id(0), name(""), price(0.0), quantity(0) {}

    void inputProduct() {
        cout << "\nEnter Product ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter Product Name: ";
        getline(cin, name);
        cout << "Enter Product Price: ";
        cin >> price;
        cout << "Enter Quantity: ";
        cin >> quantity;
    }

    void displayProduct() const {
        cout << left << setw(10) << id
             << setw(25) << name
             << setw(10) << price
             << setw(10) << quantity << endl;
    }

    // Getters and Setters
    int getId() const { return id; }
    string getName() const { return name; }
    double getPrice() const { return price; }
    int getQuantity() const { return quantity; }

    void setPrice(double p) { price = p; }
    void setQuantity(int q) { quantity = q; }

    // For file I/O
    string toFileString() const {
        return to_string(id) + "," + name + "," + to_string(price) + "," + to_string(quantity);
    }

    void fromFileString(const string &line) {
        size_t pos = 0, prev = 0;
        int field = 0;
        while ((pos = line.find(',', prev)) != string::npos) {
            string val = line.substr(prev, pos - prev);
            switch (field) {
                case 0: id = stoi(val); break;
                case 1: name = val; break;
                case 2: price = stod(val); break;
            }
            prev = pos + 1;
            field++;
        }
        quantity = stoi(line.substr(prev));
    }
};

// ==================== CLASS: Inventory ====================
class Inventory {
private:
    vector<Product> products;

public:
    void addProduct() {
        Product p;
        p.inputProduct();
        products.push_back(p);
        cout << "\nProduct added successfully!\n";
    }

    void updateProduct() {
        int id;
        cout << "\nEnter Product ID to update: ";
        cin >> id;
        for (auto &p : products) {
            if (p.getId() == id) {
                double price;
                int quantity;
                cout << "Enter new price: ";
                cin >> price;
                cout << "Enter new quantity: ";
                cin >> quantity;
                p.setPrice(price);
                p.setQuantity(quantity);
                cout << "Product updated successfully!\n";
                return;
            }
        }
        cout << "Product not found.\n";
    }

    void deleteProduct() {
        int id;
        cout << "\nEnter Product ID to delete: ";
        cin >> id;
        for (auto it = products.begin(); it != products.end(); ++it) {
            if (it->getId() == id) {
                products.erase(it);
                cout << "Product deleted successfully!\n";
                return;
            }
        }
        cout << "Product not found.\n";
    }

    void searchProduct() const {
        int id;
        cout << "\nEnter Product ID to search: ";
        cin >> id;
        for (const auto &p : products) {
            if (p.getId() == id) {
                cout << "\nProduct Found:\n";
                cout << left << setw(10) << "ID"
                     << setw(25) << "Name"
                     << setw(10) << "Price"
                     << setw(10) << "Qty" << endl;
                p.displayProduct();
                return;
            }
        }
        cout << "Product not found.\n";
    }

    void displayAll() const {
        if (products.empty()) {
            cout << "\nNo products available.\n";
            return;
        }
        cout << "\n=== Product List ===\n";
        cout << left << setw(10) << "ID"
             << setw(25) << "Name"
             << setw(10) << "Price"
             << setw(10) << "Qty" << endl;
        cout << "-----------------------------------------------\n";
        for (const auto &p : products)
            p.displayProduct();
    }

    void saveToFile() const {
        ofstream fout("inventory.txt");
        for (const auto &p : products)
            fout << p.toFileString() << endl;
        fout.close();
    }

    void loadFromFile() {
        ifstream fin("inventory.txt");
        if (!fin)
            return;
        string line;
        while (getline(fin, line)) {
            if (!line.empty()) {
                Product p;
                p.fromFileString(line);
                products.push_back(p);
            }
        }
        fin.close();
    }
};

// ==================== CLASS: User / Admin ====================
class User {
public:
    virtual bool login() {
        cout << "Basic user login (no authentication).\n";
        return true;
    }
    virtual ~User() {}
};

class Admin : public User {
public:
    bool login() override {
        string password;
        cout << "Enter admin password: ";
        cin >> password;
        return password == "admin123";
    }
};

// ==================== MAIN FUNCTION ====================
int main() {
    Admin admin;
    Inventory inv;
    inv.loadFromFile();

    if (!admin.login()) {
        cout << "\nAccess Denied.\n";
        return 0;
    }

    int choice;
    do {
        cout << "\n========== Inventory Management System ==========\n";
        cout << "1. Add Product\n";
        cout << "2. Update Product\n";
        cout << "3. Delete Product\n";
        cout << "4. Search Product\n";
        cout << "5. Display All Products\n";
        cout << "6. Save and Exit\n";
        cout << "===============================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: inv.addProduct(); break;
            case 2: inv.updateProduct(); break;
            case 3: inv.deleteProduct(); break;
            case 4: inv.searchProduct(); break;
            case 5: inv.displayAll(); break;
            case 6:
                inv.saveToFile();
                cout << "Data saved. Exiting...\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 6);

    return 0;
}
