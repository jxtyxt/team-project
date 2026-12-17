#include "Menu.h"
#include "Tables.h"
#include "Customers.h"
#include "Orders.h"
#include "Delivery.h"
#include <iostream>

int main() {
    menu::load("data/menu.txt");
    tables::load("data/tables.txt");
    customers::load("data/customers.txt");
    orders::load("data/orders.txt");
    delivery::load("data/delivery.txt");

    while (true) {
        std::cout << "\n=== КАФЕ ===\n"
                  << "1. Меню\n2. Столики\n3. Заказы\n"
                  << "4. Покупатели\n5. Доставка\n0. Выход\n> ";
        int c;
        if (!(std::cin >> c)) break;
        std::cin.ignore();

        if (c == 0) break;
        else if (c == 1) menu::run();
        else if (c == 2) tables::run();
        else if (c == 3) orders::run();
        else if (c == 4) customers::run();
        else if (c == 5) delivery::run();
    }

    menu::save("data/menu.txt");
    tables::save("data/tables.txt");
    customers::save("data/customers.txt");
    orders::save("data/orders.txt");
    delivery::save("data/delivery.txt");

    return 0;
}