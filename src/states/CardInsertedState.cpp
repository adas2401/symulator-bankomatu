#include "atm/states/CardInsertedState.hpp"
#include "atm/states/AuthenticatedState.hpp"
#include "atm/states/BlockedState.hpp"
#include "atm/states/IdleState.hpp"
#include "atm/ATM.hpp"
#include "atm/Exceptions.hpp"
#include <iostream>
#include <memory>
#include <utility>

namespace atm {

CardInsertedState::CardInsertedState(std::string cardNumber) : cardNumber_(std::move(cardNumber)) {}

void CardInsertedState::enterPin(ATM& machine, const std::string& pin) {
    Account* account = machine.getBank().findAccountByCardNumber(cardNumber_);
    if (!account) throw AtmException("Konto powiązane z kartą jest niedostępne.");
    if (account->checkPin(pin)) {
        std::cout << "Logowanie poprawne. Witaj, " << account->getOwnerName() << "!
";
        machine.setActiveAccount(account);
        machine.setState(std::make_shared<AuthenticatedState>());
        return;
    }
    ++failedAttempts_;
    const int remaining = MAX_PIN_ATTEMPTS - failedAttempts_;
    if (remaining <= 0) {
        account->blockAccount();
        std::cout << "Przekroczono limit prób. Karta została zablokowana.
";
        machine.setState(std::make_shared<BlockedState>());
        return;
    }
    throw InvalidPinException("Nieprawidłowy PIN. Pozostało prób: " + std::to_string(remaining) + ".");
}

void CardInsertedState::ejectCard(ATM& machine) {
    std::cout << "Karta została wysunięta.
";
    machine.setState(std::make_shared<IdleState>());
}

} // namespace atm
