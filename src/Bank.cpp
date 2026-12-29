#include "atm/Bank.hpp"

namespace atm {

void Bank::addAccount(const Account& account) { accounts_.emplace(account.getAccountNumber(), account); }

Account* Bank::findAccountByCardNumber(const std::string& cardNumber) {
    auto it = accounts_.find(cardNumber);
    return it == accounts_.end() ? nullptr : &it->second;
}

} // namespace atm
