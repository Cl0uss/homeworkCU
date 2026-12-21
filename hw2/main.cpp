#include <iostream>
#include <thread>
#include <functional>
#include "flight.h"

using namespace std;

Flight a("1", 100);


int main() {
    thread t1(processBooking, ref(a), 5, "giorgi");
    thread t2(processBooking, ref(a), 5, "david");
    thread t3(processBooking, ref(a), 5, "nika");

    t1.join();
    t2.join();
    t3.join();

    cout << "\nBooked seats: " << a.getBookedSeats() << endl;
    cout << "Available seats: " << a.getAvailableSeats() << endl;
    cout << "Successful bookings: " << a.getSuccessfulBookings() << endl;
    cout << "Failed bookings: " << a.getFailedBookings() << endl;

    return 0;
}