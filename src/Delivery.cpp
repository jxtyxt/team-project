#include "Delivery.h"
#include "Orders.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

namespace delivery {

vector<Delivery> items;

void load(const string& path) {
    items.clear();
    ifstream file(path);
    if (!file.is_open()) {
        return;
    }
    string line;
    if (!getline(file, line)) {
        return;
    }
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        stringstream ss(line);
        string part;
        Delivery d;
        getline(ss, part, '|');
        d.id = stoi(part);
        getline(ss, part, '|');
        d.orderId = stoi(part);
        getline(ss, d.courier, '|');
        getline(ss, d.address, '|');
        getline(ss, d.status, '|');
        items.push_back(d);
    }
    file.close();
}

void save(const string& path) {
    ofstream file(path);
    if (!file.is_open()) {
        return;
    }
    file << "id|orderId|courier|address|status\n";
    for (int i = 0; i < (int)items.size(); i++) {
        file << items[i].id << "|" << items[i].orderId << "|"
             << items[i].courier << "|" << items[i].address << "|"
             << items[i].status << endl;
    }
    file.close();
}

void showAll() {
    if (items.empty()) {
        cout << "Доставок пока нет.\n";
        return;
    }
    for (int i = 0; i < (int)items.size(); i++) {
        cout << "Доставка " << items[i].id
             << ", заказ " << items[i].orderId
             << ", курьер " << items[i].courier
             << ", адрес " << items[i].address
             << ", статус " << items[i].status << endl;
    }
}

void assignCourier() {
    int orderId;
    cout << "Номер заказа: ";
    if (!(cin >> orderId)) {
        cin.clear();
        string skip;
        getline(cin, skip);
        cout << "Некорректный ввод.\n";
        return;
    }
    cin.ignore();

    int orderIndex = -1;
    for (int i = 0; i < (int)orders::items.size(); i++) {
        if (orders::items[i].id == orderId) {
            orderIndex = i;
            break;
        }
    }
    if (orderIndex == -1) {
        cout << "Заказ с номером " << orderId << " не найден.\n";
        return;
    }
    if (orders::items[orderIndex].type != "Доставка") {
        cout << "Заказ #" << orderId << " оформлен не на доставку, курьер не требуется.\n";
        return;
    }

    Delivery d;
    int nextId = 1;
    for (int i = 0; i < (int)items.size(); i++) {
        if (items[i].id >= nextId) {
            nextId = items[i].id + 1;
        }
    }
    d.id = nextId;
    d.orderId = orderId;

    cout << "Имя курьера: ";
    getline(cin, d.courier);
    cout << "Адрес: ";
    getline(cin, d.address);

    d.status = "Курьер назначен";
    items.push_back(d);

    orders::items[orderIndex].courier = d.courier;
    orders::items[orderIndex].address = d.address;
    orders::items[orderIndex].status = "В работе";

    cout << "Курьер назначен! Доставка #" << d.id << "\n";
}

void changeStatus() {
    int id;
    cout << "Номер доставки: ";
    if (!(cin >> id)) {
        cin.clear();
        string skip;
        getline(cin, skip);
        cout << "Некорректный ввод.\n";
        return;
    }

    for (int i = 0; i < (int)items.size(); i++) {
        if (items[i].id == id) {
            cout << "1 - В пути\n";
            cout << "2 - Доставлена\n";
            cout << "0 - Отмена\n";
            int choice;
            cin >> choice;

            if (choice == 1) {
                items[i].status = "В пути";
                for (int j = 0; j < (int)orders::items.size(); j++) {
                    if (orders::items[j].id == items[i].orderId) {
                        orders::items[j].status = "В работе";
                        break;
                    }
                }
            } else if (choice == 2) {
                items[i].status = "Доставлена";
                for (int j = 0; j < (int)orders::items.size(); j++) {
                    if (orders::items[j].id == items[i].orderId) {
                        orders::items[j].status = "Завершён";
                        break;
                    }
                }
            } else if (choice == 0) {
                cout << "Отмена.\n";
                return;
            } else {
                cout << "Неверный пункт.\n";
                return;
            }

            cout << "Статус изменён!\n";
            return;
        }
    }
    cout << "Доставка не найдена!\n";
}

void run() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n=== МОДУЛЬ ДОСТАВКИ ===\n";
        cout << "1 - Показать доставки\n";
        cout << "2 - Назначить курьера\n";
        cout << "3 - Сменить статус\n";
        cout << "0 - Назад\n";
        cout << "Выбор: ";

        if (!(cin >> choice)) {
            cin.clear();
            string skip;
            getline(cin, skip);
            cout << "Некорректный ввод.\n";
            continue;
        }
        cin.ignore();

        if (choice == 1) showAll();
        else if (choice == 2) assignCourier();
        else if (choice == 3) changeStatus();
        else if (choice == 0) cout << "Выход...\n";
        else cout << "Неверный пункт.\n";
    }
}

}