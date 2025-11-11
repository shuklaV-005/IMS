#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip> // For output formatting

using namespace std;

// Class Definition for a single Product
class Product {
public:
    int id;
    string name;
    int quantity;
    float price;

    // Default constructor
    Product() : id(0), quantity(0), price(0.0f) {}

    // Function to get product details from the user
    void input() {
        cout << "\nEnter Product ID: ";
        cin >> id;
        cin.ignore(); // Clear buffer for getline
        cout << "Enter Product Name: ";
        getline(cin, name);
        cout << "Enter Quantity: ";
        cin >> quantity;
        cout << "Enter Price ($): ";
        cin >> price;
    }

    // Function to display product details
    void display() const {
        cout << left << setw(10) << id
             << left << setw(25) << name
             << left << setw(15) << quantity
             << "$" << fixed << setprecision(2) << price << endl;
    }
    
    // Function to write data to file in CSV-like format
    void save(ofstream& file) const {
        file << id << "," << name << "," << quantity << "," << price << "\n";
    }

    // Function to read data from file
    bool load(ifstream& file) {
        // Read ID
        if (!(file >> id)) return false;
        
        // Read Name, Quantity, Price (handle comma-separated values)
        string line;
        getline(file, line, ','); // Read and discard the comma after ID
        
        // Find the next two commas to extract Name, Quantity, and Price
        size_t pos1 = line.find(',');
        size_t pos2 = line.find(',', pos1 + 1);

        if (pos1 == string::npos || pos2 == string::npos) return false;

        name = line.substr(0, pos1);
        try {
            quantity = stoi(line.substr(pos1 + 1, pos2 - pos1 - 1));
            price = stof(line.substr(pos2 + 1));
        } catch (...) {
            return false; // Handle conversion errors
        }

        return true;
    }
};

// Global function to save the entire inventory vector to file
void saveToFile(const vector<Product>& products) {
    ofstream file("inventory_records.txt");
    if (file.is_open()) {
        for (const auto& p : products) {
            p.save(file);
        }
        file.close();
    } else {
        cout << "Error: Could not open file for saving!\n";
    }
}

// Global function to load the inventory vector from file
vector<Product> loadFromFile() {
    vector<Product> products;
    ifstream file("inventory_records.txt");
    if (file.is_open()) {
        Product p;
        while (p.load(file)) {
            products.push_back(p);
            p = Product(); // Reset product for next loop iteration
        }
        file.close();
    }
    return products;
}

// Function to find a product's index by ID
int findProductIndex(const vector<Product>& products, int id) {
    for (size_t i = 0; i < products.size(); ++i) {
        if (products[i].id == id) {
            return i;
        }
    }
    return -1; // Not Found
}

// Main menu and operation logic
int main() {
    // Load existing data on startup
    vector<Product> inventory = loadFromFile(); 
    int choice;

    do {
        cout << "\n\n--- Inventory Management System ---\n";
        cout << "1. Add New Product\n";
        cout << "2. View All Inventory\n";
        cout << "3. Search Product by ID\n";
        cout << "4. Update Stock Quantity\n";
        cout << "5. Exit and Save\n";
        cout << "-----------------------------------\n";
        cout << "Enter your choice: ";
        
        if (!(cin >> choice)) { // Handle invalid input (non-integer)
            cin.clear();
            cin.ignore(10000, '\n');
            choice = 0; // Force invalid choice
        }

        switch (choice) {
            case 1: { // Add Product
                Product p;
                p.input();
                inventory.push_back(p);
                cout << "\n product added successfully.";
                break;
            }
            case 2: { // View All
                if (inventory.empty()) {
                    cout << "\nInventory is empty. Add some products first!";
                    break;
                }
                cout << "\n--- Current Inventory ---\n";
                cout << left << setw(10) << "ID"
                     << left << setw(25) << "Name"
                     << left << setw(15) << "Quantity"
                     << "Price\n";
                cout << string(60, '-') << endl;
                for (const auto& p : inventory) {
                    p.display();
                }
                break;
            }
            case 3: { // Search by ID
                int id_search;
                cout << "\nEnter Product ID to search: ";
                cin >> id_search;
                int index = findProductIndex(inventory, id_search);
                if (index != -1) {
                    cout << "\n--- Product Found ---\n";
                    inventory[index].display();
                } else {
                    cout << "\n roduct with ID " << id_search << " not found.";
                }
                break;
            }
            case 4: { // Update Stock Quantity
                int id_update, new_stock;
                cout << "\nEnter Product ID to update: ";
                cin >> id_update;
                int index = findProductIndex(inventory, id_update);
                if (index != -1) {
                    cout << "Current Quantity for " << inventory[index].name << ": " << inventory[index].quantity << endl;
                    cout << "Enter new Quantity: ";
                    cin >> new_stock;
                    
                    if (new_stock >= 0) {
                        inventory[index].quantity = new_stock;
                        cout << "\n Stock updated successfully. New quantity: " << new_stock;
                    } else {
                        cout << "\n Quantity cannot be negative.";
                    }
                } else {
                    cout << "\n Product with ID " << id_update << " not found.";
                }
                break;
            }
            case 5: { // Exit
                cout << "\nSaving data to file before exiting...";
                saveToFile(inventory);
                cout << "\nData saved. Thank you for using the IMS!";
                break;
            }
            default: {
                cout << "\nInvalid choice. Please try again (1-5).";
            }
        }
    } while (choice != 5);

    return 0;
}