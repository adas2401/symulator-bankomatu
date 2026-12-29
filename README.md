# Symulator Bankomatu

Konsolowa aplikacja ATM napisana w C++20. Projekt wykorzystuje programowanie obiektowe, zasady SOLID oraz wzorzec State.

## Funkcje

- uwierzytelnianie numerem karty i PIN-em;
- blokada karty po trzech nieudanych próbach;
- sprawdzanie salda;
- wypłata gotówki z kontrolą nominałów;
- wpłata gotówki;
- historia transakcji;
- dedykowana hierarchia wyjątków;
- rozdzielenie deklaracji i implementacji.

## Wymagania

- CMake 3.16 lub nowszy;
- kompilator z obsługą C++20.

## Budowanie

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Uruchomienie

Linux/macOS:

```bash
./symulator_bankomatu
```

Windows:

```powershell
.\Debug\symulator_bankomatu.exe
```

## Dane testowe

| Numer karty | PIN | Właściciel | Saldo |
|---|---:|---|---:|
| 1111222233334444 | 1234 | Jan Kowalski | 2500.00 PLN |
| 5555666677778888 | 4321 | Anna Nowak | 800.50 PLN |

## Struktura

- `include/` — pliki nagłówkowe;
- `src/` — implementacje;
- `build/` — katalog roboczy CMake;
- `CMakeLists.txt` — konfiguracja budowania.
