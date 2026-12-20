#include "flight.h"

Flight::Flight(string flightNumber, int capacity) {
    this->flightnumber=flightNumber;
    this->capacity=capacity;
    seats.resize(capacity, "");

}
void Flight::bookSeat(int seatNumber, string passenger) {
    lock_guard<mutex> lock(bookingMutex);

    if(seatNumber <1||seatNumber>capacity) {
        failedBookings++;
        throw InvalidSeatException("Invalid seat number :<");
    }

if(passenger.empty()){
failedBookings++;
throw invalidpassengerException("Passenger name shouldnt be empty");
}
bool full=true;



for(const string& seat:seats){
    
    if(seat.empty()){
        full=false;
        break;
    }
}

if(full){
    failedBookings++;
    throw FlightFullException("flight is full");
}

if(!seats[seatNumber-1].empty()){
    failedBookings++;
    throw SeatAlreadyBookedException("Seat is already booked");}

    seats[seatNumber-1]=passenger;
    successfulBookings++;

}


void Flight::cancelBooking(int seatNumber, string passenger) {
lock_guard<mutex> lock(bookingMutex);
if seatNumber <1||seatNumber>capacity {
    failedBookings++;
    throw InvalidSeatException("Invalid seat number :<");}

if (passenger.empty()){
    failedBookings++;
    throw invalidpassengerException("Passenger name shouldnt be empty ");
}

if(seats[seatNumber-1].empty()){
    throw SeatNotBookedException("Seat is not taken");
}

if(seats[seatNumber-1]!=passenger){
    throw unauthorizedCancellationException("Passenger doesnt owne this seat");
}


seats[seatNumber-1]="";

    
}
int Flight::getAvailableSeats() { 
    lock_guard<mutex> lock(bookingMutex);
    int available=0;
    for(const string& seat:seats){
        if(seat.empty()){
            available++;
        }
    }
    return available;
}
int Flight::getBookedSeats() {
    lock_guard<mutex> lock(bookingMutex);
    int booked=0;
    for(const string& seat:seats){
        if(!seat.empty()){
            booked++;
        }
    }
    return booked;
 }
int Flight::getSuccessfulBookings() { return successfulBookings.load();}
int Flight::getFailedBookings() { return failedBookings.load();}
bool processBooking(Flight& flight, int seatNumber, string passenger) {
    
try {
        flight.bookSeat(seatNumber,passenger);
        return true;

     } 
    catch (const exception& e) {
         return false;
    }

}
