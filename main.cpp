#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <limits>
#include <chrono>
#include <ctime>
// #include <Python.h>

class Account {
    
private:
    std::string name;
    long long accNumber;
    std::string type;  // Using std::string for account type
    double balance = 0;  // Changed to double for consistent financial representation
    std::vector<std::string> transactions;

    // Helper function to get current time as a string
    std::string getCurrentTime() const {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);
        return std::ctime(&time); // Convert to string
    }

public:
    void setValues() {
        std::cout << "Enter name: ";
        std::cin.ignore();
        std::getline(std::cin, name);
        
        std::cout << "Enter Account number (numeric only): ";
        while (!(std::cin >> accNumber)) {
            std::cin.clear(); // Clear the error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard invalid input
            std::cout << "Invalid input. Enter a numeric Account number: ";
        }

        std::cout << "Enter Account type: ";
        std::cin >> type;

        std::cout << "Enter Balance (non-negative): ";
        while (!(std::cin >> balance) || balance < 0) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter a non-negative numeric Balance: ";
        }
    }

    void showData() const {
        std::cout << "\nAccount Information:\n";
        std::cout << "Name: " << name << "\n";
        std::cout << "Account No: " << accNumber << "\n";
        std::cout << "Account Type: " << type << "\n";
        std::cout << "Balance: $" << balance << "\n";
    }

    void deposit() {
        double amount;
        std::cout << "\nEnter amount to be deposited: $";
        while (!(std::cin >> amount) || amount <= 0) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid deposit amount. Enter a positive value: $";
        }
        balance += amount;
        transactions.push_back("Deposited $" + std::to_string(amount) + " on " + getCurrentTime());
    }

    void withdraw() {
        double amount;
        std::cout << "\nEnter amount to be withdrawn: $";
        while (!(std::cin >> amount) || amount <= 0 || amount > balance) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (amount <= 0) {
                std::cout << "Invalid withdrawal amount. Please enter a positive value: $";
            } else {
                std::cout << "Insufficient funds. Enter an amount up to $" << balance << ": $";
            }
        }
        balance -= amount;
        transactions.push_back("Withdrawn $" + std::to_string(amount) + " on " + getCurrentTime());
    }

    void viewTransactions() const {
        if (transactions.empty()) {
            std::cout << "\nNo transactions available.\n";
            return;
        }
        
        std::cout << "\nTransaction History:\n";
        for (const auto& transaction : transactions) {
            std::cout << transaction;
        }
    }
};

int main() {
    //  Py_Initialize();
    Account userAccount;
    int choice;

    const int SET_ACCOUNT = 1;
    const int SHOW_ACCOUNT = 2;
    const int DEPOSIT = 3;
    const int WITHDRAW = 4;
    const int VIEW_TRANSACTIONS = 5;
    const int EXIT = 6;

    while (true) {
        // Display menu
        std::cout << "\nATM Management System\n";
        std::cout << SET_ACCOUNT << ". Set account details\n";
        std::cout << SHOW_ACCOUNT << ". Show account information\n";
        std::cout << DEPOSIT << ". Deposit money\n";
        std::cout << WITHDRAW << ". Withdraw money\n";
        std::cout << VIEW_TRANSACTIONS << ". View transaction history\n";
        std::cout << EXIT << ". Exit\n";
        
        // Get user choice
        std::cout << "Enter your choice: ";
        
        while (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Please enter a number: ";
        }

        try {
            switch (choice) {
                case SET_ACCOUNT:
                    userAccount.setValues();
                    break;
                case SHOW_ACCOUNT:
                    userAccount.showData();
                    break;
                case DEPOSIT:
                    userAccount.deposit();
                    break;
                case WITHDRAW:
                    userAccount.withdraw();
                    break;
                case VIEW_TRANSACTIONS:
                    userAccount.viewTransactions();
                    break;
                case EXIT:
                    std::cout << "Thank you for using the ATM. Goodbye!\n";
                    return 0;
                default:
                    std::cout << "Invalid choice. Please try again.\n";
            }
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << '\n';
        }
    }
    // Py_Finalize();
}