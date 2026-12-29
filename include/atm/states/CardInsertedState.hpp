#pragma once
#include "atm/states/AtmState.hpp"
#include <string>

namespace atm {

class CardInsertedState : public AtmState {
public:
    static constexpr int MAX_PIN_ATTEMPTS = 3;
    explicit CardInsertedState(std::string cardNumber);
    void enterPin(ATM& machine, const std::string& pin) override;
    void ejectCard(ATM& machine) override;
    [[nodiscard]] std::string getStateName() const override { return "OCZEKIWANIE_NA_PIN"; }

private:
    std::string cardNumber_;
    int failedAttempts_ = 0;
};

} // namespace atm
