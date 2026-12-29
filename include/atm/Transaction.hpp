#pragma once
#include <chrono>
#include <string>

namespace atm {

enum class TransactionType { Login, BalanceCheck, Withdrawal, Deposit, FailedLogin };

// Reprezentuje pojedynczą operację zapisaną w historii konta.
class Transaction {
public:
    Transaction(TransactionType type, double amount, double balanceAfter, std::string description);
    [[nodiscard]] std::string toString() const;

private:
    TransactionType type_;
    double amount_;
    double balanceAfter_;
    std::string description_;
    std::chrono::system_clock::time_point timestamp_;

    static std::string typeName(TransactionType type);
};

} // namespace atm
