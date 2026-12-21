#pragma once
#include <stdexcept>
using namespace std;

// Exception types supplied for the test interface.

class InvalidSeatException : public runtime_error {
public:
    using runtime_error::runtime_error;
};

class SeatAlreadyBookedException : public runtime_error {
public:
    using runtime_error::runtime_error;
};

class SeatNotBookedException : public runtime_error {
public:
    using runtime_error::runtime_error;
};

class InvalidPassengerException : public runtime_error {
public:
    using runtime_error::runtime_error;
};

class UnauthorizedCancellationException : public runtime_error {
public:
    using runtime_error::runtime_error;
};

class FlightFullException : public runtime_error {
public:
    using runtime_error::runtime_error;
};