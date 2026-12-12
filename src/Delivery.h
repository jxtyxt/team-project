#pragma once
#include "Entities.h"
#include <string>
#include <vector>

namespace delivery {
    extern std::vector<Delivery> items;
    void load(const std::string& path);
    void save(const std::string& path);
    void run();
}