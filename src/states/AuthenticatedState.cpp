#include "atm/states/AuthenticatedState.hpp"
#include "atm/states/IdleState.hpp"
#include "atm/ATM.hpp"
#include "atm/Exceptions.hpp"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>

namespace atm {

void AuthenticatedState::validateAmount(double amount) {
    if (amount <= 0) throw InvalidAmountException("Kwota musi być większa od zera.");
    if (std::fmod(amount, 10.0) != 0.0) throw InvalidAmountException("Kwota musi być wielokrotnością 10 PLN.");
}

void AuthenticatedState::checkBalance(ATM& machine) {
    Account* account = machine.getActiveAccount();
    std::cout << std::fixed << std::setprecision(2) << "Aktualne saldo: " << account->getBalance() << " PLN
";
    account->addTransaction(Transaction(TransactionType::BalanceCheck, 0.0, account->getBalance(), ""));
}

void AuthenticatedState::withdraw(ATM& machine, double amount) {
    validateAmount(amount);
    Account* account = machine.getActiveAccount();
    if (amount > account->getBalance()) throw InsufficientFundsException("Brak wystarczających środków na koncie.");
    auto breakdown = machine.getDispenser().dispense(amount);
    account->withdraw(amount);
    std::cout << "Wydano: ";
    bool first = true;
    for (const auto& [nominal, count] : breakdown) {
        if (!first) std::cout << ", ";
        std::cout << count << " x " << nominal << " PLN";
        first = false;
    }
    std::cout << "
" << std::fixed << std::setprecision(2) << "Aktualne saldo: " << account->getBalance() << " PLN
";
    account->addTransaction(Transaction(TransactionType::Withdrawal, amount, account->getBalance(), "Wypłata gotówki"));
}

void AuthenticatedState::deposit(ATM& machine, double amount) {
    validateAmount(amount);
    Account* account = machine.getActiveAccount();
    account->deposit(amount);
    std::cout << std::fixed << std::setprecision(2) << "Wpłacono " << amount << " PLN. Aktualne saldo: " << account->getBalance() << " PLN
";
    account->addTransaction(Transaction(TransactionType::Deposit, amount, account->getBalance(), "Wpłata gotówki"));
}

void AuthenticatedState::showHistory(ATM& machine) {
    const auto& history = machine.getActiveAccount()->getHistory();
    if (history.empty()) { std::cout << "Brak zarejestrowanych transakcji.
"; return; }
    std::cout << "--- Historia transakcji ---
";
    for (const auto& transaction : history) std::cout << transaction.toString() << "
";
}

void AuthenticatedState::ejectCard(ATM& machine) {
    std::cout << "Dziękujemy za skorzystanie z bankomatu. Karta została wysunięta.
";
    machine.setActiveAccount(nullptr);
    machine.setState(std::make_shared<IdleState>());
}

} // namespace atm
