#include "atm/states/IdleState.hpp"
#include "atm/states/CardInsertedState.hpp"
#include "atm/ATM.hpp"
#include "atm/Exceptions.hpp"
#include <iostream>
#include <memory>

namespace atm {

void IdleState::insertCard(ATM& machine, const std::string& cardNumber) {
    Account* account = machine.getBank().findAccountByCardNumber(cardNumber);
    if (!account) throw AtmException("Nie znaleziono konta powiązanego z podaną kartą.");
    if (account->isBlocked()) throw CardBlockedException("Ta karta jest zablokowana. Skontaktuj się z bankiem.");
    std::cout << "Karta rozpoznana. Proszę podać PIN.
";
    machine.setState(std::make_shared<CardInsertedState>(cardNumber));
}

} // namespace atm
