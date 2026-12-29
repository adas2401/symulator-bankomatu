#pragma once
#include <string>

namespace atm {

class ATM;

// Interfejs stanów bankomatu według wzorca State.
class AtmState {
public:
    virtual ~AtmState() = default;
    virtual void insertCard(ATM& machine, const std::string& cardNumber);
    virtual void enterPin(ATM& machine, const std::string& pin);
    virtual void checkBalance(ATM& machine);
    virtual void withdraw(ATM& machine, double amount);
    virtual void deposit(ATM& machine, double amount);
    virtual void showHistory(ATM& machine);
    virtual void ejectCard(ATM& machine);
    [[nodiscard]] virtual std::string getStateName() const = 0;

protected:
    void rejectOperation(const std::string& operationName) const;
};

} // namespace atm
