#pragma once
#include "atm/Account.hpp"
#include <string>
#include <unordered_map>

namespace atm {

// Przechowuje konta i wyszukuje je po numerze karty.
class Bank {
public:
    void addAccount(const Account& account);
    [[nodiscard]] Account* findAccountByCardNumber(const std::string& cardNumber);

private:
    std::unordered_map<std::string, Account> accounts_;
};

} // namespace atm
