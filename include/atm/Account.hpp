#pragma once
#include "atm/Transaction.hpp"
#include <string>
#include <vector>

namespace atm {

// Reprezentuje konto klienta i jego historię operacji.
class Account {
public:
    Account(std::string accountNumber, std::string ownerName, std::string pin, double initialBalance);
    [[nodiscard]] bool checkPin(const std::string& pin) const;
    void withdraw(double amount);
    void deposit(double amount);
    void blockAccount() { blocked_ = true; }
    [[nodiscard]] bool isBlocked() const { return blocked_; }
    [[nodiscard]] double getBalance() const { return balance_; }
    [[nodiscard]] const std::string& getAccountNumber() const { return accountNumber_; }
    [[nodiscard]] const std::string& getOwnerName() const { return ownerName_; }
    void addTransaction(const Transaction& transaction);
    [[nodiscard]] const std::vector<Transaction>& getHistory() const { return history_; }

private:
    std::string accountNumber_;
    std::string ownerName_;
    std::string pin_;
    double balance_;
    bool blocked_ = false;
    std::vector<Transaction> history_;
};

} // namespace atm
