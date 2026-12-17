#include "Tables.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

namespace tables {
    vector<Table> items;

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
            if (line.empty()) continue;
            stringstream ss(line);
            string idStr, label, seatsStr, status;
            getline(ss, idStr, '|');
            getline(ss, label, '|');
            getline(ss, seatsStr, '|');
            getline(ss, status);
            if (!idStr.empty() && !label.empty() && !seatsStr.empty() && !status.empty()) {
                Table t;
                t.id = stoi(idStr);
                t.label = label;
                t.seats = stoi(seatsStr);
                t.status = status;
                items.push_back(t);
            }
        }
        file.close();
    }

    void save(const string& path) {
        ofstream file(path);
        if (!file.is_open()) {
            return;
        }
        file << "id|label|seats|status\n";
        for (int i = 0; i < (int)items.size(); i++) {
            file << items[i].id << "|"
                 << items[i].label << "|"
                 << items[i].seats << "|"
                 << items[i].status << "\n";
        }
        file.close();
    }

    bool isTableOccupied(const string& label) {
        for (int i = 0; i < (int)items.size(); i++) {
            if (items[i].label == label) {
                return items[i].status != "free";
            }
        }
        return false;
    }

    void showHall() {
        cout << "\n================ СХЕМА ЗАЛА ================\n";
        cout << "      A      B      C      D      E      F      G\n";
        cout << "  +------+------+------+------+------+------+------+\n";
        for (int r = 1; r <= 7; r++) {
            cout << r << " |";
            for (char c = 'A'; c <= 'G'; c++) {
                string code = to_string(r) + c;
                int foundIndex = -1;
                for (int i = 0; i < (int)items.size(); i++) {
                    if (items[i].label == code) {
                        foundIndex = i;
                        break;
                    }
                }
                if (foundIndex == -1) {
                    cout << "      |";
                } else if (items[foundIndex].status == "free") {
                    cout << " " << items[foundIndex].label << ":" << items[foundIndex].seats << " |";
                } else {
                    cout << " " << items[foundIndex].label << ":X |";
                }
            }
            cout << "\n  +------+------+------+------+------+------+------+\n";
        }
        cout << "Обозначения: 1A:4 - свободно (мест), 2B:X - занято, пусто - проход\n";
    }

    void run() {
        string path = "data/tables.txt";
        if (items.empty()) {
            load(path);
        }
        int choice = -1;
        while (choice != 0) {
            cout << "\n--- СТОЛИКИ ---\n";
            cout << "1. Показать схему зала\n";
            cout << "2. Список столиков\n";
            cout << "3. Занять / освободить столик\n";
            cout << "4. Проверить статус столика\n";
            cout << "0. Выход\n";
            cout << "Выбор: ";

            if (!(cin >> choice)) {
                cin.clear();
                string skip;
                getline(cin, skip);
                cout << "Некорректный ввод.\n";
                continue;
            }

            if (choice == 1) {
                showHall();
            } else if (choice == 2) {
                if (items.empty()) {
                    cout << "Столиков нет.\n";
                } else {
                    for (int i = 0; i < (int)items.size(); i++) {
                        cout << items[i].id << ". Столик " << items[i].label
                             << " (" << items[i].seats << " мест) - " << items[i].status << "\n";
                    }
                }
            } else if (choice == 3) {
                string code;
                cout << "Введите код столика (например, 2B): ";
                cin >> code;
                bool found = false;
                for (int i = 0; i < (int)items.size(); i++) {
                    if (items[i].label == code) {
                        if (items[i].status == "free") {
                            items[i].status = "busy";
                        } else {
                            items[i].status = "free";
                        }
                        save(path);
                        cout << "Новый статус: " << items[i].status << "\n";
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    cout << "Столик не найден.\n";
                }
            } else if (choice == 4) {
                string code;
                cout << "Введите код столика: ";
                cin >> code;
                if (isTableOccupied(code)) {
                    cout << "Столик занят.\n";
                } else {
                    cout << "Столик свободен (или не существует).\n";
                }
            } else if (choice == 0) {
                cout << "Выход...\n";
            } else {
                cout << "Неверный пункт.\n";
            }
        }
    }
}