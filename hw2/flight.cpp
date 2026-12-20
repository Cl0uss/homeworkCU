#include "flight.h"

Flight::Flight(string flightNumber, int capacity)
    : flightNumber(flightNumber), capacity(capacity), seats(capacity, "") {}

void Flight::bookSeat(int seatNumber, string passenger) {
    lock_guard<mutex> guard(bookingMutex);

    if (seatNumber < 1 || seatNumber > capacity) {
        failedBookings.fetch_add(1);
        throw InvalidSeatException("Seat out of range");
    }
    if (passenger.empty()) {
        failedBookings.fetch_add(1);
        throw InvalidPassengerException("Passenger name required");
    }

    int occupied = 0;
    for (const string& s : seats) {
        if (!s.empty()) {
            occupied++;
        }
    }
    if (occupied == capacity) {
        failedBookings.fetch_add(1);
        throw FlightFullException("No seats remaining");
    }

    int idx = seatNumber - 1;
    if (!seats[idx].empty()) {
        failedBookings.fetch_add(1);
        throw SeatAlreadyBookedException("Seat taken");
    }

    seats[idx] = passenger;
    successfulBookings.fetch_add(1);
}

void Flight::cancelBooking(int seatNumber, string passenger) {
    lock_guard<mutex> guard(bookingMutex);

    if (seatNumber < 1 || seatNumber > capacity) {
        throw InvalidSeatException("Seat out of range");
    }
    if (passenger.empty()) {
        throw InvalidPassengerException("Passenger name required");
    }

    int idx = seatNumber - 1;
    if (seats[idx].empty()) {
        throw SeatNotBookedException("Seat is free");
    }
    if (seats[idx] != passenger) {
        throw UnauthorizedCancellationException("Wrong passenger");
    }

    seats[idx].clear();
}

int Flight::getAvailableSeats() {
    lock_guard<mutex> guard(bookingMutex);
    int freeCount = 0;
    for (const string& s : seats) {
        if (s.empty()) {
            freeCount++;
        }
    }
    return freeCount;
}

int Flight::getBookedSeats() {
    lock_guard<mutex> guard(bookingMutex);
    int takenCount = 0;
    for (const string& s : seats) {
        if (!s.empty()) {
            takenCount++;
        }
    }
    return takenCount;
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