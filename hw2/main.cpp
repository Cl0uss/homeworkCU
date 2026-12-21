#include <iostream>
#include <thread>
#include <functional>
#include "flight.h"
using namespace std;
Flight flight("dhdhd1", 100);
int main() {
    // TODO: Create a flight, start threads, join them and print results.
    thread t1(processBooking, ref(flight), 40, "beqa");
    thread t2(processBooking, ref(flight), 40, "luka");
    thread t3(processBooking, ref(flight), 10, "Gio");

    t1.join();
    t2.join();
    t3.join();

    cout << "Booked seats: " << flight.getBookedSeats() << '\n';
    cout << "Available seats: " << flight.getAvailableSeats() << '\n';
    cout << "Successful bookings: " << flight.getSuccessfulBookings() << '\n';
    cout << "Failed bookings: " << flight.getFailedBookings() << '\n';
    
}