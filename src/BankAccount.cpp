#include "BankAccount.h"
#include <stdexcept>
#include <utility>

BankAccount::BankAccount(int number, std::string holder, double openingBalance, double rate)
    : accountNumber_(number), holder_(std::move(holder)), balance_(openingBalance), annualRate_(rate), withdrawalsThisMonth_(0) {
    if (holder_.empty()) throw std::invalid_argument("Account holder name cannot be empty.");
    if (openingBalance < 0) throw std::invalid_argument("Opening balance cannot be negative.");
    if (rate < 0 || rate > 1) throw std::invalid_argument("Annual rate must be between 0 and 1 (0% to 100%).");
}
int BankAccount::accountNumber() const noexcept { return accountNumber_; }
const std::string& BankAccount::holder() const noexcept { return holder_; }
double BankAccount::balance() const noexcept { return balance_; }
double BankAccount::annualRate() const noexcept { return annualRate_; }
int BankAccount::withdrawalsThisMonth() const noexcept { return withdrawalsThisMonth_; }
void BankAccount::restoreMonthlyWithdrawalCount(int count) {
    if (count < 0) throw std::invalid_argument("Withdrawal count cannot be negative.");
    withdrawalsThisMonth_ = count;
}
void BankAccount::setHolder(const std::string& holder) {
    if (holder.empty()) throw std::invalid_argument("Account holder name cannot be empty.");
    holder_ = holder;
}
void BankAccount::setAnnualRate(double rate) {
    if (rate < 0 || rate > 1) throw std::invalid_argument("Annual rate must be between 0 and 1 (0% to 100%).");
    annualRate_ = rate;
}
void BankAccount::validatePositiveAmount(double amount) const {
    if (amount <= 0) throw std::invalid_argument("Amount must be greater than zero.");
}
void BankAccount::deposit(double amount) {
    validatePositiveAmount(amount);
    balance_ += amount;
}
double BankAccount::monthlyProcess() {
    const double interest = balance_ * annualRate_ / 12.0;
    balance_ += interest;
    withdrawalsThisMonth_ = 0;
    return interest;
}
