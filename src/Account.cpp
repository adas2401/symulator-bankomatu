#include "atm/Account.hpp"
#include "atm/Exceptions.hpp"
#include <utility>

namespace atm {

Account::Account(std::string accountNumber, std::string ownerName, std::string pin, double initialBalance)
    : accountNumber_(std::move(accountNumber)), ownerName_(std::move(ownerName)), pin_(std::move(pin)), balance_(initialBalance) {}

bool Account::checkPin(const std::string& pin) const { return pin_ == pin; }

void Account::withdraw(double amount) {
    if (amount > balance_) throw InsufficientFundsException("Brak wystarczających środków na koncie.");
    balance_ -= amount;
}

void Account::deposit(double amount) { balance_ += amount; }
void Account::addTransaction(const Transaction& transaction) { history_.push_back(transaction); }

} // namespace atm
