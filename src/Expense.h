#pragma once

#include <string>

class Expense {
public:
    int id;
    double amount;
    std::string category;
    std::string date; // YYYY-MM-DD
    std::string description;

    Expense(int id, double amount, std::string category, std::string date, std::string description);
};
