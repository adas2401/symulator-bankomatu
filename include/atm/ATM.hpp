#pragma once
#include "atm/Bank.hpp"
#include "atm/CashDispenser.hpp"
#include <memory>
#include <string>

namespace atm {

class AtmState;

// Kontekst wzorca State, delegujący operacje do aktualnego stanu.
class ATM {
public:
    ATM(Bank& bank, CashDispenser& dispenser);
    void setState(std::shared_ptr<AtmState> newState);
    [[nodiscard]] std::string getCurrentStateName() const;
    void insertCard(const std::string& cardNumber);
    void enterPin(const std::string& pin);
    void checkBalance();
    void withdraw(double amount);
    void deposit(double amount);
    void showHistory();
    void ejectCard();
    [[nodiscard]] Bank& getBank() { return bank_; }
    [[nodiscard]] CashDispenser& getDispenser() { return dispenser_; }
    void setActiveAccount(Account* account) { activeAccount_ = account; }
    [[nodiscard]] Account* getActiveAccount() { return activeAccount_; }

private:
    std::shared_ptr<AtmState> currentState_;
    Bank& bank_;
    CashDispenser& dispenser_;
    Account* activeAccount_ = nullptr;
};

} // namespace atm
