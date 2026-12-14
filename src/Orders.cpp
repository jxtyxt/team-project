#include "Orders.h"
#include "Menu.h"
#include "Customers.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

namespace orders {
    vector<Order> items;

    // формирование чека в текстовый файл
    void printReceiptToFile(const Order& ord, const string& clientName, const vector<MenuItem>& selectedDishes) {
        //файл чеков с флагом ios::app (append — дозапись в конец файла, не стирая старые чеки)
        ofstream out("data/receipts.txt", ios::app);
        if (!out.is_open()) {
            cout << "Не удалось открыть файл чеков data/receipts.txt\n";
            return;
        }

        out << "==========================================\n";
        out << "              КАССОВЫЙ ЧЕК #" << ord.id << "\n";
        out << "==========================================\n";
        out << "Дата и время: " << ord.createdAt << "\n";
        out << "Заказчик:     " << clientName << " (ID: " << ord.customerId << ")\n";
        out << "Способ:       " << ord.type << "\n";
        if (ord.type == "Доставка") {
            out << "Адрес:        " << ord.address << "\n";
        } else {
            out << "Столик:       " << ord.tableLabel << "\n";
        }
        out << "------------------------------------------\n";

        for (size_t i = 0; i < selectedDishes.size(); ++i) {
            out << (i + 1) << ". " << selectedDishes[i].name
                << " .......... " << selectedDishes[i].price << " руб.\n";
        }

        out << "------------------------------------------\n";
        out << "ИТОГО:        " << ord.total << " руб.\n";
        out << "Статус:       " << ord.status << "\n";
        out << "==========================================\n\n";
    }
//загрузка заказов из orders.txt
    void load(const string& path) {
        items.clear(); //чистим список заказов перед загрузкой, чтобы не было дублей
        ifstream file(path);
        if (!file.is_open()) {
            return;
        }

        string line;
        //пропускаем строку с названиями столбцов
        if (!getline(file, line)) {
            return;
        }

        while (getline(file, line)) {
            if (line.empty()) {
                continue;
            }

            stringstream ss(line); //превращаем строку в поток, чтобы разрезать по '|'
            string token; //для одного фрагмента
            Order ord; //пустая структура одного заказа

            if (getline(ss, token, '|')) ord.id = stoi(token); //текст в целое число (int)
            if (getline(ss, token, '|')) ord.customerId = stoi(token);
            if (getline(ss, token, '|')) ord.tableLabel = token;
            if (getline(ss, token, '|')) ord.type = token;
            if (getline(ss, token, '|')) ord.status = token;
            if (getline(ss, token, '|')) ord.itemIds = token;
            if (getline(ss, token, '|')) ord.total = stod(token); //текст в дробное число (double)

            if (getline(ss, token, '|')) ord.createdAt = token;
            if (getline(ss, token, '|')) ord.courier = token;
            if (getline(ss, token, '|')) ord.address = token;

            items.push_back(ord);
        }
    }
//сохранение заказов в orders.txt
    void save(const string& path) {
        ofstream file(path);
        if (!file.is_open()) {
            cout << "Ошибка записи в файл: " << path << "\n";
            return;
        }

        file << "id|customerId|tableLabel|type|status|itemIds|total|createdAt|courier|address\n";

        for (size_t i = 0; i < items.size(); ++i) {
            file << items[i].id << "|"
                 << items[i].customerId << "|"
                 << items[i].tableLabel << "|"
                 << items[i].type << "|"
                 << items[i].status << "|"
                 << items[i].itemIds << "|"
                 << items[i].total << "|"
                 << items[i].createdAt << "|"
                 << items[i].courier << "|"
                 << items[i].address << "\n";
        }
    }
//создание заказа и подсчет суммы
    void createOrder() {
        Order newOrd;
//максID
        int nextId = 1;
        for (size_t i = 0; i < items.size(); ++i) {
            if (items[i].id >= nextId) {
                nextId = items[i].id + 1;
            }
        }
        newOrd.id = nextId;

        cin.ignore(); //очищаем буфер ввода перед getline
        cout << "Введите ФИО клиента: ";
        string clientName;
        getline(cin, clientName);

        int clientId = customers::findIdByName(clientName); //из Customers.h
        if (clientId == -1) {
            cout << "Клиент не найден в базе, оформляем как гостя (ID = 0).\n";
            newOrd.customerId = 0;
        } else {
            newOrd.customerId = clientId;
            cout << "Клиент найден в базе (ID = " << newOrd.customerId << ").\n";
        }

        cout << "Выберите формат (1 - В зале, 2 - Доставка): ";
        int formatChoice;
        cin >> formatChoice;
        cin.ignore();

        if (formatChoice == 2) {
            newOrd.type = "Доставка";
            newOrd.tableLabel = "-";
            cout << "Укажите адрес доставки: ";
            getline(cin, newOrd.address);
        } else {
            newOrd.type = "В зале";
            newOrd.address = "-";
            cout << "Укажите номер/метку столика: ";
            getline(cin, newOrd.tableLabel);
        }

        cout << "Введите дату и время (например, 14.12.2026 17:00): ";
        getline(cin, newOrd.createdAt);

        cout << "\n--- ДОСТУПНЫЕ ПОЗИЦИИ МЕНЮ ---\n";
        for (size_t i = 0; i < menu::items.size(); ++i) {
            if (menu::items[i].available) { //проверяем флаг наличия блюда
                cout << "[" << menu::items[i].id << "] "
                     << menu::items[i].name << " (" << menu::items[i].category << ") — "
                     << menu::items[i].price << " руб.\n";
            }
        }

        vector<MenuItem> selectedDishes;  //временный список блюд для печати чека
        newOrd.total = 0.0;
        newOrd.itemIds = "";

        cout << "\nВводите ID блюд для добавления в заказ (0 — завершить выбор):\n";
        while (true) {
            int dishId;
            cout << "ID блюда: ";
            if (!(cin >> dishId)) { //защита от ввода букв вместо числа
                cin.clear();
                string skip;
                getline(cin, skip);
                cout << "Некорректный ввод, введите число.\n";
                continue;
            }
            if (dishId == 0) {
                break;
            }

            bool exists = false;
            for (size_t i = 0; i < menu::items.size(); ++i) {
                if (menu::items[i].id == dishId) {
                    exists = true;
                    if (!menu::items[i].available) {
                        cout << "Блюдо временно недоступно для заказа.\n";
                    } else {
                        selectedDishes.push_back(menu::items[i]);
                        newOrd.total += menu::items[i].price;

                        if (!newOrd.itemIds.empty()) {
                            newOrd.itemIds += ",";
                        }
                        newOrd.itemIds += to_string(dishId);

                        cout << "+ Добавлено: " << menu::items[i].name
                             << " | Сумма заказа: " << newOrd.total << " руб.\n";
                    }
                    break;
                }
            }
            if (!exists) {
                cout << "Блюдо с ID " << dishId << " не найдено.\n";
            }
        }

        if (selectedDishes.empty()) {
            cout << "Ни одно блюдо не выбрано. Создание заказа отменено.\n";
            return;
        }

        newOrd.status = "Новый";
        newOrd.courier = "-";

        items.push_back(newOrd);
        printReceiptToFile(newOrd, clientName, selectedDishes);

        cout << "\nЗаказ #" << newOrd.id << " оформлен! Итого: " << newOrd.total << " руб.\n";
        cout << "Чек записан в data/receipts.txt.\n";
    }
//поиск заказов по ФИО клиента
    void findByCustomer() {
        cin.ignore();
        cout << "Введите ФИО клиента для поиска заказов: ";
        string fullName;
        getline(cin, fullName);

        int clientId = customers::findIdByName(fullName);
        if (clientId == -1) {
            cout << "Клиент \"" << fullName << "\" не найден.\n";
            return;
        }

        bool hasOrders = false;
        cout << "\n--- СПИСОК ЗАКАЗОВ: " << fullName << " (ID: " << clientId << ") ---\n";
        for (size_t i = 0; i < items.size(); ++i) {
            if (items[i].customerId == clientId) {
                cout << "Заказ #" << items[i].id
                     << " | Дата: " << items[i].createdAt
                     << " | Тип: " << items[i].type
                     << " | Блюда (ID): " << items[i].itemIds
                     << " | Итого: " << items[i].total << " руб."
                     << " | Статус: " << items[i].status << "\n";
                hasOrders = true;
            }
        }

        if (!hasOrders) {
            cout << "У данного клиента ещё нет заказов.\n";
        }
    }

    void run() {
        int action = -1;
        while (action != 0) {
            cout << "\n=== МОДУЛЬ ЗАКАЗОВ ===\n";
            cout << "1. Список всех заказов\n";
            cout << "2. Оформить новый заказ и чек\n";
            cout << "3. Поиск заказов по ФИО клиента\n";
            cout << "0. Вернуться в главное меню\n";
            cout << "Ваш выбор: ";

            if (!(cin >> action)) {
                cin.clear();
                string wrong;
                getline(cin, wrong);
                cout << "Ошибка: введите номер пункта меню.\n";
                continue;
            }

            if (action == 1) {
                if (items.empty()) {
                    cout << "Заказов пока нет.\n";
                } else {
                    for (size_t i = 0; i < items.size(); ++i) {
                        cout << "Заказ #" << items[i].id
                             << " | Клиент ID: " << items[i].customerId
                             << " | Тип: " << items[i].type

                             //сокращённый if/else: если тип "Доставка" — выводим адрес, иначе — номер столика
                             << " | Место/Адрес: " << (items[i].type == "Доставка" ? items[i].address : items[i].tableLabel)
                            
                             << " | Сумма: " << items[i].total << " руб."
                             << " | Статус: " << items[i].status << "\n";
                    }
                }
            } else if (action == 2) {
                createOrder();
            } else if (action == 3) {
                findByCustomer();
            } else if (action == 0) {
                cout << "Выход из модуля заказов...\n";
            } else {
                cout << "Неизвестная команда.\n";
            }
        }
    }
}