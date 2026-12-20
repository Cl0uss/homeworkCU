#include "flight.h"

Flight::Flight(string flightNumber, int capacity) {
    this->flightNumber = flightNumber;
    this->capacity = capacity;
    seats = vector<string>(capacity, "");
}

void Flight::bookSeat(int seatNumber, string passenger) {
    lock_guard<mutex> lock(bookingMutex);

    if (seatNumber < 1 || seatNumber > capacity) {
        failedBookings++;
        throw InvalidSeatException("Invalid seat number");
    }

    if (passenger.empty()) {
        failedBookings++;
        throw InvalidPassengerException("Passenger name cannot be empty");
    }

    int freeSeats = 0;
    for (const string& s : seats) {
        if (s.empty()) {
            freeSeats++;
        }
    }
    if (freeSeats == 0) {
        failedBookings++;
        throw FlightFullException("Flight is full");
    }

    if (!seats[seatNumber - 1].empty()) {
        failedBookings++;
        throw SeatAlreadyBookedException("Seat is already booked");
    }

    seats[seatNumber - 1] = passenger;
    successfulBookings++;
}

void Flight::cancelBooking(int seatNumber, string passenger) {
    lock_guard<mutex> lock(bookingMutex);

    if (seatNumber < 1 || seatNumber > capacity) {
        throw InvalidSeatException("Invalid seat number");
    }
    if (passenger.empty()) {
        throw InvalidPassengerException("Passenger name cannot be empty");
    }
    if (seats[seatNumber - 1].empty()) {
        throw SeatNotBookedException("Seat is not booked");
    }
    if (seats[seatNumber - 1] != passenger) {
        throw UnauthorizedCancellationException("Passenger does not own this seat");
    }

    seats[seatNumber - 1] = "";
}

int Flight::getAvailableSeats() {
    lock_guard<mutex> lock(bookingMutex);
    int count = 0;
    for (const string& s : seats) {
        if (s.empty()) {
            count++;
        }
    }
    return count;
}

int Flight::getBookedSeats() {
    lock_guard<mutex> lock(bookingMutex);
    int count = 0;
    for (const string& s : seats) {
        if (!s.empty()) {
            count++;
        }
    }
    return count;
}

int Flight::getSuccessfulBookings() { return successfulBookings.load(); }

int Flight::getFailedBookings() { return failedBookings.load(); }

bool processBooking(Flight& flight, int seatNumber, string passenger) {
    try {
        flight.bookSeat(seatNumber, passenger);
        return true;
    } catch (const exception& e) {
        return false;
    }
}
