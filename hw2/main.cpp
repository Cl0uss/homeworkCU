#include <iostream>
#include <thread>
#include <functional>
#include "flight.h"
using namespace std;

int main() {
  
Flight flight("ID000", 7);

thread t1(proccecessBooking, ref(flight),1, "Nikolozi");//random
thread t2(proccecessBooking, ref(flight),2, "Luka"); //me
thread t3(proccecessBooking, ref(flight),3, "Niko"); //prof

t1.join();
t2.join();
t3.join();

cout<<"Available seats:"<<flight.getAvailableSeats()<<endl;
cout<<"Booked seats: "<<flight.getBookedSeats()<<endl;
cout<<"failed bookings:"<<flight.getFailedBookings()<<endl;
cout<<"successful bookings"<<flight.getSuccessfulBookings()<<endl;



    return 0;
}
