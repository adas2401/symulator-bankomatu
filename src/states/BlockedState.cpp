#include "atm/states/BlockedState.hpp"
#include "atm/states/IdleState.hpp"
#include "atm/ATM.hpp"
#include <iostream>
#include <memory>

namespace atm {

void BlockedState::ejectCard(ATM& machine) {
    std::cout << "Zablokowana karta została wysunięta. Skontaktuj się z bankiem.
";
    machine.setState(std::make_shared<IdleState>());
}

} // namespace atm
