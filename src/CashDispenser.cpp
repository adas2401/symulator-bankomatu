#include "atm/CashDispenser.hpp"
#include "atm/Exceptions.hpp"
#include <algorithm>
#include <cmath>

namespace atm {

CashDispenser::CashDispenser(const std::map<int, int>& initialStock)
    : denominations_(initialStock.begin(), initialStock.end()) {}

std::map<int, int, std::greater<int>> CashDispenser::calculateBreakdown(double amount) const {
    std::map<int, int, std::greater<int>> breakdown;
    long long remaining = static_cast<long long>(std::llround(amount));
    for (const auto& [nominal, available] : denominations_) {
        if (remaining <= 0) break;
        const int needed = static_cast<int>(remaining / nominal);
        const int used = std::min(needed, available);
        if (used > 0) {
            breakdown[nominal] = used;
            remaining -= static_cast<long long>(used) * nominal;
        }
    }
    return remaining == 0 ? breakdown : std::map<int, int, std::greater<int>>{};
}

bool CashDispenser::canDispense(double amount) const {
    return amount > 0 && !calculateBreakdown(amount).empty();
}

std::map<int, int, std::greater<int>> CashDispenser::dispense(double amount) {
    auto breakdown = calculateBreakdown(amount);
    if (breakdown.empty()) throw InsufficientCashException("Bankomat nie dysponuje odpowiednimi nominałami dla tej kwoty.");
    for (const auto& [nominal, count] : breakdown) denominations_[nominal] -= count;
    return breakdown;
}

double CashDispenser::getAvailableCash() const {
    double total = 0.0;
    for (const auto& [nominal, count] : denominations_) total += static_cast<double>(nominal) * count;
    return total;
}

} // namespace atm
