#include <iostream>

// Follow the steps below to use this file

// 1. In main file add the following include 
// #include "NewFile1.cpp"
#pragma once
#include <string>
#include <vector>
#include <mutex>
#include <atomic>
#include "exceptions.h"
using namespace std;

class Flight {
private:
    string flightNumber;
    int capacity;
    vector<string> seats;
    mutex bookingMutex;
    atomic<int> successfulBookings{0};
    atomic<int> failedBookings{0};
public:
    Flight(string flightNumber, int capacity);
    void bookSeat(int seatNumber, string passenger);
    void cancelBooking(int seatNumber, string passenger);
    int getAvailableSeats();
    int getBookedSeats();
    int getSuccessfulBookings();
    int getFailedBookings();
};

bool processBooking(Flight& flight, int seatNumber, string passenger);
