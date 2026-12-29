#pragma once
#include <functional>
#include <map>

namespace atm {

// Zarządza gotówką znajdującą się fizycznie w bankomacie.
class CashDispenser {
public:
    explicit CashDispenser(const std::map<int, int>& initialStock);
    [[nodiscard]] bool canDispense(double amount) const;
    std::map<int, int, std::greater<int>> dispense(double amount);
    [[nodiscard]] double getAvailableCash() const;

private:
    std::map<int, int, std::greater<int>> denominations_;
    [[nodiscard]] std::map<int, int, std::greater<int>> calculateBreakdown(double amount) const;
};

} // namespace atm
