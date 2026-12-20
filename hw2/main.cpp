#include <iostream>
#include <thread>
#include <functional>
#include "flight.h"

using namespace std;

int main() {
    Flight fl("FL100", 100);

    thread workers[3] = {
        thread(processBooking, ref(fl), 5, "Nika"),
        thread(processBooking, ref(fl), 5, "Luka"),
        thread(processBooking, ref(fl), 5, "Mariam")
    };

    for (int i = 0; i < 3; i++) {
        workers[i].join();
    }

    cout << "Booked seats: " << fl.getBookedSeats() << "\n";
    cout << "Available seats: " << fl.getAvailableSeats() << "\n";
    cout << "Successful bookings: " << fl.getSuccessfulBookings() << "\n";
    cout << "Failed bookings: " << fl.getFailedBookings() << "\n";

    return 0;
}