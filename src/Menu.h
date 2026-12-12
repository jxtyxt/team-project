#pragma once
#include "Entities.h"
#include <string>
#include <vector>

namespace menu {
    extern std::vector<MenuItem> items;
    void load(const std::string& path);
    void save(const std::string& path);
    void run();
    void listByCategory();
}