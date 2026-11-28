#ifndef BANKCORE_BANKMANAGER_H
#define BANKCORE_BANKMANAGER_H

#include "BankAccount.h"
#include <memory>
#include <string>
#include <vector>

struct Transaction {
    std::string timestamp;
    int accountNumber;
    std::string kind;
    double amount;
    double resultingBalance;
    std::string note;
};

class BankManager {
public:
    BankManager(std::string accountsFile, std::string transactionsFile);
    void load();
    void save() const;
    int createAccount(const std::string& type, const std::string& holder, double openingBalance, double annualRate);
    bool closeAccount(int accountNumber);
    BankAccount* findAccount(int accountNumber);
    const BankAccount* findAccount(int accountNumber) const;
    const std::vector<std::unique_ptr<BankAccount>>& accounts() const;
    const std::vector<Transaction>& transactions() const;
    void deposit(int accountNumber, double amount);
    void withdraw(int accountNumber, double amount);
    void transfer(int fromAccount, int toAccount, double amount);
    double processMonth(int accountNumber);
    void updateHolder(int accountNumber, const std::string& newHolder);
    void updateRate(int accountNumber, double newRate);
    std::vector<Transaction> historyFor(int accountNumber) const;

private:
    std::string accountsFile_;
    std::string transactionsFile_;
    int nextAccountNumber_ = 100001;
    std::vector<std::unique_ptr<BankAccount>> accounts_;
    std::vector<Transaction> transactions_;
    void record(int accountNumber, const std::string& kind, double amount, double balance, const std::string& note = "");
    void saveTransactions() const;
};

#endif
