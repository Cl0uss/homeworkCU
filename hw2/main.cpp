#include <iostream>
#include <thread>
#include <functional>
#include "flight.h"
using namespace std;

int main() {
    // TODO: Create a flight, start threads, join them and print results.
    Flight flight("FL099",100);

    thread t1(processBooking, ref(flight), 5, "Charlie");
    thread t2(processBooking, ref(flight), 5, "matt");
    thread t3(processBooking, ref(flight), 5, "ada");

    t1.join();
    t2.join();
    t3.join();

    cout << "Booked seats: " << flight.getBookedSeats() << endl;
    cout << "Available seats: " << flight.getAvailableSeats() << endl;
    cout << "Successful bookings: " << flight.getSuccessfulBookings() << endl;
    cout << "Failed bookings: " << flight.getFailedBookings() << endl;
    
    return 0;
}
