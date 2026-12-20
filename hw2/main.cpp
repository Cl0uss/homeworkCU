#include <iostream>
#include <thread>
#include <functional>
#include "flight.h"

using namespace std;

int main() {
    Flight flight("FL100", 100);

    thread t1(processBooking, ref(flight), 5, "Alice");
    thread t2(processBooking, ref(flight), 5, "Bob");
    thread t3(processBooking, ref(flight), 5, "Charlie");

    t1.join();
    t2.join();
    t3.join();

    cout << "Booked seats: " << flight.getBookedSeats() << endl;
    cout << "Available seats: " << flight.getAvailableSeats() << endl;
    cout << "Successful bookings: " << flight.getSuccessfulBookings() << endl;
    cout << "Failed bookings: " << flight.getFailedBookings() << endl;

    return 0;
}