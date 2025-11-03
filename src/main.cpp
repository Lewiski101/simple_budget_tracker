#include <iostream>
#include <string> // Include string for std::string
#include "BudgetTracker.h"

int main() {
    BudgetTracker tracker;
    int choice;

    do {
        // ANSI escape codes for colors
        const std::string YELLOW = "\033[33m"; 
        const std::string RESET = "\033[0m";

        std::cout << YELLOW << "=============================" << RESET << std::endl;
        std::cout << YELLOW << "       BUDGET TRACKER" << RESET << std::endl;
        std::cout << YELLOW << "=============================" << RESET << std::endl;
        std::cout << "1) Add Expense" << std::endl;
        std::cout << "2) View All Expenses" << std::endl;
        std::cout << "3) Monthly Summary" << std::endl;
        std::cout << "4) Category Summary" << std::endl;
        std::cout << "5) Search Expenses" << std::endl;
        std::cout << "6) Save Data" << std::endl;
        std::cout << "7) Load Data" << std::endl;
        std::cout << "8) Remove Expense" << std::endl; // New option for removing expenses
        std::cout << "0) Exit" << std::endl;
        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                double amount;
                std::string category, date, description;

                std::cout << "Enter amount: ";
                std::cin >> amount;
                std::cin.ignore(); 

                std::cout << "Enter category: ";
                std::getline(std::cin, category);

                std::cout << "Enter date (YYYY-MM-DD): ";
                std::getline(std::cin, date);

                std::cout << "Enter description: ";
                std::getline(std::cin, description);

                tracker.addExpense(amount, category, date, description);
                break;
            }
            case 2:
                tracker.viewAllExpenses();
                break;
            case 3: {
                std::string yearMonth;
                std::cout << "Enter year and month (YYYY-MM): ";
                std::cin >> yearMonth;
                tracker.monthlySummary(yearMonth);
                break;
            }
            case 4:
                tracker.categorySummary();
                break;
            case 5: {
                std::string keyword;
                std::cout << "Enter keyword: ";
                std::cin >> keyword;
                tracker.searchExpenses(keyword);
                break;
            }
            case 6:
                tracker.saveData("data/expenses.db");
                break;
            case 7:
                tracker.loadData("data/expenses.db");
                break;
            case 8: { // Handle remove expense
                int id;
                std::cout << "Enter the ID of the expense to remove: ";
                std::cin >> id;
                tracker.removeExpense(id);
                break;
            }
            case 0:
                std::cout << "Exiting..." << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    } while (choice != 0);

    return 0;
}