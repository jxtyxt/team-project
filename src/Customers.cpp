#include "Customers.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

namespace customers
{
    vector<Customer> items;

    void load(const string& path)
    {
        items.clear();
        ifstream Fin;
        Fin.open(path);

        if (!Fin)
        {
            return;
        }

        string stroka;
        getline(Fin, stroka);

        while (getline(Fin, stroka))
        {
            if (stroka.empty())
            {
                continue;
            }

            stringstream potok(stroka);
            Customer client;
            char cherta;

            potok >> client.id >> cherta;
            getline(potok, client.name, '|');
            getline(potok, client.phone, '|');
            getline(potok, client.address, '|');

            items.push_back(client);
        }
        Fin.close();
    }

    void save(const string& path)
    {
        ofstream Fout;
        Fout.open(path);

        if (!Fout)
        {
            return;
        }

        Fout << "id|name|phone|address\n";

        for (int i = 0; i < items.size(); i++)
        {
            Fout << items[i].id << "|" << items[i].name << "|" << items[i].phone << "|" << items[i].address << "\n";
        }
        Fout.close();
    }

    int findIdByName(const string& name)
    {
        for (int i = 0; i < items.size(); i++)
        {
            if (items[i].name == name)
            {
                return items[i].id;
            }
        }
        return -1;
    }

    void run()
    {
        while (true)
        {
            cout << "\n--- УПРАВЛЕНИЕ КЛИЕНТАМИ ---\n";
            cout << "1. Список всех клиентов\n";
            cout << "2. Добавить нового клиента\n";
            cout << "3. Найти клиента по ФИО\n";
            cout << "0. Назад в главное меню\n";
            cout << "Выберите действие: ";

            int vibor;
            cin >> vibor;
            cin.ignore();

            if (vibor == 0)
            {
                break;
            }
            else if (vibor == 1)
            {
                if (items.empty())
                {
                    cout << "Список клиентов пуст.\n";
                }
                else
                {
                    for (int i = 0; i < items.size(); i++)
                    {
                        cout << "ID: " << items[i].id << " | ФИО: " << items[i].name
                             << " | Телефон: " << items[i].phone
                             << " | Адрес: " << items[i].address << "\n";
                    }
                }
            }
            else if (vibor == 2)
            {
                Customer newclient;
                if (items.empty())
                {
                    newclient.id = 1;
                }
                else
                {
                    newclient.id = items[items.size() - 1].id + 1;
                }

                cout << "Введите Имя и Фамилию: ";
                getline(cin, newclient.name);
                cout << "Введите телефон: ";
                getline(cin, newclient.phone);
                cout << "Введите адрес: ";
                getline(cin, newclient.address);

                items.push_back(newclient);
                cout << "Клиент успешно добавлен!\n";
            }
            else if (vibor == 3)
            {
                cout << "Введите ФИО (или часть имени) для поиска: ";
                string poisk;
                getline(cin, poisk);

                bool nayden = false;

                for (int i = 0; i < items.size(); i++)
                {
                    size_t pos = items[i].name.find(poisk);
                    if (pos != string::npos)
                    {
                        cout << "Найден -> ID: " << items[i].id
                             << " | ФИО: " << items[i].name
                             << " | Телефон: " << items[i].phone
                             << " | Адрес: " << items[i].address << "\n";
                        nayden = true;
                    }
                }

                if (!nayden)
                {
                    cout << "Клиент не найден.\n";
                }
            }
            else
            {
                cout << "Неверный пункт меню.\n";
            }
        }
    }
}