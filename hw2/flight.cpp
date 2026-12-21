#include "flight.h"

Flight::Flight(string flightNumber, int capacity) {
    this->flightNumber = flightNumber;
    this->capacity = capacity;
    seats.assign(capacity, "");
    successfulBookings = 0;
    failedBookings = 0;
}

void Flight::bookSeat(int seatNumber, string passenger) {
    lock_guard<mutex> lock(bookingMutex);

    if (seatNumber < 1 || seatNumber > capacity) {
        failedBookings++;
        throw InvalidSeatException("Invalid seat number");
    }
    if (passenger.empty()) {
        failedBookings++;
        throw InvalidPassengerException("Invalid passenger name");
    }

    int cnt = 0;
    for (int i = 0; i < capacity; i++) {
        if (!seats[i].empty()) {
            cnt++;
        }
    }
    if (cnt >= capacity) {
        failedBookings++;
        throw FlightFullException("Flight is full");
    }
    if (!seats[seatNumber - 1].empty()) {
        failedBookings++;
        throw SeatAlreadyBookedException("Seat already booked");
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
        throw InvalidPassengerException("Invalid passenger name");
    }
    if (seats[seatNumber - 1].empty()) {
        throw SeatNotBookedException("Seat is not booked");
    }
    if (seats[seatNumber - 1] != passenger) {
        throw UnauthorizedCancellationException("Unauthorized cancellation");
    }

    seats[seatNumber - 1] = "";
}

int Flight::getAvailableSeats() {
    lock_guard<mutex> lock(bookingMutex);
    int available = 0;
    for (int i = 0; i < capacity; i++) {
        if (seats[i].empty()) {
            available++;
        }
    }
    return available;
}

int Flight::getBookedSeats() {
    return capacity - getAvailableSeats();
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
