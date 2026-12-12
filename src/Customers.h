#pragma once
#include "Entities.h"
#include <string>
#include <vector>

namespace customers {
    extern std::vector<Customer> items;
    void load(const std::string& path);
    void save(const std::string& path);
    void run();
    int findIdByName(const std::string& name);
}