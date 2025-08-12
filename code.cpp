#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Product {
    int id;
    string name;
    float price;
    int quantity;
};

struct Store {
    string name;
    string username;
    string password;
    Product products[100];
    int productCount;
};

struct CartItem {
    int storeIndex;
    int productIndex;
    int quantity;
};

Store stores[50];
int storeCount = 5;
CartItem customerCart[100];
int cartCount = 0;
int currentStoreIndex = -1;
int loginStatus = 0;
int userType = 0;

const string STORES_FILE = "stores_data.txt";
const string CART_FILE = "cart_data.txt";

void saveStoresData() {
    ofstream outFile(STORES_FILE.c_str());
    
    if (outFile.is_open()) {
        outFile << storeCount << endl;
        
        for (int i = 0; i < storeCount; i++) {
            outFile << stores[i].name << endl;
            outFile << stores[i].username << endl;
            outFile << stores[i].password << endl;
            outFile << stores[i].productCount << endl;
            
            for (int j = 0; j < stores[i].productCount; j++) {
                outFile << stores[i].products[j].id << endl;
                outFile << stores[i].products[j].name << endl;
                outFile << stores[i].products[j].price << endl;
                outFile << stores[i].products[j].quantity << endl;
            }
        }
        outFile.close();
    }
}

void initializeDefaultStores() {
    stores[0].name = "Fashion Haven";
    stores[0].username = "admin";
    stores[0].password = "admin123";
    stores[0].productCount = 7;
    stores[0].products[0] = {1, "Cotton T-Shirt", 1499.0, 50};
    stores[0].products[1] = {2, "Designer Jeans", 3999.0, 30};
    stores[0].products[2] = {3, "Sports Shoes", 5999.0, 20};
    stores[0].products[3] = {4, "Winter Jacket", 7999.0, 15};
    stores[0].products[4] = {5, "Formal Shirt", 2499.0, 40};
    stores[0].products[5] = {6, "Casual Shorts", 1999.0, 35};
    stores[0].products[6] = {7, "Woolen Sweater", 3499.0, 25};

    stores[1].name = "Auto Parts Hub";
    stores[1].username = "autoadmin";
    stores[1].password = "autopass";
    stores[1].productCount = 7;
    stores[1].products[0] = {101, "Car Battery", 12999.0, 20};
    stores[1].products[1] = {102, "Engine Oil", 2499.0, 100};
    stores[1].products[2] = {103, "Brake Pads", 3499.0, 50};
    stores[1].products[3] = {104, "Air Filter", 999.0, 75};
    stores[1].products[4] = {105, "Spark Plugs", 1499.0, 60};
    stores[1].products[5] = {106, "Headlight Bulbs", 799.0, 80};
    stores[1].products[6] = {107, "Windshield Wipers", 1299.0, 45};

    stores[2].name = "Fragrance World";
    stores[2].username = "perfumeadmin";
    stores[2].password = "perfumepass";
    stores[2].productCount = 7;
    stores[2].products[0] = {201, "Eau de Parfum", 7999.0, 30};
    stores[2].products[1] = {202, "Cologne Spray", 4999.0, 40};
    stores[2].products[2] = {203, "Attar", 2999.0, 50};
    stores[2].products[3] = {204, "Body Mist", 1999.0, 60};
    stores[2].products[4] = {205, "Roll-on Perfume", 1499.0, 70};
    stores[2].products[5] = {206, "Scented Candles", 999.0, 80};
    stores[2].products[6] = {207, "Perfume Gift Set", 10999.0, 20};

    stores[3].name = "Tech Gear";
    stores[3].username = "techadmin";
    stores[3].password = "techpass";
    stores[3].productCount = 7;
    stores[3].products[0] = {301, "Mechanical Keyboard", 8999.0, 25};
    stores[3].products[1] = {302, "Gaming Mouse", 4999.0, 35};
    stores[3].products[2] = {303, "Wireless Headphones", 6999.0, 30};
    stores[3].products[3] = {304, "Monitor Stand", 2999.0, 40};
    stores[3].products[4] = {305, "USB Hub", 1499.0, 50};
    stores[3].products[5] = {306, "Laptop Cooling Pad", 2499.0, 45};
    stores[3].products[6] = {307, "Webcam", 3999.0, 35};

    stores[4].name = "Kitchen Essentials";
    stores[4].username = "kitchenadmin";
    stores[4].password = "kitchenpass";
    stores[4].productCount = 7;
    stores[4].products[0] = {401, "Non-Stick Pan Set", 5999.0, 20};
    stores[4].products[1] = {402, "Knife Set", 4499.0, 25};
    stores[4].products[2] = {403, "Food Containers", 1999.0, 50};
    stores[4].products[3] = {404, "Blender", 3499.0, 30};
    stores[4].products[4] = {405, "Cutting Board", 999.0, 40};
    stores[4].products[5] = {406, "Measuring Cups", 799.0, 60};
    stores[4].products[6] = {407, "Spatula Set", 1299.0, 45};

    saveStoresData();
}

int isUsernameTaken(string username) {
    for (int i = 0; i < storeCount; i++) {
        if (stores[i].username == username) {
            return 1;
        }
    }
    return 0;
}

int isProductIdTaken(int storeIndex, int productId) {
    for (int i = 0; i < stores[storeIndex].productCount; i++) {
        if (stores[storeIndex].products[i].id == productId) {
            return 1;
        }
    }
    return 0;
}

void loadStoresData() {
    ifstream inFile(STORES_FILE.c_str());
    
    if (inFile.is_open()) {
        inFile >> storeCount;
        inFile.ignore();
        
        for (int i = 0; i < storeCount; i++) {
            getline(inFile, stores[i].name);
            getline(inFile, stores[i].username);
            getline(inFile, stores[i].password);
            inFile >> stores[i].productCount;
            inFile.ignore();
            
            for (int j = 0; j < stores[i].productCount; j++) {
                inFile >> stores[i].products[j].id;
                inFile.ignore();
                getline(inFile, stores[i].products[j].name);
                inFile >> stores[i].products[j].price;
                inFile >> stores[i].products[j].quantity;
                inFile.ignore();
            }
        }
        inFile.close();
    } else {
        initializeDefaultStores();
    }
}

void deleteStore() {
    string username, password;
    cout << "Enter Store Username: ";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;

    for (int i = 0; i < storeCount; i++) {
        if (stores[i].username == username && stores[i].password == password) {
            for (int j = i; j < storeCount - 1; j++) {
                stores[j] = stores[j + 1];
            }
            storeCount--;
            saveStoresData();
            cout << "Store deleted successfully!\n";
            return;
        }
    }
    cout << "Invalid credentials or store not found!\n";
}

void addProduct() {
    if (currentStoreIndex == -1) return;
    
    Product newProduct;
    
    while (1) {
        cout << "Enter Product ID: ";
        cin >> newProduct.id;
        
        if (isProductIdTaken(currentStoreIndex, newProduct.id)) {
            cout << "Product ID already exists in this store! Try another.\n";
        } else {
            break;
        }
    }
    
    cout << "Enter Product Name: ";
    cin.ignore();
    getline(cin, newProduct.name);
    
    cout << "Enter Price (PKR): ";
    cin >> newProduct.price;
    
    cout << "Enter Quantity: ";
    cin >> newProduct.quantity;
    
    stores[currentStoreIndex].products[stores[currentStoreIndex].productCount] = newProduct;
    stores[currentStoreIndex].productCount++;
    
    saveStoresData();
    cout << "Product added successfully!\n";
}

void viewProducts(int storeIndex) {
    if (storeIndex == -1 || stores[storeIndex].productCount == 0) {
        cout << "No products available!\n";
        return;
    }
    cout << "\n=== PRODUCTS IN " << stores[storeIndex].name << " ===\n";
    for (int i = 0; i < stores[storeIndex].productCount; i++) {
        cout << "ID: " << stores[storeIndex].products[i].id << endl;
        cout << "Name: " << stores[storeIndex].products[i].name << endl;
        cout << "Price: PKR " << stores[storeIndex].products[i].price << endl;
        cout << "Quantity: " << stores[storeIndex].products[i].quantity << endl;
        cout << "-----------------\n";
    }
}

void createStore() {
    Store newStore;
    
    cout << "Enter Store Name: ";
    cin.ignore();
    getline(cin, newStore.name);
    
    while (1) {
        cout << "Create Username: ";
        cin >> newStore.username;
        
        if (newStore.username.empty()) {
            cout << "Username cannot be empty!\n";
            continue;
        }
        
        if (isUsernameTaken(newStore.username)) {
            cout << "Username already taken! Try another.\n";
        } else {
            break;
        }
    }

    while (1) {
        cout << "Create Password: ";
        cin >> newStore.password;
        
        if (newStore.password.empty()) {
            cout << "Password cannot be empty!\n";
        } else {
            break;
        }
    }

    newStore.productCount = 0;
    stores[storeCount] = newStore;
    currentStoreIndex = storeCount;
    storeCount++;
    loginStatus = 1;
    
    saveStoresData();
    cout << "\nStore created successfully! You are now logged in.\n";
}

void storeLogin() {
    string username, password;
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    for (int i = 0; i < storeCount; i++) {
        if (stores[i].username == username && stores[i].password == password) {
            cout << "Login successful!\n";
            currentStoreIndex = i;
            loginStatus = 1;
            return;
        }
    }
    cout << "Invalid credentials!\n";
}

void viewAllStores() {
    if (storeCount == 0) {
        cout << "No stores available!\n";
        return;
    }
    cout << "\n=== AVAILABLE STORES ===\n";
    for (int i = 0; i < storeCount; i++) {
        cout << i+1 << ". " << stores[i].name << endl;
    }
}

void viewCart() {
    if (cartCount == 0) {
        cout << "Your cart is empty!\n";
        return;
    }

    float total = 0;
    cout << "\n=== YOUR CART ===\n";
    for (int i = 0; i < cartCount; i++) {
        int sIndex = customerCart[i].storeIndex;
        int pIndex = customerCart[i].productIndex;
        int qty = customerCart[i].quantity;
        
        cout << "Store: " << stores[sIndex].name << endl;
        cout << "Product: " << stores[sIndex].products[pIndex].name << endl;
        cout << "Price: PKR " << stores[sIndex].products[pIndex].price << " x " << qty << endl;
        cout << "Subtotal: PKR " << (stores[sIndex].products[pIndex].price * qty) << endl;
        total += (stores[sIndex].products[pIndex].price * qty);
        cout << "-----------------\n";
    }
    cout << "TOTAL: PKR " << total << endl;
}

void processCheckout() {
    if (cartCount == 0) {
        cout << "\nYour cart is empty! Please try shopping first.\n";
        return;
    }

    viewCart();
    
    cout << "\n=== CHECKOUT ===\n";
    cout << "1. Proceed to Payment\n";
    cout << "0. Continue Shopping\n";
    cout << "Enter choice: ";
    int choice;
    cin >> choice;

    if (choice != 1) {
        cout << "Returning to shopping...\n";
        return;
    }

    int paymentMethod;
    while (1) {
        cout << "\n=== PAYMENT OPTIONS ===\n";
        cout << "1. Credit Card\n";
        cout << "2. Debit Card\n";
        cout << "3. Bank Transfer\n";
        cout << "4. Cash on Delivery\n";
        cout << "Enter payment method: ";
        cin >> paymentMethod;

        if (paymentMethod >= 1 && paymentMethod <= 3) {
            cout << "\nThis payment method is currently not available.\n";
            cout << "Please choose another payment method.\n";
            continue;
        }
        else if (paymentMethod == 4) {
            break;
        }
        else {
            cout << "Invalid payment method selected!\n";
        }
    }

    cout << "\n=== ORDER RECEIPT ===\n";
    cout << "Thank you for your order!\n";
    viewCart();
    cout << "Payment Method: Cash on Delivery\n";
    cout << "\nYour order has been placed successfully!\n";

    cout << "\nPlease rate your shopping experience (1-5 stars): ";
    int rating;
    cin >> rating;
    cout << "Thank you for your feedback!\n";

    cartCount = 0;
}

void customerShopping() {
    while (1) {
        cout << "\n=== SHOPPING MENU ===\n";
        cout << "1. View Stores & Shop\n";
        cout << "2. View Cart\n";
        cout << "3. Checkout\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter choice: ";
        int menuChoice;
        cin >> menuChoice;

        if (menuChoice == 0) {
            break;
        }
        else if (menuChoice == 2) {
            viewCart();
        }
        else if (menuChoice == 3) {
            processCheckout();
        }
        else if (menuChoice == 1) {
            viewAllStores();
            if (storeCount == 0) continue;

            int storeChoice;
            cout << "\nSelect store to shop (0 to cancel): ";
            cin >> storeChoice;
            
            if (storeChoice == 0) {
                continue;
            }
            else if (storeChoice < 1 || storeChoice > storeCount) {
                cout << "Invalid selection! Please try again.\n";
                continue;
            }

            int selectedStore = storeChoice - 1;
            cout << "\nWelcome to " << stores[selectedStore].name << "!\n";
            
            while (1) {
                viewProducts(selectedStore);
                cout << "\n1. Add to Cart\n";
                cout << "0. Back to Stores\n";
                cout << "Enter choice: ";
                int choice;
                cin >> choice;

                if (choice == 0) {
                    break;
                }
                else if (choice == 1) {
                    if (stores[selectedStore].productCount == 0) {
                        cout << "No products available in this store!\n";
                        continue;
                    }

                    int productId, quantity;
                    cout << "Enter Product ID: ";
                    cin >> productId;
                    cout << "Enter Quantity: ";
                    cin >> quantity;

                    int found = 0;
                    for (int i = 0; i < stores[selectedStore].productCount; i++) {
                        if (stores[selectedStore].products[i].id == productId) {
                            if (quantity <= stores[selectedStore].products[i].quantity) {
                                customerCart[cartCount].storeIndex = selectedStore;
                                customerCart[cartCount].productIndex = i;
                                customerCart[cartCount].quantity = quantity;
                                cartCount++;
                                
                                stores[selectedStore].products[i].quantity -= quantity;
                                cout << "Added to cart!\n";
                            } else {
                                cout << "Not enough stock available!\n";
                            }
                            found = 1;
                            break;
                        }
                    }
                    if (!found) {
                        cout << "Product not found in this store!\n";
                    }
                }
                else {
                    cout << "Invalid choice! Please try again.\n";
                }
            }
        }
        else {
            cout << "Invalid choice! Please try again.\n";
        }
    }
}

int main() {
    loadStoresData();

    cout << "Welcome to our E-Commerce Platform!\n";

    while (1) {
        cout << "\n=== MAIN MENU ===\n";
        cout << "1. Store Owner\n";
        cout << "2. Customer\n";
        cout << "0. Exit\n";
        cout << "Select role: ";
        cin >> userType;

        if (userType == 0) {
            cout << "Thank you for using our platform. Goodbye!\n";
            break;
        }
        else if (userType == 1) {
            while (1) {
                if (loginStatus == 0) {
                    cout << "\n1. Login to Store\n";
                    cout << "2. Create New Store\n";
                    cout << "3. Delete Store\n";
                    cout << "0. Back to Main Menu\n";
                    cout << "Enter choice: ";
                    int choice;
                    cin >> choice;

                    if (choice == 0) break;
                    else if (choice == 1) {
                        storeLogin();
                    }
                    else if (choice == 2) {
                        createStore();
                    }
                    else if (choice == 3) {
                        deleteStore();
                    }
                }

                if (loginStatus == 1) {
                    while (1) {
                        cout << "\n=== MANAGING " << stores[currentStoreIndex].name << " ===\n";
                        cout << "1. Add Product\n";
                        cout << "2. View Products\n";
                        cout << "0. Logout\n";
                        cout << "Enter choice: ";
                        int manageChoice;
                        cin >> manageChoice;

                        if (manageChoice == 0) {
                            loginStatus = 0;
                            currentStoreIndex = -1;
                            break;
                        }
                        switch (manageChoice) {
                            case 1: addProduct(); break;
                            case 2: viewProducts(currentStoreIndex); break;
                            default: cout << "Invalid choice! Please try again.\n";
                        }
                    }
                }
            }
        }
        else if (userType == 2) {
            customerShopping();
        }
        else {
            cout << "Invalid selection! Please try again.\n";
        }
    }
    
    return 0;
}