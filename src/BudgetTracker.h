#pragma once

#include <vector>
#include <string>
#include "Expense.h"

class BudgetTracker {
public:
    std::vector<Expense> expenses;
    int nextId = 1; // Initialize nextId

    void addExpense(double amount, std::string category, std::string date, std::string description);
    void removeExpense(int id); // Function to remove expense by ID
    void viewAllExpenses();
    void monthlySummary(const std::string& yearMonth);
    void categorySummary();
    void searchExpenses(const std::string& keyword);
    void saveData(const std::string& filename);
    void loadData(const std::string& filename);
};