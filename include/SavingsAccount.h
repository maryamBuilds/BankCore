#ifndef BANKCORE_SAVINGSACCOUNT_H
#define BANKCORE_SAVINGSACCOUNT_H
#include "BankAccount.h"

class SavingsAccount final : public BankAccount {
public:
    SavingsAccount(int accountNumber, std::string holder, double openingBalance, double annualRate);
    std::string type() const override;
    void withdraw(double amount) override;
    double monthlyProcess() override;
};
#endif
