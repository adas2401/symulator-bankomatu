#pragma once
#include "atm/ATM.hpp"

namespace atm {

// Warstwa prezentacji odpowiedzialna za komunikację z użytkownikiem.
class ConsoleUI {
public:
    explicit ConsoleUI(ATM& machine);
    void run();

private:
    ATM& machine_;
    void handleIdleState();
    void handlePinState();
    void handleAuthenticatedState();
    void handleBlockedState();
    static double readAmount();
};

} // namespace atm
