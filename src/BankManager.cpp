#include "BankManager.h"
#include "SavingsAccount.h"
#include "CheckingAccount.h"
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
std::string nowText() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &time);
#else
    localtime_r(&time, &tm);
#endif
    std::ostringstream out;
    out << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return out.str();
}
}

BankManager::BankManager(std::string accountsFile, std::string transactionsFile)
    : accountsFile_(std::move(accountsFile)), transactionsFile_(std::move(transactionsFile)) {}

void BankManager::load() {
    accounts_.clear();
    transactions_.clear();
    std::ifstream in(accountsFile_);
    int number; std::string type, holder; double balance, rate; int withdrawals;
    while (in >> number >> std::quoted(type) >> std::quoted(holder) >> balance >> rate >> withdrawals) {
        try {
            std::unique_ptr<BankAccount> account;
            if (type == "Savings") account = std::make_unique<SavingsAccount>(number, holder, balance, rate);
            else if (type == "Checking") account = std::make_unique<CheckingAccount>(number, holder, balance, rate);
            if (account) {
                account->restoreMonthlyWithdrawalCount(withdrawals);
                accounts_.push_back(std::move(account));
                if (number >= nextAccountNumber_) nextAccountNumber_ = number + 1;
            }
        } catch (const std::exception&) { /* Ignore malformed records; valid records still load. */ }
    }
    std::ifstream tin(transactionsFile_);
    Transaction tx;
    while (tin >> std::quoted(tx.timestamp) >> tx.accountNumber >> std::quoted(tx.kind)
               >> tx.amount >> tx.resultingBalance >> std::quoted(tx.note)) transactions_.push_back(tx);
}

void BankManager::save() const {
    std::ofstream out(accountsFile_, std::ios::trunc);
    if (!out) throw std::runtime_error("Could not open account data file for writing.");
    out << std::setprecision(17);
    for (const auto& account : accounts_) {
        out << account->accountNumber() << ' ' << std::quoted(account->type()) << ' '
            << std::quoted(account->holder()) << ' ' << account->balance() << ' '
            << account->annualRate() << ' ' << account->withdrawalsThisMonth() << '\n';
    }
    saveTransactions();
}
void BankManager::saveTransactions() const {
    std::ofstream out(transactionsFile_, std::ios::trunc);
    if (!out) throw std::runtime_error("Could not open transaction history file for writing.");
    out << std::setprecision(17);
    for (const auto& tx : transactions_)
        out << std::quoted(tx.timestamp) << ' ' << tx.accountNumber << ' ' << std::quoted(tx.kind)
            << ' ' << tx.amount << ' ' << tx.resultingBalance << ' ' << std::quoted(tx.note) << '\n';
}
int BankManager::createAccount(const std::string& type, const std::string& holder, double openingBalance, double rate) {
    const int number = nextAccountNumber_++;
    std::unique_ptr<BankAccount> account;
    if (type == "Savings") account = std::make_unique<SavingsAccount>(number, holder, openingBalance, rate);
    else if (type == "Checking") account = std::make_unique<CheckingAccount>(number, holder, openingBalance, rate);
    else throw std::invalid_argument("Choose Savings or Checking account.");
    accounts_.push_back(std::move(account));
    record(number, "ACCOUNT_OPENED", openingBalance, openingBalance, type + " account created");
    save();
    return number;
}
bool BankManager::closeAccount(int number) {
    for (auto it = accounts_.begin(); it != accounts_.end(); ++it) {
        if ((*it)->accountNumber() == number) {
            if ((*it)->balance() != 0.0) throw std::runtime_error("Account must have a zero balance before it can be closed.");
            record(number, "ACCOUNT_CLOSED", 0, 0, "Account closed");
            accounts_.erase(it); save(); return true;
        }
    }
    return false;
}
BankAccount* BankManager::findAccount(int number) {
    for (auto& account : accounts_) if (account->accountNumber() == number) return account.get();
    return nullptr;
}
const BankAccount* BankManager::findAccount(int number) const {
    for (const auto& account : accounts_) if (account->accountNumber() == number) return account.get();
    return nullptr;
}
const std::vector<std::unique_ptr<BankAccount>>& BankManager::accounts() const { return accounts_; }
const std::vector<Transaction>& BankManager::transactions() const { return transactions_; }
void BankManager::record(int number, const std::string& kind, double amount, double balance, const std::string& note) {
    transactions_.push_back({nowText(), number, kind, amount, balance, note});
}
void BankManager::deposit(int number, double amount) {
    auto* account = findAccount(number); if (!account) throw std::runtime_error("Account not found.");
    account->deposit(amount); record(number, "DEPOSIT", amount, account->balance()); save();
}
void BankManager::withdraw(int number, double amount) {
    auto* account = findAccount(number); if (!account) throw std::runtime_error("Account not found.");
    account->withdraw(amount); record(number, "WITHDRAWAL", amount, account->balance()); save();
}
void BankManager::transfer(int from, int to, double amount) {
    if (from == to) throw std::invalid_argument("Source and destination accounts must be different.");
    auto* source = findAccount(from); auto* destination = findAccount(to);
    if (!source || !destination) throw std::runtime_error("Source or destination account not found.");
    if (amount <= 0) throw std::invalid_argument("Amount must be greater than zero.");
    if (source->balance() < amount) throw std::runtime_error("Insufficient funds.");
    source->withdraw(amount);
    try { destination->deposit(amount); }
    catch (...) { source->deposit(amount); throw; }
    record(from, "TRANSFER_OUT", amount, source->balance(), "To account " + std::to_string(to));
    record(to, "TRANSFER_IN", amount, destination->balance(), "From account " + std::to_string(from));
    save();
}
double BankManager::processMonth(int number) {
    auto* account = findAccount(number); if (!account) throw std::runtime_error("Account not found.");
    const double net = account->monthlyProcess();
    record(number, "MONTHLY_PROCESS", net, account->balance(), "Interest and monthly fees applied");
    save(); return net;
}
void BankManager::updateHolder(int number, const std::string& name) {
    auto* account = findAccount(number); if (!account) throw std::runtime_error("Account not found.");
    account->setHolder(name); record(number, "PROFILE_UPDATE", 0, account->balance(), "Account holder name updated"); save();
}
void BankManager::updateRate(int number, double rate) {
    auto* account = findAccount(number); if (!account) throw std::runtime_error("Account not found.");
    account->setAnnualRate(rate); record(number, "RATE_UPDATE", rate, account->balance(), "Annual rate updated"); save();
}
std::vector<Transaction> BankManager::historyFor(int number) const {
    std::vector<Transaction> result;
    for (const auto& tx : transactions_) if (tx.accountNumber == number) result.push_back(tx);
    return result;
}
