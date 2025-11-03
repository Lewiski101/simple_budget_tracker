#include "Expense.h"

Expense::Expense(int id, double amount, std::string category, std::string date, std::string description) :
    id(id),
    amount(amount),
    category(category),
    date(date),
    description(description) {
}