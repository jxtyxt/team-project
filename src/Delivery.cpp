 #include "Delivery.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

namespace delivery {

vector<Delivery> items; //список всех доставок

//читаем доставки из файла
void load(const string& path) {
    items.clear();
    ifstream file(path);
    string line;
    while (getline(file, line)) { //берём файл по одной строке
        stringstream ss(line);
        string part;
        Delivery d;
        getline(ss, part, '|'); //читаем до палочки
        d.id = stoi(part);
        getline(ss, part, '|');
        d.orderId = stoi(part);
        getline(ss, d.courier, '|');
        getline(ss, d.address, '|');
        getline(ss, d.status, '|');
        items.push_back(d); //доставка в конец списка
    }
    file.close();
}

//записываем доставки в файл
void save(const string& path) {
    ofstream file(path);
    for (int i = 0; i < items.size(); i++) {
        file << items[i].id << "|" << items[i].orderId << "|"
             << items[i].courier << "|" << items[i].address << "|"
             << items[i].status << endl;
    }
    file.close();
}

//показать все
void showAll() {
    for (int i = 0; i < items.size(); i++) {
        cout << "Доставка " << items[i].id
             << ", заказ " << items[i].orderId
             << ", курьер " << items[i].courier
             << ", адрес " << items[i].address
             << ", статус " << items[i].status << endl;
    }
}

//нвзначить курьера на заказ
void assignCourier() {
    Delivery d;
    d.id = items.size() + 1; //новый номер доставки

    cout << "Номер заказа: ";
    cin >> d.orderId;
    cin.ignore(); //убираем энтер после числа
    cout << "Имя курьера: ";
    getline(cin, d.courier);
    cout << "Адрес: ";
    getline(cin, d.address);

    d.status = "Курьер назначен";
    items.push_back(d);
    cout << "Курьер назначен!" << endl;
}

//сменить статус доставки
void changeStatus() {
    int id;
    cout << "Номер доставки: ";
    cin >> id;

    for (int i = 0; i < items.size(); i++) { //ищет в списке
        if (items[i].id == id) { //нашли доставку
            cout << "1 - В пути" << endl;
            cout << "2 - Доставлена" << endl;
            int choice;
            cin >> choice;
            if (choice == 1) items[i].status = "В пути";
            if (choice == 2) items[i].status = "Доставлена";
            cout << "Статус изменён!" << endl;
            return;
        }
    }
    cout << "Доставка не найдена!" << endl;
}

//меню доставки
void run() {
    int choice = -1;
    while (choice != 0) {
        cout << "1 - Показать доставки" << endl;
        cout << "2 - Назначить курьера" << endl;
        cout << "3 - Сменить статус" << endl;
        cout << "0 - Назад" << endl;
        cin >> choice;

        if (choice == 1) showAll();
        if (choice == 2) assignCourier();
        if (choice == 3) changeStatus();
    }
}
}