#include "Customers.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

namespace customers 
{
    //выделение памяти под общий вектор клиентов
    vector <Customer> items;

    // функция загрузки баз клиентов
    void load(const string& path)
    {
        items.clear(); // очистка старого списка в памяти(избегаем дублежа)
        ifstream Fin;
        Fin.open(path);

        if (!Fin) 
        {
            return; // если файл отсутстствует выходим без ошибки
        }

        string stroka;
        getline(Fin, stroka); // пропукаем первую строку (id|name|phone|address) 

        while (getline(Fin, stroka))
        {
            if (stroka.empty())
            {
                continue; // пропускаем пустые строки в файле
            }

            stringstream potok(stroka);
            Customer client;
                char cherta;

                // считаем числовой id, в char забираем разделитель '|', и читаем все до этого разделителя
                potok >> client.id >> cherta;
                getline(potok, client.name, '|');
                getline(potok, client.phone, '|');
                getline(potok, client.address, '|');

                items.push_back(client);
            }
            Fin.close();    
        }
    }

    // функция сохранения актуального списка клиентов в файл
    void save(const string& path)
    {
        ofstream Fout;
        Fout.open(path)

        if (!Fout) 
        {
            return;
        }

        Fout << "id|name|phone|address\n"; // возращение шапки таблицы

        for (int i = 0; i < items.size(); i++)
        {
            Fout << items[i].id << "|" << items[i].name << "|" << items[i].phone << "|" << items[i].address << "\n" ;
        }
        Fout.close();
    }

     // функция поиска id клиента по ФИО
    int findIdByName(const string& name)
    {
        for (int i = 0; i < items.size(); i++)
        {
            if(items[i].name == name)
            {
                return items[i].id;
            }
        }
        return -1; //если цикл прошел и никого не нашел, возвращаем -1 (клиент не найден)
    }

    // функция консольного меню для 
    void run()
    {
        while(true)
        {
            cout <<"\n--- УПРАВЛЕНИЕ КЛИЕНТАМИ ---\n";
            cout <<"1. Список всех клиентов\n";
            cout <<"2. Добавить нового клиента\n";
            cout <<"3. Найти клиента по ФИО\n";
            cout <<"0. Назад в главное меню\n";
            cout <<"Выберите действие:";

            int vibor;
            cin >> vibor;
            cin.ignore(); // убираем символы enter, чтобы следующие getline не работал в пустую

            if vibor == 0
            {
                break;
            }

             else if (vibor == 1)
             {
                if (items.empty())
                {
                    cout << "Список клиентов пуст.\n"
                }
             }
             
             else 
             {
                 for (int i = 0; i < items.size(); i++)
                 {
                    cout << "ID: " << items[i].id << "|ФИО:" << items[i].name << "|Телефон:" << items[i].phone << "|Адрес:" << items[i].address << "\n" ;
                 }
             }

            // автоматически генерируем след. id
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

                bool nayden = false; // если нашелся хотя бы один клиент

                for (int i = 0; i < items.size(); i++)
                {
                int pos = items[i].name.find(poisk); // метод find возвращает индекс подстроки (>=0) 
                    if (pos >= 0)
                    {
                    cout << "Найден -> ID: " << items[i].id << " | ФИО: " << items[i].name << " | Телефон: " << items[i].phone << " | Адрес: " << items[i].address << "\n";
                    nayden = true;
                    }
                }

                if(!nayden)
                {
                    cout << "Клиент не найден.\n";
                }

                else
                {
                    cout << "Неверный пункт меню.\n";
                }
             }
        }
    }
}
