#include "atm/Transaction.hpp"
#include <ctime>
#include <iomanip>
#include <sstream>
#include <utility>

namespace atm {

Transaction::Transaction(TransactionType type, double amount, double balanceAfter, std::string description)
    : type_(type), amount_(amount), balanceAfter_(balanceAfter), description_(std::move(description)), timestamp_(std::chrono::system_clock::now()) {}

std::string Transaction::typeName(TransactionType type) {
    switch (type) {
        case TransactionType::Login: return "Logowanie";
        case TransactionType::BalanceCheck: return "Sprawdzenie salda";
        case TransactionType::Withdrawal: return "Wypłata";
        case TransactionType::Deposit: return "Wpłata";
        case TransactionType::FailedLogin: return "Nieudane logowanie";
    }
    return "Nieznana operacja";
}

std::string Transaction::toString() const {
    const std::time_t rawTime = std::chrono::system_clock::to_time_t(timestamp_);
    std::tm localTime{};
#if defined(_WIN32)
    localtime_s(&localTime, &rawTime);
#else
    localtime_r(&rawTime, &localTime);
#endif

    std::ostringstream stream;
    stream << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S") << " | "
           << typeName(type_) << " | Kwota: " << std::fixed << std::setprecision(2)
           << amount_ << " PLN | Saldo po operacji: " << balanceAfter_ << " PLN";
    if (!description_.empty()) stream << " | " << description_;
    return stream.str();
}

} // namespace atm
