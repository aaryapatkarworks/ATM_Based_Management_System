#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <limits>
// #include <pybind11/pybind11.h>

class Account {
private:
    std::string name;
    long long accNumber;
    std::string type;
    double balance = 0;
    std::vector<std::string> transactions;

public:
    Account(const std::string& name, long long accNumber, const std::string& type, double balance)
        : name(name), accNumber(accNumber), type(type), balance(balance) {}

    void deposit(double amount) {
        balance += amount;
        transactions.push_back("Deposited $" + std::to_string(amount));
    }

    void withdraw(double amount) {
        if (amount > balance) throw std::runtime_error("Insufficient funds.");
        balance -= amount;
        transactions.push_back("Withdrawn $" + std::to_string(amount));
    }

    void showData() const {
        std::cout << "Name: " << name << "\nAccount No: " << accNumber
                  << "\nAccount type: " << type << "\nBalance: $" << balance << std::endl;
    }

    void showTransactions() const {
        std::cout << "Transaction History for Account No " << accNumber << ":\n";
        for (const auto& transaction : transactions) {
            std::cout << transaction << std::endl;
        }
    }

    const std::string& getName() const { return name; }
    long long getAccNumber() const { return accNumber; }
    
    double getBalance() const { return balance; } // Added method to access balance
};

class Bank {
private:
    std::vector<Account> accounts;

public:
    void addAccount(const Account& account) {
        accounts.push_back(account);
    }

    Account* findAccountByName(const std::string& name) {
        for (auto& account : accounts) {
            if (account.getName() == name) {
                return &account;
            }
        }
        return nullptr; // Not found
    }

    Account* findAccountByNumber(long long accNumber) {
        for (auto& account : accounts) {
            if (account.getAccNumber() == accNumber) {
                return &account;
            }
        }
        return nullptr; // Not found
    }

    void showAllAccounts() const {
        for (const auto& account : accounts) {
            account.showData();
            std::cout << "------------------------\n";
        }
    }
};

// Binding code
// PYBIND11_MODULE(atm_system, m) {
//     py::class_<Account>(m, "Account")
//         .def(py::init<const std::string&, long long, const std::string&, double>())
//         .def("deposit", &Account::deposit)
//         .def("withdraw", &Account::withdraw)
//         .def("getBalance", &Account::getBalance);

//     py::class_<Bank>(m, "Bank")
//         .def(py::init<>())
//         .def("addAccount", &Bank::addAccount)
//         .def("findAccountByNumber", &Bank::findAccountByNumber);
// }



int main() {
    Bank bank;
    int choice;

    while (true) {
        std::cout << "\nATM Management System\n";
        std::cout << "1. Add account\n";
        std::cout << "2. Show all accounts\n";
        std::cout << "3. Search by account name\n";
        std::cout << "4. Deposit money\n";
        std::cout << "5. Withdraw money\n";
        std::cout << "6. View transaction history\n";
        std::cout << "7. Exit\n";
        std::cout << "Enter your choice: ";

        while (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Please enter a number: ";
        }

        switch (choice) {
            case 1: {
                // Input for new account
                std::string name, type;
                long long accNumber;
                double balance;

                std::cout << "Enter name: ";
                std::cin.ignore();
                std::getline(std::cin, name);
                
                std::cout << "Enter Account number: ";
                while (!(std::cin >> accNumber)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid input. Enter a numeric Account number: ";
                }

                std::cout << "Enter Account type: ";
                std::cin >> type;

                std::cout << "Enter Balance: ";
                while (!(std::cin >> balance) || balance < 0) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid input. Enter a non-negative numeric Balance: ";
                }

                bank.addAccount(Account(name, accNumber, type, balance));
                break;
            }
            case 2:
                bank.showAllAccounts();
                break;
            case 3: {
                // Search by account name
                std::string name;
                std::cout << "Enter account name to search: ";
                std::cin.ignore();
                getline(std::cin, name);
                
                Account* account = bank.findAccountByName(name);
                if (account) {
                    account->showData();
                } else {
                    std::cout << "Account not found.\n";
                }
                break;
            }
            case 4: { // Deposit money
                long long accNumber;
                double amount;

                std::cout << "Enter Account Number to deposit into: ";
                while (!(std::cin >> accNumber)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid input. Enter a numeric Account number: ";
                }

                Account* account = bank.findAccountByNumber(accNumber);
                if (account) {
                    std::cout << "Enter amount to deposit: $";
                    while (!(std::cin >> amount) || amount <= 0) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cout << "Invalid deposit amount. Enter a positive value: $";
                    }
                    account->deposit(amount);
                    std::cout << "$" << amount << " deposited successfully.\n";
                } else {
                    std::cout << "Account not found.\n";
                }
                break;
            }
            case 5: { // Withdraw money
                long long accNumber;
                double amount;

                std::cout << "Enter Account Number to withdraw from: ";
                while (!(std::cin >> accNumber)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid input. Enter a numeric Account number: ";
                }

                Account* account = bank.findAccountByNumber(accNumber);
                if (account) {
                    std::cout << "Enter amount to withdraw: $";
                    while (!(std::cin >> amount) || amount <= 0 || amount > account->getBalance()) { 
                        if (amount > account->getBalance()) 
                            throw std::runtime_error("Insufficient funds.");
                        // Validation messages
                        // Similar to above.
                    }
                    account->withdraw(amount);
                    std::cout << "$" << amount << " withdrawn successfully.\n";   
                 } else { 
                     // Corrected cout statements with standard quotes
                     std::
                     cout<< "Account not found."<<std::
                     endl; 
                 } 
                 break; 
             } 
             case 6:{ // View transaction history 
                 long long accNumber; 
                 // Corrected cout statements with standard quotes
                 std::cout<< "Enter Account Number to view transactions:" ; 
                 while(!(std::
                 cin>>accNumber)){ 
                     std::cin.clear(); 
                     std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n'); 
                     std::cout<< "Invalid input. Enter a numeric Account number:" ; 
                 } 

                 Account* account = bank.findAccountByNumber(accNumber); 
                 if(account){ 
                     account->showTransactions(); 
                 } else { 
                     std::cout<< "Account not found."<<std::endl; 
                 } 
                 break; 
             } 
             case 7:
                 std::cout<< "Thank you for using the ATM. Goodbye!" ; 
                 return 0; 
             default:
                 std::cout<< "Invalid choice. Please try again." ; 
         } 
     } 
}