#include "flight.h"

Flight::Flight(string thisflightNumber, int cap) {
    bookedamount = 0;
    flightNumber = thisflightNumber;
    capacity = cap;
    seats = vector<string>(capacity);
}
void Flight::bookSeat(int seatNumber, string passenger) {
    lock_guard<mutex> lock(bookingMutex);
    if (seatNumber <= 0 || seatNumber > capacity) {
        failedBookings++;
        throw InvalidSeatException("Invalid seat number");
    }
    else if (passenger == "") {
        failedBookings++;
        throw InvalidPassengerException("No passanger name = No reservation");
    }
    else if (bookedamount == capacity) {
        failedBookings++;
        throw FlightFullException("the whole flight is full, be more punctual.");
    }
    else if (seats[seatNumber - 1] != "") {
        failedBookings++;
        throw SeatAlreadyBookedException("this seat is already booked brother");
    }
    else {
        seats[seatNumber - 1] = passenger;
        successfulBookings++;
        bookedamount++;
        cout << "ADDED NAME: " << passenger << " ON SEAT: " << seatNumber;
    }
}
void Flight::cancelBooking(int seatNumber, string passenger) {
    lock_guard<mutex> lock(bookingMutex);
    if (seatNumber <= 0 || seatNumber > capacity) {
        throw InvalidSeatException("invalid seat num");
    }
    else if (passenger == "") {
        throw InvalidPassengerException("how am I supposed to delete the reservation without you giving me the passanger name?");
    }
    else if (seats[seatNumber - 1] == "") {
        throw SeatNotBookedException("this seat isnt even booked");
    }
    else if (seats[seatNumber - 1] != passenger) {
        throw UnauthorizedCancellationException("you dont own this");
    }
    else {
        seats[seatNumber - 1] = "";
        bookedamount--;
        cout << "REMOVED NAME: " << passenger << " ON SEAT: " << seatNumber;
    }
}
int Flight::getAvailableSeats() {
    lock_guard<mutex> lock(bookingMutex);
    return (capacity - bookedamount);
}
int Flight::getBookedSeats() {
    lock_guard<mutex> lock(bookingMutex);
    return bookedamount; 
    
}
int Flight::getSuccessfulBookings() { 
    lock_guard<mutex> lock(bookingMutex);
    return successfulBookings; 
    
}
int Flight::getFailedBookings() { 
    lock_guard<mutex> lock(bookingMutex);
    return failedBookings; 
    
}
bool processBooking(Flight& flight, int seatNumber, string passenger) {
    try{
        flight.bookSeat(seatNumber, passenger);
        return true;
    }
    catch (exception &e){
        return false;
    }
}