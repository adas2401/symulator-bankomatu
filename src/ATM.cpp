#include "atm/ATM.hpp"
#include "atm/states/AtmState.hpp"
#include "atm/states/IdleState.hpp"
#include <utility>

namespace atm {

ATM::ATM(Bank& bank, CashDispenser& dispenser) : currentState_(std::make_shared<IdleState>()), bank_(bank), dispenser_(dispenser) {}
void ATM::setState(std::shared_ptr<AtmState> newState) { currentState_ = std::move(newState); }
std::string ATM::getCurrentStateName() const { return currentState_->getStateName(); }
void ATM::insertCard(const std::string& cardNumber) { currentState_->insertCard(*this, cardNumber); }
void ATM::enterPin(const std::string& pin) { currentState_->enterPin(*this, pin); }
void ATM::checkBalance() { currentState_->checkBalance(*this); }
void ATM::withdraw(double amount) { currentState_->withdraw(*this, amount); }
void ATM::deposit(double amount) { currentState_->deposit(*this, amount); }
void ATM::showHistory() { currentState_->showHistory(*this); }
void ATM::ejectCard() { currentState_->ejectCard(*this); }

} // namespace atm
