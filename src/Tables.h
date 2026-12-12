#pragma once
#include "Entities.h"
#include <string>
#include <vector>

namespace tables {
    extern std::vector<Table> items;
    void load(const std::string& path);
    void save(const std::string& path);
    void run();
    void showHall();
    bool isTableOccupied(const std::string& label);
}