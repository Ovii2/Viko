#include <iostream>
#include <fstream>
#include <string>
#include <format>
#include <locale>
#include <limits>

#include "MenuItem.h"

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

using namespace std;

const int MAX_PORTIONS = 50;
const double VAT_RATE = 0.21;

bool checkUserNumberInput() {
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Įveskite skaičių!\n";
        return false;
    }
    return true;
}

void printTitle(ostream &out, string title) {
    out << '\n';
    out << string(20, '-') << title << string(20, '-') << "\n";
}

void showMenu(MenuItem *menuList, int itemCount) {
    printTitle(cout, "Sveiki atvykę į restoraną \"Doroklės masyvas\"");
    for (int i = 0; i < itemCount; ++i) {
        cout << format("{:>2}. {:<40}{:>6.2f}€\n", i + 1, menuList[i].getName(), menuList[i].getPrice());
    }
    cout << format("\nĮveskite patiekalo numerį (1–{}) ir porcijų skaičių.\n", itemCount);
    cout << "Užsakymui baigti įveskite 0.\n";
    cout << "\n";
}

MenuItem *getData(string filename, int &itemCount) {
    ifstream fin(filename);

    if (!fin.is_open()) {
        cout << "Nepavyko atidaryti failo\n";
        return nullptr;
    }

    string header;
    getline(fin, header);
    if (!fin) {
        cout << "Meniu failas tuščias\n";
        return nullptr;
    }

    int count = 0;
    string line;
    while (getline(fin, line)) {
        if (!line.empty()) {
            ++count;
        }
    }

    if (count == 0) {
        cout << "Meniu neturi patiekalų\n";
        return nullptr;
    }

    MenuItem *menuList = new MenuItem[count];

    fin.clear();
    fin.seekg(0);
    getline(fin, header);

    for (int i = 0; i < count; ++i) {
        string name;
        double price;
        getline(fin >> ws, name, ',');
        fin >> price;
        if (!fin || price <= 0) {
            cout << format("Klaidingi meniu duomenys {} eilutėje\n", i + 2);
            delete[] menuList;
            return nullptr;
        }
        menuList[i].setName(name);
        menuList[i].setPrice(price);
    }

    itemCount = count;
    return menuList;
}

int readDishNumber(int itemCount) {
    int dishNumber = 0;
    while (true) {
        cout << "Patiekalo numeris: ";
        cin >> dishNumber;
        if (!checkUserNumberInput()) {
            continue;
        }
        if (dishNumber < 0 || dishNumber > itemCount) {
            cout << format("Neteisingas patiekalo numeris. Leistinas intervalas: 0–{}\n", itemCount);
            continue;
        }
        return dishNumber;
    }
}

int readPortions() {
    int portions = 0;
    while (true) {
        cout << "Porcijų skaičius: ";
        cin >> portions;
        if (!checkUserNumberInput()) {
            continue;
        }
        if (portions < 1 || portions > MAX_PORTIONS) {
            cout << format("Neteisingas porcijų kiekis. Leistinas intervalas: 1–{}\n", MAX_PORTIONS);
            continue;
        }
        return portions;
    }
}

void takeOrder(MenuItem *menuList, int itemCount, int *portions) {
    while (true) {
        int dishNumber = readDishNumber(itemCount);
        if (dishNumber == 0) {
            cout << "Užsakymas baigtas.\n";
            break;
        }
        int amount = readPortions();
        portions[dishNumber - 1] += amount;
        cout << format("Pridėta: {} × {}\n", amount, menuList[dishNumber - 1].getName());
    }
}

bool hasOrder(int *portions, int itemCount) {
    for (int i = 0; i < itemCount; ++i) {
        if (portions[i] > 0) {
            return true;
        }
    }
    return false;
}

void outputReceipt(ostream &out, MenuItem *menuList, int itemCount, int *portions,
                   double subtotal, double vat, double total) {
    double vatPercent = VAT_RATE * 100;
    printTitle(out, "SĄSKAITA");

    for (int i = 0; i < itemCount; ++i) {
        if (portions[i] == 0) {
            continue;
        }
        double lineSum = portions[i] * menuList[i].getPrice();
        out << format("{:>4} {:<36}{:>7.2f}€\n", format("{} ×", portions[i]), menuList[i].getName(), lineSum);
    }
    out << "\n";
    out << format("{:<41}{:>7.2f}€\n", "Tarpinė suma", subtotal);
    out << format("{:<41}{:>7.2f}€\n", format("Mokesčiai ({:.0f}%)", vatPercent), vat);
    out << format("{:<41}{:>7.2f}€\n", "Galutinė suma", total);
    out << "\n";
}

bool printCheck(MenuItem *menuList, int itemCount, int *portions) {
    double subtotal = 0;
    for (int i = 0; i < itemCount; ++i) {
        subtotal += portions[i] * menuList[i].getPrice();
    }
    double vat = subtotal * VAT_RATE;
    double total = subtotal + vat;
    outputReceipt(cout, menuList, itemCount, portions, subtotal, vat, total);
    ofstream fout("receipt.txt");
    if (!fout.is_open()) {
        return false;
    }
    outputReceipt(fout, menuList, itemCount, portions, subtotal, vat, total);
    return fout ? true : false;
}

int main() {
    locale::global(locale("en_US.UTF-8"));

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    int itemCount = 0;
    MenuItem *menuList = getData("menu.txt", itemCount);

    if (menuList == nullptr) {
        return 1;
    }

    int *portions = new int[itemCount]();

    showMenu(menuList, itemCount);
    takeOrder(menuList, itemCount, portions);

    if (!hasOrder(portions, itemCount)) {
        cout << "Užsakymas tuščias, sąskaita nesudaroma.\n";
    } else if (!printCheck(menuList, itemCount, portions)) {
        cout << "Nepavyko išsaugoti sąskaitos į failą receipt.txt\n";
    } else {
        cout << "Sąskaita sėkmingai išsaugota į receipt.txt\n";
    }

    delete[] portions;
    delete[] menuList;
    return 0;
}
