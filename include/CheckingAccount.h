#ifndef BANKCORE_CHECKINGACCOUNT_H
#define BANKCORE_CHECKINGACCOUNT_H
#include "BankAccount.h"

class CheckingAccount final : public BankAccount {
public:
    CheckingAccount(int accountNumber, std::string holder, double openingBalance, double annualRate);
    std::string type() const override;
    void withdraw(double amount) override;
    double monthlyProcess() override;
};
#endif
