#include "flight.h"
#include "exceptions.h"
#include <algorithm>
#include <mutex>
Flight::Flight(string flightNumber, int capacity) 
    // TODO
    : flightNumber(flightNumber), capacity(capacity), seats(capacity, ""),
    successfulBookings(0), failedBookings(0) {
}
void Flight::bookSeat(int seatNumber, string passenger) {
    // TODO
    lock_guard<mutex> lock(bookingMutex);
    if (seatNumber < 1 || seatNumber > capacity) {
        failedBookings++;
        throw InvalidSeatException("Invalid seat number");}
    
    if (passenger.empty()) {
        failedBookings++;
        throw InvalidPassengerException("Passenger name cannot be empty");
    }

    bool isFull = none_of(seats.begin(), seats.end(), [](const string& s) {
        return s.empty();
    });
    if (isFull) {
        failedBookings++;
        throw FlightFullException("Flight is full");
    }
    if (!seats[seatNumber - 1].empty()) {
        failedBookings++;
        throw SeatAlreadyBookedException("Seat is already booked");}
    
    seats[seatNumber - 1] = passenger;
    successfulBookings++;

}
void Flight::cancelBooking(int seatNumber, string passenger) {
    // TODO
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
        throw UnauthorizedCancellationException("Unauthorized cancellation");
    }
    seats[seatNumber - 1].clear();
}
int Flight::getAvailableSeats() {
    lock_guard<mutex> lock(bookingMUtex);
    return count(seats.begin(), seats.end(),"");
}
int Flight::getBookedSeats() {
lock_guard<mutex> lock(bookingMutex);
    return capacity - count(seats.begin(), seats.end(), "");}

int Flight::getSuccessfulBookings() { lock_guard<mutex> lock(bookingMutex);
    return successfulBookings;}

int Flight::getFailedBookings() {lock_guard<mutex> lock(bookingMutex);
    return failedBookings;
}

bool processBooking(Flight& flight, int seatNumber, string passenger) {
    // TODO
    try { flight.bookSeat(seatNumber, passenger);
          return true;} 
        catch (const exception&) {
            
    return false;
}}
