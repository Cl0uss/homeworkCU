#include "flight.h"

Flight::Flight(string flightNumber, int capacity) {
    this->flightNumber = flightNumber;
    this->capacity = capacity;
    this->seats = vector<string>(capacity, "");
}

void Flight::bookSeat(int seatNumber, string passenger) {
    lock_guard<mutex> lock(bookingMutex);

    if (seatNumber < 1 || seatNumber > capacity) {
        ++failedBookings;
        throw InvalidSeatException("Invalid seat number");
    }
    if (passenger.empty()) {
        ++failedBookings;
        throw InvalidPassengerException("Passenger name is empty");
    }

    int bookedCount = 0;
    for (const auto& s : seats) {
        if (!s.empty()) {
            ++bookedCount;
        }
    }
    if (bookedCount >= capacity) {
        ++failedBookings;
        throw FlightFullException("Flight is full");
    }

    if (!seats[seatNumber - 1].empty()) {
        ++failedBookings;
        throw SeatAlreadyBookedException("Seat is already booked");
    }

    seats[seatNumber - 1] = passenger;
    ++successfulBookings;
}

void Flight::cancelBooking(int seatNumber, string passenger) {
    lock_guard<mutex> lock(bookingMutex);

    if (seatNumber < 1 || seatNumber > capacity) {
        throw InvalidSeatException("Invalid seat number");
    }
    if (passenger.empty()) {
        throw InvalidPassengerException("Passenger name is empty");
    }
    if (seats[seatNumber - 1].empty()) {
        throw SeatNotBookedException("Seat is not booked");
    }
    if (seats[seatNumber - 1] != passenger) {
        throw UnauthorizedCancellationException("Unauthorized cancellation");
    }

    seats[seatNumber - 1].clear();
}

int Flight::getAvailableSeats() {
    lock_guard<mutex> lock(bookingMutex);
    int available = 0;
    for (const auto& s : seats) {
        if (s.empty()) {
            ++available;
        }
    }
    return available;
}

int Flight::getBookedSeats() {
    lock_guard<mutex> lock(bookingMutex);
    int booked = 0;
    for (const auto& s : seats) {
        if (!s.empty()) {
            ++booked;
        }
    }
    return booked;
}

int Flight::getSuccessfulBookings() {
    return successfulBookings.load();
}

int Flight::getFailedBookings() {
    return failedBookings.load();
}

bool processBooking(Flight& flight, int seatNumber, string passenger) {
    try {
        flight.bookSeat(seatNumber, passenger);
        return true;
    } catch (const exception&) {
        return false;
    }
}
