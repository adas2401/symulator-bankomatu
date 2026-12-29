#pragma once
#include "atm/states/AtmState.hpp"

namespace atm {

class AuthenticatedState : public AtmState {
public:
    void checkBalance(ATM& machine) override;
    void withdraw(ATM& machine, double amount) override;
    void deposit(ATM& machine, double amount) override;
    void showHistory(ATM& machine) override;
    void ejectCard(ATM& machine) override;
    [[nodiscard]] std::string getStateName() const override { return "ZALOGOWANY"; }

private:
    static void validateAmount(double amount);
};

} // namespace atm
