#ifndef BANKCORE_BANKACCOUNT_H
#define BANKCORE_BANKACCOUNT_H

#include <string>

class BankAccount {
public:
    BankAccount(int accountNumber, std::string holder, double openingBalance, double annualRate);
    virtual ~BankAccount() = default;

    int accountNumber() const noexcept;
    const std::string& holder() const noexcept;
    double balance() const noexcept;
    double annualRate() const noexcept;
    int withdrawalsThisMonth() const noexcept;
    void restoreMonthlyWithdrawalCount(int count);

    void setHolder(const std::string& holder);
    void setAnnualRate(double rate);
    virtual std::string type() const = 0;
    virtual void deposit(double amount);
    virtual void withdraw(double amount) = 0;
    virtual double monthlyProcess();

protected:
    void validatePositiveAmount(double amount) const;
    int accountNumber_;
    std::string holder_;
    double balance_;
    double annualRate_;
    int withdrawalsThisMonth_;
};

#endif
