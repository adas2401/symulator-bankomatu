cmake_minimum_required(VERSION 3.16)
project(SymulatorBankomatu LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(symulator_bankomatu
    src/main.cpp
    src/ATM.cpp
    src/Account.cpp
    src/Bank.cpp
    src/CashDispenser.cpp
    src/Transaction.cpp
    src/ConsoleUI.cpp
    src/states/AtmState.cpp
    src/states/IdleState.cpp
    src/states/CardInsertedState.cpp
    src/states/AuthenticatedState.cpp
    src/states/BlockedState.cpp
)

target_include_directories(symulator_bankomatu PRIVATE include)

if(MSVC)
    target_compile_options(symulator_bankomatu PRIVATE /W4)
else()
    target_compile_options(symulator_bankomatu PRIVATE -Wall -Wextra -Wpedantic)
endif()
