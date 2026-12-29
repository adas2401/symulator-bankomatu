#pragma once
#include <stdexcept>
#include <string>

namespace atm {

// Bazowy wyjątek dla błędów domenowych bankomatu.
class AtmException : public std::runtime_error {
public:
    explicit AtmException(const std::string& message) : std::runtime_error(message) {}
};

class InvalidPinException : public AtmException {
public:
    explicit InvalidPinException(const std::string& message) : AtmException(message) {}
};

class CardBlockedException : public AtmException {
public:
    explicit CardBlockedException(const std::string& message) : AtmException(message) {}
};

class InsufficientFundsException : public AtmException {
public:
    explicit InsufficientFundsException(const std::string& message) : AtmException(message) {}
};

class InvalidAmountException : public AtmException {
public:
    explicit InvalidAmountException(const std::string& message) : AtmException(message) {}
};

class InsufficientCashException : public AtmException {
public:
    explicit InsufficientCashException(const std::string& message) : AtmException(message) {}
};

class InvalidOperationException : public AtmException {
public:
    explicit InvalidOperationException(const std::string& message) : AtmException(message) {}
};

} // namespace atm
