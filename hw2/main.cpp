#include <iostream>
#include <thread>
#include <functional>
#include "flight.h"
using namespace std;

int main() {
    // TODO: Create a flight, start threads, join them and print results.

    Flight flight("FL101", 100);
    thread t1(processBooking,ref(flight),5,"Gio");
    thread t2(processBooking,ref(flight),5,"Andro");
    thread t3(processBooking,ref(flight),5,"Data");

    t1.join();
    t2.join();
    t3.join();

    std::cout << "Booked seats: " << flight.getBookedSeats() << "\n";
    std::cout << "Available seats: " << flight.getAvailableSeats() << "\n";
    std::cout << "Successful bookings: " << flight.getSuccessfulBookings() << "\n";
    std::cout << "Failed bookings: " << flight.getFailedBookings() << "\n";

    return 0;
}
