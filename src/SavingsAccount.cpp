#include "SavingsAccount.h"
#include <stdexcept>
#include <utility>

SavingsAccount::SavingsAccount(int number, std::string holder, double openingBalance, double rate)
    : BankAccount(number, std::move(holder), openingBalance, rate) {}
std::string SavingsAccount::type() const { return "Savings"; }
void SavingsAccount::withdraw(double amount) {
    validatePositiveAmount(amount);
    if (amount > balance_) throw std::runtime_error("Insufficient funds.");
    balance_ -= amount;
    ++withdrawalsThisMonth_;
}
double SavingsAccount::monthlyProcess() {
    const double requestedFee = withdrawalsThisMonth_ > 4 ? withdrawalsThisMonth_ - 4 : 0.0;
    const double fee = requestedFee < balance_ ? requestedFee : balance_;
    balance_ -= fee;
    const double interest = BankAccount::monthlyProcess();
    return interest - fee;
}
