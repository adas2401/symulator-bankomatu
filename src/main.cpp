#include "atm/ATM.hpp"
#include "atm/Bank.hpp"
#include "atm/CashDispenser.hpp"
#include "atm/ConsoleUI.hpp"

int main() {
    using namespace atm;

    Bank bank;
    bank.addAccount(Account("1111222233334444", "Jan Kowalski", "1234", 2500.00));
    bank.addAccount(Account("5555666677778888", "Anna Nowak", "4321", 800.50));

    CashDispenser dispenser({{200, 20}, {100, 30}, {50, 40}, {20, 50}, {10, 50}});
    ATM machine(bank, dispenser);
    ConsoleUI ui(machine);
    ui.run();
}
