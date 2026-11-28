#include "CheckingAccount.h"
#include <stdexcept>
#include <utility>

CheckingAccount::CheckingAccount(int number, std::string holder, double openingBalance, double rate)
    : BankAccount(number, std::move(holder), openingBalance, rate) {}
std::string CheckingAccount::type() const { return "Checking"; }
void CheckingAccount::withdraw(double amount) {
    validatePositiveAmount(amount);
    if (amount > balance_) throw std::runtime_error("Insufficient funds.");
    balance_ -= amount;
    ++withdrawalsThisMonth_;
}
double CheckingAccount::monthlyProcess() {
    const double requestedFee = 5.0 + withdrawalsThisMonth_ * 0.10;
    const double fee = requestedFee < balance_ ? requestedFee : balance_;
    balance_ -= fee;
    const double interest = BankAccount::monthlyProcess();
    return interest - fee;
}
