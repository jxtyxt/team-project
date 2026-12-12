#pragma once
#include <string>
#include <vector>

struct MenuItem {
    int         id = 0;
    std::string name;
    std::string category;
    double      price = 0.0;
    bool        available = true;
};

struct Table {
    int         id = 0;
    std::string label;
    int         seats = 0;
    std::string status;
};

struct Customer {
    int         id = 0;
    std::string name;
    std::string phone;
    std::string address;
};

struct Order {
    int         id = 0;
    int         customerId = 0;
    std::string tableLabel;
    std::string type;
    std::string status;
    std::string itemIds;
    double      total = 0.0;
    std::string createdAt;
    std::string courier;
    std::string address;
};

struct Delivery {
    int         id = 0;
    int         orderId = 0;
    std::string courier;
    std::string address;
    std::string status;
};