  //TOPIC ::: 4.Simple E-Commerce Store
//  Description: Create a basic console-based e-commerce system where users can browse
// products, add items to a shopping cart, and complete the purchase. Products and users'
// data should be stored and managed.
//  Learning Concepts: Arrays/vectors, classes, file handling, basic object-oriented
// programming (OOP).


#include <iostream>
#include <vector>                         //Part of the Standard Template Library (STL); provides resizable arrays that can grow or shrink dynamically.
#include <string>                        // string handling
#include <iomanip>                     // formatting output
#include <limits>                               // numeric limits
#include <algorithm>                       // algorithms like transform
#include <cctype>                         // character handling
#include <fstream>                      // file handling
#include <sstream>                      // for stringstream in file handling
#include <map>                          // for category map

using namespace std;

class User {
public:
    string username;
    string password;
    bool isLoggedIn;

    // Constructor for new registration
    User(string u, string p) {
        username = u;
        password = p;
        isLoggedIn = false;
    }

    // Default constructor for vector
    User() {
        username = "";
        password = "";
        isLoggedIn = false;
    }


    void displayWelcome() const {
        cout << " Welcome back, " << username << "!\n";
    }
};

// --- Product Class Definition ---
class Product {
public:
    int id;
    string name;
    double price;
    string category;

    // Constructor
    Product(int i, string n, double p, string c)
    {
        id = i;
        name = n;
        price = p;
        category = c;
    }
    
    // Default constructor for vector
    Product() {
        id = 0;
        name = "";  
        price = 0.0;
        category = "";
    } 


    // Method to display product info (marked const)
    void display() const {
        cout << fixed << setprecision(2);     //control the floating points
        cout << "  ID: " << id
                  << " | Name: " << name
                  << " | Price: " << price
                  << " | Category: " << category << "\n";
    }
};

// --- NEW TRANSACTION CLASS ---
class Transaction {
public:
    string date; // Stored as YYYY/MM/DD
    string username;
    int productCount;
    double totalAmount;

    Transaction(string d, string u, int pc, double ta) {
        date = d;
        username = u;
        productCount = pc;
        totalAmount = ta;
        }

    // Default constructor for vector loading
    Transaction(){
        productCount = 0;
        totalAmount = 0.0;
    }
};
  


// --- E-Commerce Store Functions ---

// Function Declarations
void saveUsersToFile(const vector<User>& userList);
void loadUsersFromFile(vector<User>& userList);
void viewCart(const vector<Product>& cart);
// New declarations
void saveTransactionToFile(const Transaction& t);
void loadTransactionsFromFile(vector<Transaction>& transactionList);

// New function declaration replaces the old displayDailySummary
void viewSalesRevenue(const vector<Transaction>& transactionList); 


//
// Function to initialize the product catalog with all 34 products.
vector<Product> createCatalog() {
    vector<Product> catalog;

    // 1. Electronics (IDs 100s) - 10 items
    catalog.push_back(Product(101, "Laptop", 999.99, "Electronics"));
    catalog.push_back(Product(102, "Mouse", 25.50, "Electronics"));
    catalog.push_back(Product(103, "Mechanical Keyboard", 120.00, "Electronics"));
    catalog.push_back(Product(104, "4K Monitor 27in", 349.99, "Electronics"));
    catalog.push_back(Product(105, "Wireless Earbuds", 89.99, "Electronics"));
    catalog.push_back(Product(106, "Smart Watch Pro", 249.50, "Electronics"));
    catalog.push_back(Product(107, "Portable SSD 1TB", 109.99, "Electronics"));
    catalog.push_back(Product(108, "Gaming Headset", 75.00, "Electronics"));
    catalog.push_back(Product(109, "Webcam HD 1080p", 45.99, "Electronics"));
    catalog.push_back(Product(110, "Tablet 10 Inch", 329.00, "Electronics"));

    // 2. Books (IDs 200s) - 7 items
    catalog.push_back(Product(201, "C++ Primer Plus", 55.99, "Books"));
    catalog.push_back(Product(202, "The Lord of the Rings", 29.99, "Books"));
    catalog.push_back(Product(203, "Design Patterns", 45.00, "Books"));
    catalog.push_back(Product(204, "Sapiens: A Brief History", 15.75, "Books"));
    catalog.push_back(Product(205, "The Hitchhiker's Guide", 12.50, "Books"));
    catalog.push_back(Product(206, "1984 Novel", 10.99, "Books"));
    catalog.push_back(Product(207, "Python Cookbook", 49.95, "Books"));

    // 3. Home Goods (IDs 300s) - 6 items
    catalog.push_back(Product(301, "Coffee Maker", 65.00, "Home Goods"));
    catalog.push_back(Product(302, "Air Fryer 4L", 89.99, "Home Goods"));
    catalog.push_back(Product(303, "Adjustable Desk Lamp", 35.50, "Home Goods"));
    catalog.push_back(Product(304, "Robot Vacuum Cleaner", 299.00, "Home Goods"));
    catalog.push_back(Product(305, "Weighted Blanket", 75.99, "Home Goods"));
    catalog.push_back(Product(306, "Blender High Speed", 119.50, "Home Goods"));

    // 4. Apparel (IDs 400s) - 7 items
    catalog.push_back(Product(401, "Men's Cotton T-Shirt", 19.99, "Apparel"));
    catalog.push_back(Product(402, "Women's Yoga Pants", 35.50, "Apparel"));
    catalog.push_back(Product(403, "Waterproof Jacket", 79.99, "Apparel"));
    catalog.push_back(Product(404, "Leather Belt", 45.00, "Apparel"));
    catalog.push_back(Product(405, "Running Socks (3-pack)", 15.00, "Apparel"));
    catalog.push_back(Product(406, "Classic Denim Jeans", 59.99, "Apparel"));
    catalog.push_back(Product(407, "Fleece Hoodie", 49.50, "Apparel"));

    // 5. Sporting Goods (IDs 500s) - 6 items
    catalog.push_back(Product(501, "Soccer Ball Size 5", 22.99, "Sporting Goods"));
    catalog.push_back(Product(502, "Yoga Mat Premium", 39.99, "Sporting Goods"));
    catalog.push_back(Product(503, "Set of Dumbbells (10kg)", 55.00, "Sporting Goods"));
    catalog.push_back(Product(504, "Running Shoes", 110.00, "Sporting Goods"));
    catalog.push_back(Product(505, "Water Bottle Insulated", 20.99, "Sporting Goods"));
    catalog.push_back(Product(506, "Fitness Tracker Band", 69.99, "Sporting Goods"));

    // 6. Toys & Games (IDs 600s) - 6 items
    catalog.push_back(Product(601, "Building Blocks Set (500pc)", 49.99, "Toys & Games"));
    catalog.push_back(Product(602, "RC Drone Beginner", 129.00, "Toys & Games"));
    catalog.push_back(Product(603, "Strategy Board Game", 39.99, "Toys & Games"));
    catalog.push_back(Product(604, "Art Supplies Kit", 28.50, "Toys & Games"));
    catalog.push_back(Product(605, "Puzzle 1000pc", 18.99, "Toys & Games"));
    catalog.push_back(Product(606, "Kids' Scooter", 45.00, "Toys & Games"));

    // 7. Health & Beauty (IDs 700s) - 5 items
    catalog.push_back(Product(701, "Electric Toothbrush", 49.99, "Health & Beauty"));
    catalog.push_back(Product(702, "Face Moisturizer", 22.50, "Health & Beauty"));
    catalog.push_back(Product(703, "Hair Dryer Professional", 79.00, "Health & Beauty"));
    catalog.push_back(Product(704, "Vitamin D Supplement (60ct)", 15.99, "Health & Beauty"));
    catalog.push_back(Product(705, "Digital Body Scale", 28.99, "Health & Beauty"));

    // 8. Automotive (IDs 800s) - 2 items
    catalog.push_back(Product(801, "Jumper Cables Heavy Duty", 35.00, "Automotive"));
    catalog.push_back(Product(802, "Car Vacuum Cleaner", 55.99, "Automotive"));

    return catalog;
}


// --- FILE HANDLING FUNCTIONS (USERS) ---


//
  //Saves all user accounts to the users.txt file.
 
void saveUsersToFile(const vector<User>& userList) {
    ofstream outFile("users.txt");
    if (outFile.is_open()) {
        for (const auto& user : userList) {
            outFile << user.username << " " << user.password << "\n";
        }
        outFile.close();
    } else {
        cout << " Error: Unable to open users.txt for writing.\n";
    }
}


 // Loads all user accounts from the users.txt file.
 
void loadUsersFromFile(vector<User>& userList) {

    ifstream inFile("users.txt");
    if (inFile.is_open()) {
        userList.clear();
        string user, pass;

        while (inFile >> user >> pass) {
            userList.push_back(User(user, pass));
        }
        inFile.close();
    }
}

// --- FILE HANDLING FUNCTIONS (TRANSACTIONS) ---
  

 
 //Saves a single transaction to the transactions.txt file.
 // date username productCount totalAmount
 
void saveTransactionToFile(const Transaction& t) {
    ofstream outFile("transactions.txt", ios::app); 
    if (outFile.is_open()) {
        outFile << t.date << " "
                << t.username << " "
                << t.productCount << " "
                << fixed << setprecision(2) << t.totalAmount << "\n";
        outFile.close();
    } else {
        cout << " Error: Unable to open transactions.txt for writing.\n";
    }
}

/**
 * Loads all transactions from the transactions.txt file.
 */
void loadTransactionsFromFile(vector<Transaction>& transactionList) {
    transactionList.clear();
    ifstream in("transactions.txt");
    if (!in.is_open()) return; 

    string date, username;
    int productCount;
    double totalAmount;
    while (in >> date >> username >> productCount >> totalAmount) {
        transactionList.emplace_back(date, username, productCount, totalAmount);
    }
}

// --- USER MANAGEMENT ---


/**
 * Function to register a new user.
 */
void registerUser(vector<User>& userList) {
    string user, pass;
    cout << "\n=== User Registration ===\n";
    cout << "Enter new username (no spaces): ";
    cin >> user;

    for (const auto& existingUser : userList) {
        if (existingUser.username == user) {
            cout << " Error: Username '" << user << "' already taken.\n";
            return;
        }
    }

    cout << "Enter new password (no spaces): ";
    cin >> pass;

    userList.push_back(User(user, pass));
    saveUsersToFile(userList);  
    cout << "\n Registration successful! Welcome, " << user << ".\n";
}

/**
 * Function to log in a user.
 */
User* loginUser(vector<User>& userList) {
    string user, pass;
    cout << "\n=== User Login ===\n";
    cout << "Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;

    for (auto& user_in_list : userList) {
        if (user_in_list.username == user && user_in_list.password == pass) {
            user_in_list.isLoggedIn = true;
            cout << " Welcome back, " << user << "!\n";
            return &user_in_list;
        }
    }

    cout << "\n Login failed. Invalid username or password.\n";
    return nullptr;
}


// --- BROWSING ---


/**
 * Function to display all products.
 */
void browseProducts(const vector<Product>& catalog) {
    cout << "\n=====================================\n";
    cout << "       All Products Catalog (" << catalog.size() << " Items)      \n";
    cout << "=====================================\n";
    cout << "Categories: Electronics, Books, Home Goods, Apparel, Sporting Goods, Toys & Games, Health & Beauty, Automotive\n";
    cout << "-------------------------------------\n";

    for (const auto& product : catalog) {
        product.display();
    }
    cout << "=====================================\n";
}

/**
 * Function to display products by category.
 */
void browseByCategory(const vector<Product>& catalog) {
    vector<string> categories = {
        "Electronics", "Books", "Home Goods", "Apparel",
        "Sporting Goods", "Toys & Games", "Health & Beauty", "Automotive"
    };

    cout << "\nSelect a category to browse:\n";
    for (size_t i = 0; i < categories.size(); ++i) {
        cout << "  " << (i + 1) << ". " << categories[i] << "\n";
    }
    cout << "Enter category number: ";

    int choice;
    if (!(cin >> choice)) {
        cout << "\n Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (choice < 1 || choice > static_cast<int>(categories.size())) {
        cout << "\n Invalid category number.\n";
        return;
    }

    string selected = categories[choice - 1];
    cout << "\n=== Products in " << selected << " ===\n";

    bool found = false;
    for (const auto& product : catalog) {
        if (product.category == selected) {
            product.display();
            found = true;
        }
    }
    if (!found) {
        cout << "  No products found in this category.\n";
    }
    cout << "================================\n";
}


// --- CART MANAGEMENT ---



 //Function to add an item to the cart by product ID.
 
void addToCart(const vector<Product>& catalog, vector<Product>& cart) {
    int productId;
    cout << "\nEnter the ID of the product you want to add: ";

    if (!(cin >> productId)) {
        cout << "\n Invalid input. Please enter a valid product ID number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    bool found = false;
    for (const auto& product : catalog) {
        if (product.id == productId) {
            cart.push_back(product);
            cout << "Product Added: " << product.name << " to your cart!\n";
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\n Error: Product with ID " << productId << " not found.\n";
    }
}


 // Function to view the shopping cart and calculate the total.
 
void viewCart(const vector<Product>& cart) {
    cout << "\n==============================\n";
    cout << "       Your Shopping Cart     \n";
    cout << "==============================\n";

    if (cart.empty()) {
        cout << "  Your cart is empty.\n";
    } else {
        double total = 0.0;
        int itemIndex = 1;
        for (const auto& item : cart) {
            cout << itemIndex++ << ". ";
            item.display();
            total = total + item.price;
        }
        cout << "------------------------------\n";
        cout << fixed << setprecision(2);
        cout << "  Total Items: " << cart.size() << "\n";
        cout << "  Cart Total: $" << total << "\n";
    }
    cout << "==============================\n";
}

/**
 * FUCNTION TO REMOVE ITEM
 */
void removeFromCart(vector<Product>& cart) {
    if (cart.empty()) {
        cout << "\n Your cart is empty. Nothing to remove.\n";
        return;
    }

    // Display the cart 
    viewCart(cart);

    int index;
    cout << "Enter the item number (index) to remove: ";

    cin >> index;
    try {
        if (!(cin >> index)) {
            throw runtime_error("Invalid input");
        }
    } catch (...) {
        cout << "\n Invalid input. Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (index < 1 || index > cart.size()) {
        cout << "\n Invalid item number. Please try again.\n";
        return;
    }

    string removedName = cart[index - 1].name;
    cart.erase(cart.begin() + index - 1);
    cout << "\n Removed " << removedName << " from cart.\n";
}



 // Function to complete the purchase and display a summary.
 
void checkout(vector<Product>& cart, User* loggedInUser) {
    if (cart.empty()) {
        cout << "\n Cannot checkout. Your cart is empty!\n";
        return;
    }

    double total = 0.0;   
    for (auto& item : cart) {
        total += item.price;    
    }

    // --- Ask for purchase date ---
    string purchaseDate;
    cout << "\nEnter today's date for the purchase (Format YYYY/MM/DD, no spaces): ";
    cin >> purchaseDate;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');    
    // ----------------------------------

    cout << "\n==============================\n";
    cout << "          Checkout Summary     \n";
    cout << "==============================\n";
    cout << fixed << setprecision(2);
    cout << "  Checked out by: " << loggedInUser->username << "\n";
    cout << "  Purchase Date: " << purchaseDate << "\n";
    cout << "  Total Items: " << cart.size() << "\n";

    
    cout << "  Purchased Items:\n";
    for (const auto& item : cart) {
        // Displaying name, ID, and price
        cout << "    - " << item.name << " (ID: " << item.id << "): $" << item.price << "\n";
    }
    
    cout << "------------------------------\n";
    cout << "  Final Amount Due: Rs" << total << "\n";
    cout << "==============================\n";
    cout << " **Purchase Complete!** Thank you for shopping with us, " << loggedInUser->username << "!\n";

    // Save transaction (simple one-liner)
    saveTransactionToFile(Transaction
        {purchaseDate, loggedInUser->username, static_cast<int>(cart.size()), total}
    );

    // Clear the cart after a successful checkout
    cart.clear();
}


// --- NEW REVENUE SUMMARY FUNCTION ---


// Helper function to calculate and display revenue for any given date range.
void calculateAndDisplayRevenue(const vector<Transaction>& transactionList, const string& startStr, const string& endStr, const string& periodName) {
    double totalRevenue = 0.0;
    int totalProducts = 0;

    for (const auto& t : transactionList) {
        // Simple string comparison works because date format is YYYY/MM/DD
        // This is a simple and non-complex way to handle date ranges.
        if (t.date >= startStr && t.date <= endStr) {
            totalProducts += t.productCount;
            totalRevenue += t.totalAmount;
        }
    }

    cout << "\n=== Sales Summary for " << periodName << " ===\n";
    cout << fixed << setprecision(2);
    if (totalProducts > 0) {
        cout << "  Start Period: " << startStr << "\n";
        cout << "  End Period:   " << endStr << "\n";
        cout << "  Total Products Purchased: " << totalProducts << "\n";
        cout << "  Total Revenue: Rs" << totalRevenue << "\n";
    } else {
        cout << "  No purchases recorded in this period.\n";
    }
    cout << "====================================\n";
}


// New Revenue Summary Function to replace the old displayDailySummary
void viewSalesRevenue(const vector<Transaction>& transactionList) {
    if (transactionList.empty()) {
        cout << "\n Error: No transactions loaded. The 'transactions.txt' file may be empty or missing.\n";
        return;
    }
    
    // Simple lambda function to clear the input buffer
    auto clearInput = []() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    };

    // Find the minimum and maximum dates recorded to inform the user of the data range
    string minDate = transactionList[0].date;
    string maxDate = transactionList[0].date;
    for (const auto& t : transactionList) {
        if (t.date < minDate) minDate = t.date;
        if (t.date > maxDate) maxDate = t.date;
    }

    cout << "\n====================================\n";
    cout << "        Revenue Summary Options       \n";
    cout << "====================================\n";
    cout << "Data range available: " << minDate << " to " << maxDate << "\n";
    cout << "1. Daily Revenue (Enter specific date)\n";
    cout << "2. Weekly Revenue (Enter 7-day range)\n";
    cout << "3. Monthly Revenue (Enter YYYY/MM)\n";
    cout << "4. Yearly Revenue (Enter YYYY)\n";
    cout << "5. Custom Date Range (From Date to End Date)\n";
    cout << "Enter choice: ";

    int choice;
    if (!(cin >> choice)) {
        cout << "\n Invalid input. Please enter a number.\n";
        clearInput();
        return;
    }

    string startStr, endStr, inputPeriod;

    switch (choice) {
        case 1: { // Daily Revenue
            cout << "\nEnter date (YYYY/MM/DD): ";
            cin >> startStr;
            clearInput(); 
            endStr = startStr;
            calculateAndDisplayRevenue(transactionList, startStr, endStr, "Specific Day: " + startStr);
            break;
        }
        case 2: { // Weekly Revenue (uses custom range for simplicity)
            cout << "\nFor Weekly Revenue, enter a 7-day range (YYYY/MM/DD):\n";
            cout << "Start Date (YYYY/MM/DD): ";
            cin >> startStr;
            cout << "End Date (YYYY/MM/DD): ";
            cin >> endStr;
            clearInput();
            calculateAndDisplayRevenue(transactionList, startStr, endStr, "Specific Week");
            break;
        }
        case 3: { // Monthly Revenue (Uses full date range for the month)
            cout << "\nEnter year and month (YYYY/MM): ";
            cin >> inputPeriod;
            clearInput();

            // Simple string range check: YYYY/MM/01 to YYYY/MM/31
            startStr = inputPeriod + "/01";
            endStr = inputPeriod + "/31";
            calculateAndDisplayRevenue(transactionList, startStr, endStr, "Specific Month: " + inputPeriod);
            break;
        }
        case 4: { // Yearly Revenue (Uses full date range for the year)
            cout << "\nEnter year (YYYY): ";
            cin >> inputPeriod;
            clearInput();

            // Simple string range check: YYYY/01/01 to YYYY/12/31
            startStr = inputPeriod + "/01/01";
            endStr = inputPeriod + "/12/31";
            calculateAndDisplayRevenue(transactionList, startStr, endStr, "Specific Year: " + inputPeriod);
            break;
        }
        case 5: { // Custom Date Range
            cout << "\nEnter Custom Date Range (Format YYYY/MM/DD):\n";
            cout << "Start Date: ";
            cin >> startStr;
            cout << "End Date: ";
            cin >> endStr;
            clearInput();
            calculateAndDisplayRevenue(transactionList, startStr, endStr, "Custom Range");
            break;
        }
        default:
            cout << "\n Invalid option.\n";
            clearInput();
            break;
    }
}


// --- Main Program Loop ---
int main() {
    // Data initialization
    vector<Product> productCatalog = createCatalog();
    vector<User> userList;
    vector<Product> shoppingCart;
    vector<Transaction> transactionHistory;  
    User* currentUser = nullptr;

    // Load users and transactions from files at startup
    loadUsersFromFile(userList);
    loadTransactionsFromFile(transactionHistory); 

    int choice;
    bool running = true;

    // --- Pre-Login Menu Loop ---
    while (currentUser == nullptr && running) {
        cout << "\n=== Welcome to the Simple E-Store! ===\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cout << "\n Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // ignore all characters until a newline (end of the current input line) is found
            continue;
        }

        switch (choice) {
            case 1:
                registerUser(userList);
                break;
            case 2:
                currentUser = loginUser(userList);
                break;
            case 3:
                cout << "\n Thank you for visiting! Goodbye.\n";
                running = false;
                break;
            default:
                cout << "\n Invalid option. Please try again.\n";
                break;
        }
    }

    // --- Main E-Commerce Menu Loop ---
    while (running && currentUser != nullptr) {
        cout << "\n\n=== Main Store Menu (" << currentUser->username << ") ===\n";
        cout << "1. Browse ALL Products\n";
        cout << "2. Browse by CATEGORY\n";
        cout << "3. Add Item to Cart (by ID)\n";
        cout << "4. View Cart\n";
        cout << "5. Remove Item from Cart\n";
        cout << "6. Checkout\n";
        cout << "7. View Sales Revenue Summary\n"; // Updated menu text
        cout << "8. Logout\n"; 
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "\n Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                browseProducts(productCatalog);
                break;
            case 2:
                browseByCategory(productCatalog);
                break;
            case 3:
                addToCart(productCatalog, shoppingCart);
                break;
            case 4:
                viewCart(shoppingCart);
                break;
            case 5:
                removeFromCart(shoppingCart);
                break;

            case 6:
                checkout(shoppingCart, currentUser);
                // After checkout, reload transactions to include the new one
                loadTransactionsFromFile(transactionHistory);
                break;

            case 7:
                loadTransactionsFromFile(transactionHistory);
                viewSalesRevenue(transactionHistory); 
                break;

            case 8:
                cout << "\n Logging out " << currentUser->username << ".\n";
                currentUser->isLoggedIn = false;
                currentUser = nullptr;
                break;

            default:
                cout << "\n Invalid option. Please try again.\n";
                break;
        }
    }

    return 0;
}
