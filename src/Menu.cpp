#include "Menu.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

namespace menu {

vector<MenuItem> items;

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
        string token;
        MenuItem m;

        if (getline(ss, token, '|')) m.id = stoi(token);
        if (getline(ss, token, '|')) m.name = token;
        if (getline(ss, token, '|')) m.category = token;
        if (getline(ss, token, '|')) m.price = stod(token);
        if (getline(ss, token, '|')) m.available = (token == "1");

        items.push_back(m);
    }
    file.close();
}

void save(const string& path) {
    ofstream file(path);
    if (!file.is_open()) {
        return;
    }
    file << "id|name|category|price|available\n";
    for (int i = 0; i < (int)items.size(); i++) {
        file << items[i].id << "|"
             << items[i].name << "|"
             << items[i].category << "|"
             << items[i].price << "|"
             << (items[i].available ? 1 : 0) << "\n";
    }
    file.close();
}

void listByCategory() {
    if (items.empty()) {
        cout << "Меню пусто.\n";
        return;
    }

    vector<string> categories;
    for (int i = 0; i < (int)items.size(); i++) {
        bool found = false;
        for (int j = 0; j < (int)categories.size(); j++) {
            if (categories[j] == items[i].category) {
                found = true;
                break;
            }
        }
        if (!found) {
            categories.push_back(items[i].category);
        }
    }

    for (int c = 0; c < (int)categories.size(); c++) {
        cout << "\n=== " << categories[c] << " ===\n";
        for (int i = 0; i < (int)items.size(); i++) {
            if (items[i].category == categories[c]) {
                cout << "[" << items[i].id << "] "
                     << items[i].name
                     << " — " << items[i].price << " руб.";
                if (!items[i].available) {
                    cout << " (нет в наличии)";
                }
                cout << "\n";
            }
        }
    }
}

void addItem() {
    MenuItem m;
    int nextId = 1;
    for (int i = 0; i < (int)items.size(); i++) {
        if (items[i].id >= nextId) {
            nextId = items[i].id + 1;
        }
    }
    m.id = nextId;

    cout << "Название блюда: ";
    getline(cin, m.name);
    cout << "Категория (Салаты/Супы/Горячее/Напитки/Десерты): ";
    getline(cin, m.category);

    cout << "Цена: ";
    if (!(cin >> m.price)) {
        cin.clear();
        string skip;
        getline(cin, skip);
        cout << "Некорректная цена. Отмена.\n";
        return;
    }
    cin.ignore();

    m.available = true;
    items.push_back(m);
    cout << "Блюдо добавлено с ID " << m.id << "\n";
}

void toggleAvailable() {
    int id;
    cout << "ID блюда: ";
    if (!(cin >> id)) {
        cin.clear();
        string skip;
        getline(cin, skip);
        cout << "Некорректный ввод.\n";
        return;
    }
    for (int i = 0; i < (int)items.size(); i++) {
        if (items[i].id == id) {
            items[i].available = !items[i].available;
            cout << "Блюдо \"" << items[i].name << "\" теперь "
                 << (items[i].available ? "доступно" : "недоступно") << "\n";
            return;
        }
    }
    cout << "Блюдо не найдено.\n";
}

void run() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n=== МЕНЮ ===\n";
        cout << "1. Показать меню по категориям\n";
        cout << "2. Добавить блюдо\n";
        cout << "3. Скрыть / показать блюдо\n";
        cout << "0. Назад\n";
        cout << "Выбор: ";

        if (!(cin >> choice)) {
            cin.clear();
            string skip;
            getline(cin, skip);
            cout << "Некорректный ввод.\n";
            continue;
        }
        cin.ignore();

        if (choice == 1) listByCategory();
        else if (choice == 2) addItem();
        else if (choice == 3) toggleAvailable();
        else if (choice == 0) cout << "Выход...\n";
        else cout << "Неверный пункт.\n";
    }
}

}