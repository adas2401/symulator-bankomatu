#include "atm/ConsoleUI.hpp"
#include "atm/Exceptions.hpp"
#include <cstdlib>
#include <iostream>
#include <limits>

namespace atm {

ConsoleUI::ConsoleUI(ATM& machine) : machine_(machine) {}

double ConsoleUI::readAmount() {
    double amount = 0.0;
    while (!(std::cin >> amount)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Wprowadzono nieprawidłową wartość. Podaj kwotę ponownie: ";
    }
    return amount;
}

void ConsoleUI::handleIdleState() {
    std::cout << "
=== SYMULATOR BANKOMATU ===
1. Włóż kartę
0. Zakończ
> ";
    int choice = 0;
    std::cin >> choice;
    if (choice == 0) std::exit(0);
    if (choice == 1) {
        std::cout << "Podaj numer karty: ";
        std::string cardNumber;
        std::cin >> cardNumber;
        machine_.insertCard(cardNumber);
    }
}

void ConsoleUI::handlePinState() {
    std::cout << "Podaj PIN: ";
    std::string pin;
    std::cin >> pin;
    machine_.enterPin(pin);
}

void ConsoleUI::handleAuthenticatedState() {
    std::cout << "
--- MENU GŁÓWNE ---
1. Sprawdź saldo
2. Wypłać gotówkę
3. Wpłać gotówkę
4. Historia transakcji
5. Wysuń kartę
> ";
    int choice = 0;
    std::cin >> choice;
    switch (choice) {
        case 1: machine_.checkBalance(); break;
        case 2: std::cout << "Podaj kwotę wypłaty: "; machine_.withdraw(readAmount()); break;
        case 3: std::cout << "Podaj kwotę wpłaty: "; machine_.deposit(readAmount()); break;
        case 4: machine_.showHistory(); break;
        case 5: machine_.ejectCard(); break;
        default: std::cout << "Nieznana opcja.
";
    }
}

void ConsoleUI::handleBlockedState() {
    std::cout << "
Karta jest zablokowana.
1. Wysuń kartę
> ";
    int choice = 0;
    std::cin >> choice;
    if (choice == 1) machine_.ejectCard();
}

void ConsoleUI::run() {
    while (true) {
        try {
            const auto state = machine_.getCurrentStateName();
            if (state == "OCZEKIWANIE_NA_KARTE") handleIdleState();
            else if (state == "OCZEKIWANIE_NA_PIN") handlePinState();
            else if (state == "ZALOGOWANY") handleAuthenticatedState();
            else if (state == "KARTA_ZABLOKOWANA") handleBlockedState();
        } catch (const AtmException& error) {
            std::cout << "BŁĄD: " << error.what() << "
";
        }
    }
}

} // namespace atm
