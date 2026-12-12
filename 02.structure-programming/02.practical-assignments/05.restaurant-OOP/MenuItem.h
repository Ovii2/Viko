#ifndef INC_05_RESTAURANT_OOP_MENUITEM_H
#define INC_05_RESTAURANT_OOP_MENUITEM_H

#include <string>

using namespace std;

class MenuItem {
private:
    string menuItem;
    double menuPrice = 0;

public:
    MenuItem() {
    }

    MenuItem(string name, double price) {
        menuItem = name;
        setPrice(price);
    }

    string getName() const {
        return menuItem;
    }

    double getPrice() const {
        return menuPrice;
    }

    void setName(string name) {
        menuItem = name;
    }

    void setPrice(double price) {
        if (price <= 0) {
            return;
        }
        menuPrice = price;
    }
};

#endif //INC_05_RESTAURANT_OOP_MENUITEM_H
