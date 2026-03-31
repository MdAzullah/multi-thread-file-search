#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <vector>

using namespace std;

void Red() { cout << "\033[31m"; }
void Green() { cout << "\033[32m"; }
void Yellow() { cout << "\033[33m"; }
void Blue() { cout << "\033[34m"; }
void Magenta() { cout << "\033[35m"; }
void Cyan() { cout << "\033[36m"; }
void White() { cout << "\033[37m"; }
void Reset() { cout << "\033[0m"; }

class User
{
private:
    string userName;
    string passWord;
    string role;

public:
    bool login();
    string getRole();
    bool isOwner();
    bool isSalesman();
    void createAccount();
};

class Product
{
private:
    string productId;
    string productName;
    string category;
    double costPrice;
    double sellingPrice;
    int quantity;

public:
    Product(string id, string name, string cat,
            double cp, double sp, int qty);
    void displayProduct();
    void updateQuantity(int qty);
    double calculateProfit(int soldQty);
    string getProductId();
    int getQuantity();
    double getSellingPrice();
};

class Inventory
{
private:
    vector<Product> products;
    vector<string> salesHistory;
    double totalProfit;

public:
    void addProduct();
    void updateProduct();
    void deleteProduct();
    double getProfitReport();
    double getStockValue();
    void getAllProducts();
    void sellProduct();
    void generateBill();
    void loadFromFile();
    void saveToFile();
};

class ShoppingSystem
{
private:
    User currentUser;
    Inventory inventory;

public:
    void run();
    void loginMenu();
    void ownerMenu();
    void salesmanMenu();
    void handleOwnerChoice(int choice);
    void handleSalesmanChoice(int choice);
};

//=================  Product class Implementation =======================

Product::Product(string id, string name, string cat, //  Product Constructor
                 double cp, double sp, int qty)
{
    productId = id;
    productName = name;
    category = cat;
    costPrice = cp;
    sellingPrice = sp;
    quantity = qty;
}

void Product ::displayProduct()
{
    cout << left
         << setw(12) << productId
         << setw(15) << productName
         << setw(15) << category
         << setw(10) << costPrice
         << setw(10) << sellingPrice
         << setw(8) << quantity
         << endl;
}

void Product ::updateQuantity(int qty)
{

    quantity += qty;

    if (quantity < 0)
    {
        quantity = 0;
    }
}

double Product ::calculateProfit(int soldQty)
{
    return (sellingPrice - costPrice) * soldQty;
}

string Product::getProductId()
{
    return productId;
}

int Product ::getQuantity()
{
    return quantity;
}

double Product ::getSellingPrice()
{
    return sellingPrice;
}

//=================  Inventory class Implementation =======================

void Inventory ::addProduct()
{
    string id, name, cat;
    double cp, sp;
    int qty;
    
    cout << "Enter  Product ID :";
    cin >> id;
    
    // Check Duplicate ID
    for (auto &p : products)
    {
        if (p.calculateProfit(0), false)
        {
        }
    }
    
    cout << "Enter Product Name: ";
    cin >> name;
    
    cout << "Enter Category: ";
    cin >> cat;

    cout << "Enter  Cost Price: ";
    cin >> cp;
    
    cout << "Ente Selling Price: ";
    cin >> sp;
    
    cout << "Enter Quantity: ";
    cin >> qty;
    
    Product newProduct(id, name, cat, cp, sp, qty);
    products.push_back(newProduct);
    
    Green();
    cout << "Product added successfully!\n";
    Reset();
}

void Inventory ::updateProduct()
{
    string id;
    cout << "Enter  Product ID  to update :";
    cin >> id;
    
    for (auto &p : products)
    {
        int qty;
        cout << "Enter quantity to add/remove (+  / - )  :";
        cin >> qty;

        p.updateQuantity(qty);
        
        Green();
        cout << "Product update successfully!\n";
        Reset();
        return;
    }
    
    Red();
    cout << "Product  not found!\n";
    Reset();
}

void Inventory ::deleteProduct()
{
    
    string id;
    cout << "Enter Product ID to delete:  ";
    cin >> id;
    
    for (auto it = products.begin(); it != products.end(); ++it)
    {
        products.erase(it);
        
        Green();
        cout << "Product deleted successfully!\n";
        Reset();
        return;
    }
    
    Red();
    cout << "Product not found!\n";
    Reset();
}

void Inventory ::sellProduct()
{
    string id;
    int sellQty;
    bool found = false;
    
    cout << "Enter Product ID to sell :";
    cin >> id;
    
    for (auto &p : products)
    {
        if (p.getProductId() == id)
        {
            cout << "Enter  quantity to sell:";
            cin >> sellQty;
            
            if (sellQty > p.getQuantity())
            {
                Red();
                cout << "Not enough stock!\n";
                Reset();
                return;
            }
            
            if (sellQty > p.calculateProfit(0) + p.calculateProfit(0))
            {
                // placeholder safety, real stock  check later
            }
            
            // Calculate  Profit
            double profit = p.calculateProfit(sellQty);
            totalProfit += profit;
            
            // update quantity
            p.updateQuantity(-sellQty);
            
            // save sal history
            salesHistory.push_back("Sold Product  ID: " + id +
                " | Quantity : " + to_string(sellQty) +
                " | Quantity : " + to_string(profit));
                
                generateBill();
                
                Green();
                cout << "Product  sold successfully!\n";
                Reset();
                
                found = true;
                break;
            }
        }
        
        if (!found)
        {
        Red();
        cout << "Product not found!\n";
        Reset();
    }
}

void Inventory ::generateBill()
{
    Yellow();
    cout << "==========BILL==========\n";
    cout << "Thank you for shopping! \n";
    cout << "==========BILL==========\n";
    Reset();
}

double Inventory ::getProfitReport()
{
    return totalProfit;
}

double Inventory ::getStockValue()
{
    double stockValue = 0;
    
    for (auto &p : products)
    {
        stockValue += p.getQuantity() * p.getSellingPrice();
    }
    return stockValue;
}

void Inventory::getAllProducts()
{
    if (products.empty())
    {
        Red();
        cout << "No products available!\n";
        Reset();
        return;
    }
    
    Cyan();
    cout << left
    << setw(12) << "ID"
    << setw(15) << "Name"
         << setw(15) << "Category"
         << setw(10) << "CP"
         << setw(10) << "SP"
         << setw(8) << "Qty"
         << endl;
         Reset();
         
         for (auto &p : products)
         {
             p.displayProduct();
            }
        }
        
void Inventory ::saveToFile()
        {
            // Sav Products
            ofstream pFile("Products.txt");
            for (auto &p : products)
    {
        pFile << p.getProductId() << " "
              << p.getQuantity() << " "
              << p.getSellingPrice() << endl;
            }
            pFile.close();
            
            // Save  sale History
            ofstream sFile("Sales.txt");
            for (auto &s : salesHistory)
            {
                sFile << s << endl;
            }
            sFile.close();
            
            // Save  total profit
            ofstream profitFile("Profit.tst");
            profitFile << totalProfit;
            profitFile.close();
        }
void Inventory ::loadFromFile()
        {
            products.clear();
            salesHistory.clear();
            totalProfit = 0;
            
            ifstream pFile("Products.txt");
            if (pFile.is_open())
            {
                string id;
                int qty;
                double sp;
                
                while (pFile >> id >> qty >> sp)
                {
                    Product temp(id, "Unknown", "Unknown", 0, sp, qty);
                    products.push_back(temp);
                }
                pFile.close();
            }
            
            ifstream sFile("Sales.txt");
            if (sFile.is_open())
            {
                string line;
                while (getline(sFile, line))
                {
                    salesHistory.push_back(line);
                }
                sFile.close();
            }
            
            ifstream profitFile("Profit.txt");
            if (profitFile.is_open())
            {
                profitFile >> totalProfit;
                profitFile.close();
            }
        }
//=================  Inventory class Implementation =======================
        
        bool User ::login()
        {
            string inputUser, inputPass;
            
            cout << "Enter Username: ";
    cin >> inputUser;

    cout << "Enter Password: ";
    ;
    cin >> inputPass;

    ifstream file("Users.txt");
    if (!file.is_open())
    {
        Red();
        cout << "User file not found!\n";
        Reset();
        return false;
    }

    string u, p, r;
    while (file >> u >> p >> r)
    {
        if (u == inputUser && p == inputPass)
        {
            userName = u;
            passWord = p;
            role = r;

            Green();
            cout << "Login Successful!\n";
            Reset();

            file.close();
            return true;
        }
    }

    file.close();

    Red();
    cout<<"Invalid username or password!\n";
    Reset();
    return false;
}

void User::createAccount()
{
    string newUser, newPass, newRole;
    bool exists = false;

    cout << "Enter new username: ";
    cin >> newUser;

    // check duplicate username
    ifstream inFile("users.txt");
    string u, p, r;
    while (inFile >> u >> p >> r)
    {
        if (u == newUser)
        {
            exists = true;
            break;
        }
    }
    inFile.close();

    if (exists)
    {
        Red();
        cout << "Username already exists!\n";
        Reset();
        return;
    }

    cout << "Enter password: ";
    cin >> newPass;

    cout << "Select role:\n";
    cout << "1. OWNER (Admin)\n";
    cout << "2. SALESMAN\n";
    cout << "Enter choice: ";

    int choice;
    cin >> choice;

    if (choice == 1)
        newRole = "OWNER";
    else if (choice == 2)
        newRole = "SALESMAN";
    else
    {
        Red();
        cout << "Invalid role choice!\n";
        Reset();
        return;
    }

    ofstream outFile("users.txt", ios::app);
    outFile << newUser << " " << newPass << " " << newRole << endl;
    outFile.close();

    Green();
    cout << "Account created successfully!\n";
    Reset();
}

string User :: getRole (){
    return role;
}

bool User :: isOwner(){
    return role == "OWNER";
}

bool User :: isSalesman  (){
    return role == "SALESMAN";
}

void ShoppingSystem :: run()
{
    int choice;

    do
    {
        Cyan();
        cout << "\n===== SHOPPING SYSTEM =====\n";
        cout << "1. Create Account\n";
        cout << "2. Login\n";
        cout << "0. Exit\n";
        Reset();

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            currentUser.createAccount();
            break;

        case 2:
            loginMenu();
            break;

        case 0:
            Green();
            cout << "Exiting system...\n";
            Reset();
            break;

        default:
            Red();
            cout << "Invalid choice!\n";
            Reset();
        }

    } while (choice != 0);
}


void ShoppingSystem  :: loginMenu(){
    if(currentUser.login()){
        if(currentUser.isOwner()){
            ownerMenu();
        }
        else if (currentUser.isSalesman()){
            salesmanMenu();
        }
        else{
            Red();
            cout<<"Unknown role!\n";
            Reset();
        }
    }
}

void ShoppingSystem::ownerMenu()
{
    int choice;

    do
    {
        Cyan();
        cout << "\n===== OWNER MENU =====\n";
        cout << "1. Add Product\n";
        cout << "2. Update Product\n";
        cout << "3. Delete Product\n";
        cout << "4. View All Products\n";
        cout << "5. View Total Profit\n";
        cout << "6. View Stock Value\n";
        cout << "0. Logout\n";
        Reset();

        cout << "Enter choice: ";
        cin >> choice;

        handleOwnerChoice(choice);

    } while (choice != 0);
}

void ShoppingSystem::salesmanMenu()
{
    int choice;

    do
    {
        Yellow();
        cout << "\n===== SALESMAN MENU =====\n";
        cout << "1. View Products\n";
        cout << "2. Sell Product\n";
        cout << "0. Logout\n";
        Reset();

        cout << "Enter choice: ";
        cin >> choice;

        handleSalesmanChoice(choice);

    } while (choice != 0);
}

void ShoppingSystem::handleOwnerChoice(int choice)
{
    switch (choice)
    {
    case 1:
        inventory.addProduct();
        break;

    case 2:
        inventory.updateProduct();
        break;

    case 3:
        inventory.deleteProduct();
        break;

    case 4:
        inventory.getAllProducts();
        break;

    case 5:
        cout << "Total Profit: " << inventory.getProfitReport() << endl;
        break;

    case 6:
        cout << "Stock Value: " << inventory.getStockValue() << endl;
        break;

    case 0:
        Green();
        cout << "Logged out successfully.\n";
        Reset();
        break;

    default:
        Red();
        cout << "Invalid choice!\n";
        Reset();
    }
}

void ShoppingSystem::handleSalesmanChoice(int choice)
{
    switch (choice)
    {
    case 1:
        inventory.getAllProducts();
        break;

    case 2:
        inventory.sellProduct();
        break;

    case 0:
        Green();
        cout << "Logged out successfully.\n";
        Reset();
        break;

    default:
        Red();
        cout << "Invalid choice!\n";
        Reset();
    }
}


int main()
{
    ShoppingSystem system;
    system.run();
    return 0;
}
