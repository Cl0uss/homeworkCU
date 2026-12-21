#include "flight.h"

Flight::Flight(string flightNumber, int capacity) {
    this->flightNumber = flightNumber;
    this->capacity = capacity;
    this->seats = vector<string>(capacity);
}
void Flight::bookSeat(int seatNumber, string passenger) {
    // TODO
    lock_guard<mutex> lock(bookingMutex);
    if (seatNumber < 1 || seatNumber > capacity){
        ++failedBookings;
        throw InvalidSeatException("Invalid seat numbber");
    }
    if(passenger.empty()){
        ++failedBookings;
        throw InvalidPassengerException("passenger name is empty");
    }
    
    int bookedCount = 0;


    if (bookedCount > capacity){
        throw FlightFullException("cant book: full");
    }

    if (!seats[seatNumber-1].empty()){
        throw SeatAlreadyBookedException("place alreasdy taken");
    }

    seats[seatNumber - 1] = passenger;
    ++successfulBookings;
    ++bookedCount;

}
void Flight::cancelBooking(int seatNumber, string passenger) {
    lock_guard<mutex> lock(bookingMutex);
    if (seatNumber < 1 || seatNumber > capacity){
        throw InvalidSeatException("Invalid seat numbber");
    }
    if(!passenger.empty()){
        
        throw InvalidPassengerException("passenger name is empty");
    }

    if (seats[seatNumber-1].empty()){
        throw SeatNotBookedException("place already empty");
    }

    if(seats[seatNumber-1] != passenger){
        throw UnauthorizedCancellationException("not authorized");

    }

    seats[seatNumber-1] = "";
}
int Flight::getAvailableSeats() {
    lock_guard<mutex> lock(bookingMutex);
    int available = 0;
    for (const auto& s : seats) {
        if (s.empty()) ++available;
    }
    return available;
}

int Flight::getBookedSeats() {
    lock_guard<mutex> lock(bookingMutex);
    int booked = 0;
    for (const auto& s : seats) {
        if (!s.empty()) ++booked;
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