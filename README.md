# Budget Tracker

## Project Description
A simple console-based budget tracker application that allows users to add expenses, view expenses, generate monthly and category summaries, search expenses, and save/load data to a file.

## How to Run
1.  Compile the code using a C++ compiler (e.g., g++).
2.  Run the executable.

## Installation/Build Steps (for g++)
```bash
g++ simple_budget_tracker/src/main.cpp simple_budget_tracker/src/Expense.cpp simple_budget_tracker/src/BudgetTracker.cpp -o budget_tracker
```

## User Interaction Examples
```
=============================
       BUDGET TRACKER
=============================
1) Add Expense
2) View All Expenses
3) Monthly Summary
4) Category Summary
5) Search Expenses
6) Save Data
7) Load Data
0) Exit
Enter choice: 1
Enter amount: 50.00
Enter category: Food
Enter date (YYYY-MM-DD): 2024-01-15
Enter description: Lunch with colleagues
```

## File Format
The data is saved in a text file (`expenses.db`) with the following format:
```
amount|category|date|description
```
Example:
```
450.0|Food|2025-02-01|Pizza lunch
200.0|Transport|2025-02-02|Matatu fare
```

## Error Handling Philosophy
The application handles errors such as invalid numeric input and file access errors. It provides informative messages to the user and re-prompts for input when necessary.

## Example Summaries
### Monthly Summary
```
Monthly Summary for 2024-01
---------------------------
Total Expenses: 750.00
Number of Expenses: 5
```

### Category Summary
```
Category Summary
---------------------------
Food: 450.00
Transport: 200.00
Entertainment: 100.00
```

## Screenshots (ASCII mockups)
(Add ASCII mockups of the application's interface here)

## Contribution Guide
(Add contribution guidelines here)
