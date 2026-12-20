#include <iostream>
#include <thread>
#include <functional>
#include "flight.h"

using namespace std;

Flight a("1", 100);


void removebro(int seat, string name){
    a.cancelBooking(seat, name); //nobody asked me to add this but it's here justin case 
}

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