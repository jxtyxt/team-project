#pragma once
#include "Entities.h"
#include <string>
#include <vector>

namespace orders {
    extern std::vector<Order> items;
    void load(const std::string& path);
    void save(const std::string& path);
    void run();
    void createOrder();
    void findByCustomer();
}