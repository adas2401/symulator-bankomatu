#pragma once
#include "atm/states/AtmState.hpp"

namespace atm {

class IdleState : public AtmState {
public:
    void insertCard(ATM& machine, const std::string& cardNumber) override;
    [[nodiscard]] std::string getStateName() const override { return "OCZEKIWANIE_NA_KARTE"; }
};

} // namespace atm
