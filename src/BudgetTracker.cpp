#include "BudgetTracker.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <map>
#include <algorithm>

void BudgetTracker::addExpense(double amount, std::string category, std::string date, std::string description) {
    expenses.push_back(Expense(nextId++, amount, category, date, description));
}

void BudgetTracker::removeExpense(int id) {
    expenses.erase(std::remove_if(expenses.begin(), expenses.end(),
        [id](const Expense& e){ return e.id == id; }), expenses.end());
}

void BudgetTracker::viewAllExpenses() {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << std::setw(5) << std::left << "ID" // Added ID column
              << std::setw(10) << std::left << "Amount"
              << std::setw(15) << std::left << "Category"
              << std::setw(12) << std::left << "Date"
              << std::setw(30) << std::left << "Description" << std::endl;
    std::cout << "----------------------------------------------------------------------------------" << std::endl; // Adjusted separator length
    for (const auto& expense : expenses) {
        std::cout << std::setw(5) << std::left << expense.id // Display ID
                  << std::setw(10) << std::left << expense.amount
                  << std::setw(15) << std::left << expense.category
                  << std::setw(12) << std::left << expense.date
                  << std::setw(30) << std::left << expense.description << std::endl;
    }
}

void BudgetTracker::monthlySummary(const std::string& yearMonth) {
    double total = 0.0;
    int count = 0;

    std::cout << "Monthly Summary for " << yearMonth << std::endl;
    std::cout << "---------------------------" << std::endl;

    for (const auto& expense : expenses) {
        if (expense.date.substr(0, 7) == yearMonth) {
            total += expense.amount;
            count++;
        }
    }

    std::cout << "Total Expenses: " << total << std::endl;
    std::cout << "Number of Expenses: " << count << std::endl;
}

void BudgetTracker::categorySummary() {
    std::map<std::string, double> categoryTotals;

    std::cout << "Category Summary" << std::endl;
    std::cout << "---------------------------" << std::endl;

    for (const auto& expense : expenses) {
        categoryTotals[expense.category] += expense.amount;
    }

    std::vector<std::pair<std::string, double>> sortedTotals(categoryTotals.begin(), categoryTotals.end());
    std::sort(sortedTotals.begin(), sortedTotals.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });

    for (const auto& total : sortedTotals) {
        std::cout << total.first << ": " << total.second << std::endl;
    }
}

void BudgetTracker::searchExpenses(const std::string& keyword) {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << std::setw(10) << std::left << "Amount"
              << std::setw(15) << std::left << "Category"
              << std::setw(12) << std::left << "Date"
              << std::setw(30) << std::left << "Description" << std::endl;
    std::cout << "-------------------------------------------------------------------------" << std::endl;

    for (const auto& expense : expenses) {
        if (expense.category.find(keyword) != std::string::npos ||
            expense.description.find(keyword) != std::string::npos) {
            std::cout << std::setw(10) << std::left << expense.amount
                      << std::setw(15) << std::left << expense.category
                      << std::setw(12) << std::left << expense.date
                      << std::setw(30) << std::left << expense.description << std::endl;
        }
    }
}

void BudgetTracker::saveData(const std::string& filename) {
    std::ofstream file("simple_budget_tracker/" + filename);
    if (file.is_open()) {
        for (const auto& expense : expenses) {
            file << expense.amount << "|"
                 << expense.category << "|"
                 << expense.date << "|"
                 << expense.description << std::endl;
        }
        file.close();
        std::cout << "Data saved to " << filename << std::endl;
    } else {
        std::cerr << "Unable to open file for saving: " << filename << std::endl;
    }
}

void BudgetTracker::loadData(const std::string& filename) {
    std::ifstream file("simple_budget_tracker/" + filename);
    if (file.is_open()) {
        expenses.clear();
        std::string line;
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string amountStr, category, date, description;

            std::getline(ss, amountStr, '|');
            std::getline(ss, category, '|');
            std::getline(ss, date, '|');
            std::getline(ss, description, '|');

            try {
                double amount = std::stod(amountStr);
                // Pass the nextId to the Expense constructor and then increment it
                expenses.push_back(Expense(nextId, amount, category, date, description));
                nextId++;
            } catch (const std::invalid_argument& e) {
                std::cerr << "Error parsing amount: " << e.what() << std::endl;
            }
        }
        file.close();
        std::cout << "Data loaded from " << filename << std::endl;
    } else {
        std::cerr << "Unable to open file for loading: " << filename << std::endl;
    }
}