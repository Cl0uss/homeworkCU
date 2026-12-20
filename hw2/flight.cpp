#include "flight.h"
#include <algorithm>

Flight::Flight(string flightNumber, int capacity) {
    // TODO
    this->flightNumber=flightNumber;
    this->capacity=capacity;
    this->seats.assign(capacity,"");
}
void Flight::bookSeat(int seatNumber, string passenger) {
    // TODO
    lock_guard<mutex> lock(bookingMutex);

    if (seatNumber < 1 || seatNumber > capacity) {
        this->failedBookings++;
        throw InvalidSeatException("invalid seat number");
    }

    if(passenger=="") {
        this->failedBookings++;
        throw InvalidPassengerException("invalid passanger name");
    }

    if (std::count_if(seats.begin(), seats.end(), [](const string& passenger) { return !passenger.empty(); }) >= capacity){
        this->failedBookings++;
        throw FlightFullException("Flight is full");
    } 

    if (this->seats[seatNumber-1]!=""){
        this->failedBookings++;
        throw SeatAlreadyBookedException("Seat is already booked");
    }
    
    this->seats[seatNumber-1]=passenger;
    this->successfulBookings++;
}
void Flight::cancelBooking(int seatNumber, string passenger) {

        lock_guard<mutex> lock(bookingMutex);

        if (seatNumber < 1 || seatNumber > capacity){
            throw InvalidSeatException("invalid seat number");
        }
        if (passenger==""){
            throw InvalidPassengerException("invalid passanger name");
        }

        if(this->seats[seatNumber-1]==""){
            throw SeatNotBookedException("seat is not booked");
        }

        if (this->seats[seatNumber-1]!=passenger){
            throw UnauthorizedCancellationException("seat dosent belong to you");
        }

        this->seats[seatNumber-1]="";

    // TODO
}
int Flight::getAvailableSeats() {
    std::lock_guard<std::mutex> lock(bookingMutex);
    const int occupied = std::count_if(seats.begin(), seats.end(), [](const string& passenger) { return !passenger.empty(); });
    return this->capacity - occupied;
 }
int Flight::getBookedSeats() {
    std::lock_guard<std::mutex> lock(bookingMutex); 
    return std::count_if(seats.begin(), seats.end(), [](const string& passenger) { return !passenger.empty(); });
 }
int Flight::getSuccessfulBookings() { return this->successfulBookings.load(); }
int Flight::getFailedBookings() { return this->failedBookings.load(); }
bool processBooking(Flight& flight, int seatNumber, string passenger) {
   try{
    flight.bookSeat(seatNumber,passenger);
    return true;
   }catch(const exception&){
        return false;
   }
}
