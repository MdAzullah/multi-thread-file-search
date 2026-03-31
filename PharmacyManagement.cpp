#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

struct Pharmacy
{
    char id;
    string name;
    int quantity;
    int price;
};

Pharmacy phar;
vector<Pharmacy> medics;

void addval()
{
    int choice;
    do
    {
        cout << " id: ";
        cin >> phar.id;
        cout << " Name: ";
        cin >> phar.name;
        cout << " quantity: ";
        cin >> phar.quantity;
        cout << " price: ";
        cin >> phar.price;
        medics.push_back(phar);
        cout << "Save Successfuly " << endl;
        cout << "Enter '0' for exit or '1' for continue :";
        cin >> choice;
    } while (choice != 0 && choice == 1);
} // add value

void search()
{
    string n;
    cout << " Enter name for search: ";
    cin >> n;
    for (int i = 0; i < medics.size(); i++)
    {
        if (n == medics[i].name)
        {
            cout << i + 1 << " id " << medics[i].id << endl;
            cout << i + 1 << " Name " << medics[i].name << endl;
            cout << i + 1 << " Quamtity " << medics[i].quantity << endl;
            cout << i + 1 << " Price " << medics[i].price << endl;
        }
    }
} // search

void del()
{
    string n;
    cout << " Enter name for search: ";
    cin >> n;
    for (int i = 0; i < medics.size(); i++)
    {
        if (n == medics[i].name)
        {
            medics.erase(medics.begin() + i);
            cout << " Deleted " << medics[i].name << endl
                 << endl;
        }
    }
} // del

void show()
{
    for (int i = 0; i < medics.size(); i++)
    {
        cout << " id " << medics[i].id << endl;
        cout << " Name " << medics[i].name << endl;
        cout << " Quamtity " << medics[i].quantity << endl;
        cout << " Price " << medics[i].price << endl;
    }
} // show

void save(const vector<Pharmacy> &medics, const string &medical)
{
    ofstream out("C:/Users/mdazi/Downloads/medicoc++proje.txt");
    if (!out)
    {
        cerr << "file not found: " << medical << endl;
    }
    for (int i = 0; i < medics.size(); i++)
    {
        out << i + 1 << " id: " << medics[i].id << endl
            << " Name: " << medics[i].name << endl
            << "Quantity: " << medics[i].quantity << endl
            << " Price: " << medics[i].price << endl;
    }
    out.close();
    cout << " Medicines Saved to File " << medical << endl
         << endl;
}
int main()
{
    while (true)
    {
        int value;
        cout << " 1. for add madicines: " << endl;
        cout << " 2. for search medicines: " << endl;
        cout << " 3. for delete medicines: " << endl;
        cout << " 4. for for show all medicines: " << endl;
        cout << " 5. for for save medicines to file: " << endl;
        cout << " 6. for exit from program: " << endl;
        cout << " type Here:";
        cin >> value;
        switch (value)
        {
            system("cls");
        case 1:
        {
            addval();
            break;
        } // case 1
        case 2:
        {
            system("cls");
            search();
            break;
        } // case 1
        case 3:
        {
            system("cls");
            del();
            break;
        } // case 3
        case 4:
        {
            system("cls");
            show();
            break;
        } // case 4
        case 5:
        {
            save(medics, "C:/Users/mdazi/Downloads/medicoc++proje.txt");
        } // case 5
        case 6:
        {
            exit(0);
        }
        default:
        {
            system("cls");
            cout << "Invalid Input";
        }
        } // switch
    } // while
    return 0;
} // main
