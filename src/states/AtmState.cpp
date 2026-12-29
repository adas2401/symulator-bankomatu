#include "atm/states/AtmState.hpp"
#include "atm/Exceptions.hpp"

namespace atm {

void AtmState::rejectOperation(const std::string& operationName) const {
    throw InvalidOperationException("Operacja '" + operationName + "' jest niedozwolona w stanie: " + getStateName());
}
void AtmState::insertCard(ATM&, const std::string&) { rejectOperation("Włóż kartę"); }
void AtmState::enterPin(ATM&, const std::string&) { rejectOperation("Wprowadź PIN"); }
void AtmState::checkBalance(ATM&) { rejectOperation("Sprawdź saldo"); }
void AtmState::withdraw(ATM&, double) { rejectOperation("Wypłata"); }
void AtmState::deposit(ATM&, double) { rejectOperation("Wpłata"); }
void AtmState::showHistory(ATM&) { rejectOperation("Historia transakcji"); }
void AtmState::ejectCard(ATM&) { rejectOperation("Wysuń kartę"); }

} // namespace atm
