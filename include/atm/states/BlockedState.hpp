#pragma once
#include "atm/states/AtmState.hpp"

namespace atm {

class BlockedState : public AtmState {
public:
    void ejectCard(ATM& machine) override;
    [[nodiscard]] std::string getStateName() const override { return "KARTA_ZABLOKOWANA"; }
};

} // namespace atm
