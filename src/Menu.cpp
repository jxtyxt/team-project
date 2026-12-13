#include "Menu.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace menu {

std::vector<MenuItem> items;

static std::string priceText(double price) {
    int cents = static_cast<int>(price * 100 + 0.5);
    std::string text = std::to_string(cents / 100) + ".";
    if (cents % 100 < 10) text += "0";
    text += std::to_string(cents % 100);
    return text;
}

void load(const std::string& path) {
    items.clear();
    std::ifstream file(path);
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream stream(line);
        std::string id, name, category, price, available;
        if (!std::getline(stream, id, '|')) continue;
        if (!std::getline(stream, name, '|')) continue;
        if (!std::getline(stream, category, '|')) continue;
        if (!std::getline(stream, price, '|')) continue;
        if (!std::getline(stream, available, '|')) continue;

        MenuItem item;
        try {
            item.id = std::stoi(id);
            item.price = std::stod(price);
        } catch (...) {
            continue;
        }
        item.name = name;
        item.category = category;
        item.available = (!available.empty() && available[0] == '1');
        items.push_back(item);
    }
}

void save(const std::string& path) {
    std::ofstream file(path);
    for (const MenuItem& item : items) {
        file << item.id << "|" << item.name << "|" << item.category << "|"
             << priceText(item.price) << "|" << (item.available ? 1 : 0) << "\n";
    }
}

void listByCategory() {
    if (items.empty()) {
        std::cout << "Меню пусто\n";
        return;
    }

    std::vector<std::string> categories;
    for (const MenuItem& item : items) {
        bool found = false;
        for (const std::string& category : categories) {
            if (category == item.category) found = true;
        }
        if (!found) categories.push_back(item.category);
    }

    for (const std::string& category : categories) {
        std::cout << "\n=== " << category << " ===\n";
        for (const MenuItem& item : items) {
            if (item.category != category) continue;
            std::cout << "  " << item.id << ". " << item.name
                      << " - " << priceText(item.price);
            if (!item.available) std::cout << " (нет в наличии)";
            std::cout << "\n";
        }
    }
}

void run() {
    load("data/menu.txt");
    listByCategory();
}

}
