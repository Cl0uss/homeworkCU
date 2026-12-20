#include <iostream>
#include <thread>
#include <functional>
#include "flight.h"
using namespace std;

int main() {
     Flight flight("AB123", 100);


    thread t1(processBooking, ref(flight), 5, "Alice");
    thread t2(processBooking, ref(flight), 5, "Bob");
    thread t3(processBooking, ref(flight), 5, "Carol");


    t1.join();
    t2.join();
    t3.join();

    cout << "Booked seats: " << flight.getBookedSeats() << '\n';
    cout << "Available seats: " << flight.getAvailableSeats() << '\n';
    cout << "Successful bookings: " << flight.getSuccessfulBookings() << '\n';
    cout << "Failed bookings: " << flight.getFailedBookings() << '\n';
    return 0;
}
