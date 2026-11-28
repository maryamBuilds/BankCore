#include "BankManager.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

namespace {
void clearInput() { std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); }
int readInt(const std::string& prompt) {
    int value;
    while (true) { std::cout << prompt; if (std::cin >> value) { clearInput(); return value; } clearInput(); std::cout << "Please enter a valid whole number.\n"; }
}
double readDouble(const std::string& prompt) {
    double value;
    while (true) { std::cout << prompt; if (std::cin >> value && value >= 0) { clearInput(); return value; } clearInput(); std::cout << "Please enter a valid non-negative number.\n"; }
}
std::string readLine(const std::string& prompt) { std::string value; std::cout << prompt; std::getline(std::cin, value); return value; }
void pause() { std::cout << "\nPress Enter to continue..."; std::cin.get(); }
void printAccount(const BankAccount& a) {
    std::cout << std::left << std::setw(12) << a.accountNumber() << std::setw(24) << a.holder()
              << std::setw(12) << a.type() << std::right << std::fixed << std::setprecision(2)
              << std::setw(14) << a.balance() << std::setw(12) << a.annualRate() * 100 << "%\n";
}
void listAccounts(const BankManager& bank) {
    if (bank.accounts().empty()) { std::cout << "No accounts have been created yet.\n"; return; }
    std::cout << std::left << std::setw(12) << "Account No." << std::setw(24) << "Account Holder"
              << std::setw(12) << "Type" << std::right << std::setw(14) << "Balance" << std::setw(13) << "Rate\n";
    std::cout << std::string(75, '-') << '\n';
    for (const auto& a : bank.accounts()) printAccount(*a);
}
void showHistory(const BankManager& bank, int number) {
    const auto history = bank.historyFor(number);
    if (history.empty()) { std::cout << "No transactions found.\n"; return; }
    std::cout << "\n" << std::left << std::setw(20) << "Date/time" << std::setw(19) << "Transaction"
              << std::right << std::setw(12) << "Amount" << std::setw(14) << "Balance" << "  Note\n";
    for (const auto& tx : history)
        std::cout << std::left << std::setw(20) << tx.timestamp << std::setw(19) << tx.kind
                  << std::right << std::setw(12) << std::fixed << std::setprecision(2) << tx.amount
                  << std::setw(14) << tx.resultingBalance << "  " << tx.note << '\n';
}
void menu() {
    std::cout << "\n==============================================\n"
              << "                 BANKCORE\n"
              << "        Banking Management System\n"
              << "==============================================\n"
              << "1.  Open a new account\n2.  View all accounts\n3.  View account details\n"
              << "4.  Deposit funds\n5.  Withdraw funds\n6.  Transfer funds\n"
              << "7.  View transaction history\n8.  Update account information\n"
              << "9.  Apply monthly processing\n10. Close an account\n0.  Save and exit\n"
              << "----------------------------------------------\n";
}
}

int main() {
    BankManager bank("data/accounts.txt", "data/transactions.txt");
    try { bank.load(); } catch (const std::exception& e) { std::cerr << "Warning: " << e.what() << '\n'; }
    std::cout << "BankCore | Educational Banking Simulation\n";
    bool running = true;
    while (running) {
        menu();
        const int choice = readInt("Select an option: ");
        try {
            switch (choice) {
            case 1: {
                std::cout << "\n1. Savings\n2. Checking\n";
                const int typeChoice = readInt("Account type: ");
                const std::string type = typeChoice == 1 ? "Savings" : typeChoice == 2 ? "Checking" : "";
                if (type.empty()) { std::cout << "Invalid account type.\n"; break; }
                const std::string holder = readLine("Account holder name: ");
                const double opening = readDouble("Opening balance: ");
                const double rate = readDouble("Annual interest rate (e.g. 0.05 for 5%): ");
                const int number = bank.createAccount(type, holder, opening, rate);
                std::cout << "Account created successfully. Account number: " << number << '\n';
                break;
            }
            case 2: listAccounts(bank); break;
            case 3: {
                const int number = readInt("Account number: "); const auto* a = bank.findAccount(number);
                if (!a) std::cout << "Account not found.\n";
                else { std::cout << "\nAccount number: " << a->accountNumber() << "\nHolder: " << a->holder()
                    << "\nType: " << a->type() << "\nBalance: " << std::fixed << std::setprecision(2) << a->balance()
                    << "\nAnnual rate: " << a->annualRate() * 100 << "%\nWithdrawals this month: " << a->withdrawalsThisMonth() << '\n'; }
                break;
            }
            case 4: bank.deposit(readInt("Account number: "), readDouble("Deposit amount: ")); std::cout << "Deposit completed.\n"; break;
            case 5: bank.withdraw(readInt("Account number: "), readDouble("Withdrawal amount: ")); std::cout << "Withdrawal completed.\n"; break;
            case 6: { const int from = readInt("From account: "); const int to = readInt("To account: "); const double amount = readDouble("Transfer amount: "); bank.transfer(from, to, amount); std::cout << "Transfer completed.\n"; break; }
            case 7: showHistory(bank, readInt("Account number: ")); break;
            case 8: {
                const int number = readInt("Account number: ");
                if (!bank.findAccount(number)) { std::cout << "Account not found.\n"; break; }
                std::cout << "1. Update holder name\n2. Update annual interest rate\n";
                const int option = readInt("Choose: ");
                if (option == 1) bank.updateHolder(number, readLine("New account holder name: "));
                else if (option == 2) bank.updateRate(number, readDouble("New annual rate (e.g. 0.05): "));
                else std::cout << "Invalid option.\n";
                break;
            }
            case 9: { const int number = readInt("Account number: "); const double net = bank.processMonth(number); std::cout << "Monthly processing complete. Net adjustment: " << std::fixed << std::setprecision(2) << net << '\n'; break; }
            case 10: { const int number = readInt("Account number to close: "); if (bank.closeAccount(number)) std::cout << "Account closed.\n"; else std::cout << "Account not found.\n"; break; }
            case 0: bank.save(); running = false; std::cout << "Data saved. Goodbye.\n"; break;
            default: std::cout << "Please select a listed option.\n";
            }
        } catch (const std::exception& e) { std::cout << "Operation failed: " << e.what() << '\n'; }
        if (running) pause();
    }
    return 0;
}
