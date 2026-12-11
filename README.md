# Cafe App

C++17, без ООП, данные в data/*.txt, разделитель |.

## Сборка

    cmake -B build
    cmake --build build
    ./build/cafe_app

## Модули

- src/Entities.h  — общие struct
- src/Menu.*      — меню
- src/Tables.*    — столики
- src/Customers.* — покупатели
- src/Orders.*    — заказы
- src/Delivery.*  — доставка
- src/main.cpp    — диспетчер
