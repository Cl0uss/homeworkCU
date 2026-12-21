#include "flight.h"
#include <thread>
#include <functional>
using namespace std;

// Each function returns 1 for PASS or 0 for FAIL.

extern "C" int test_initialization() {
    try {
        Flight f("GE101", 4);
        return f.getAvailableSeats() == 4 && f.getBookedSeats() == 0 && f.getSuccessfulBookings() == 0 && f.getFailedBookings() == 0;
    }
    catch (...) {
        return 0;
    }
}

extern "C" int test_booking() {
    try {
        Flight f("GE101", 4);
        f.bookSeat(1, "A");
        return f.getBookedSeats() == 1 && f.getAvailableSeats() == 3 && f.getSuccessfulBookings() == 1;
    }
    catch (...) {
        return 0;
    }
}

extern "C" int test_multiple_bookings() {
    try {
        Flight f("GE101", 4);
        f.bookSeat(1, "A");
        f.bookSeat(4, "B");
        return f.getBookedSeats() == 2;
    }
    catch (...) {
        return 0;
    }
}

extern "C" int test_invalid_seat() {
    try {
        Flight f("GE101", 4);
        try { f.bookSeat(5, "A"); }
        catch (const InvalidSeatException&) { return f.getFailedBookings() == 1; }
        return 0;
    }
    catch (...) {
        return 0;
    }
}

extern "C" int test_negative_seat() {
    try {
        Flight f("GE101", 4);
        try { f.bookSeat(-1, "A"); }
        catch (const InvalidSeatException&) { return 1; }
        return 0;
    }
    catch (...) {
        return 0;
    }
}

extern "C" int test_empty_passenger() {
    try {
        Flight f("GE101", 4);
        try { f.bookSeat(1, ""); }
        catch (const InvalidPassengerException&) { return 1; }
        return 0;
    }
    catch (...) {
        return 0;
    }
}

extern "C" int test_duplicate_booking() {
    try {
        Flight f("GE101", 4);
        f.bookSeat(1, "A");
        try { f.bookSeat(1, "B"); }
        catch (const SeatAlreadyBookedException&) { return f.getBookedSeats() == 1; }
        return 0;
    }
    catch (...) {
        return 0;
    }
}

extern "C" int test_cancellation() {
    try {
        Flight f("GE101", 4);
        f.bookSeat(1, "A");
        f.cancelBooking(1, "A");
        return f.getBookedSeats() == 0 && f.getSuccessfulBookings() == 1;
    }
    catch (...) {
        return 0;
    }
}

extern "C" int test_empty_seat_cancellation() {
    try {
        Flight f("GE101", 4);
        try { f.cancelBooking(1, "A"); }
        catch (const SeatNotBookedException&) { return 1; }
        return 0;
    }
    catch (...) {
        return 0;
    }
}

extern "C" int test_unauthorized_cancellation() {
    try {
        Flight f("GE101", 4);
        f.bookSeat(1, "A");
        try { f.cancelBooking(1, "B"); }
        catch (const UnauthorizedCancellationException&) { return f.getBookedSeats() == 1; }
        return 0;
    }
    catch (...) {
        return 0;
    }
}

extern "C" int test_rebooking() {
    try {
        Flight f("GE101", 4);
        f.bookSeat(1, "A");
        f.cancelBooking(1, "A");
        f.bookSeat(1, "B");
        return f.getBookedSeats() == 1 && f.getSuccessfulBookings() == 2;
    }
    catch (...) {
        return 0;
    }
}

extern "C" int test_full_flight() {
    try {
        Flight f("GE101", 4);
        for (int i = 1; i <= 4; i++) {
            f.bookSeat(i, "A");
        }
        try { f.bookSeat(1, "B"); }
        catch (const FlightFullException&) { return 1; }
        return 0;
    }
    catch (...) {
        return 0;
    }
}

extern "C" int test_same_seat_threads() {
    try {
        Flight f("GE101", 4);
        thread a(processBooking, ref(f), 1, "A");
        thread b(processBooking, ref(f), 1, "B");
        a.join();
        b.join();
        return f.getBookedSeats() == 1 && f.getSuccessfulBookings() == 1 && f.getFailedBookings() == 1;
    }
    catch (...) {
        return 0;
    }
}

extern "C" int test_different_seat_threads() {
    try {
        Flight f("GE101", 4);
        thread a(processBooking, ref(f), 1, "A");
        thread b(processBooking, ref(f), 2, "B");
        thread c(processBooking, ref(f), 3, "C");
        thread d(processBooking, ref(f), 4, "D");
        a.join();
        b.join();
        c.join();
        d.join();
        return f.getBookedSeats() == 4 && f.getFailedBookings() == 0;
    }
    catch (...) {
        return 0;
    }
}

extern "C" int test_stress() {
    try {
        Flight f("GE101", 4);
        Flight g("GE102", 50);
        vector<thread> workers;
        for (int i = 0; i < 100; i++) {
            workers.push_back(thread(processBooking, ref(g), i % 50 + 1, to_string(i)));
        }
        for (int i = 0; i < 100; i++) {
            workers[i].join();
        }
        return g.getBookedSeats() == 50 && g.getAvailableSeats() == 0 && g.getSuccessfulBookings() == 50 && g.getFailedBookings() == 50;
    }
    catch (...) {
        return 0;
    }
}

extern "C" int test_worker_result() {
    try {
        Flight f("GE101", 4);
        return !processBooking(f, 0, "A") && processBooking(f, 1, "A") && f.getFailedBookings() == 1 && f.getSuccessfulBookings() == 1;
    }
    catch (...) {
        return 0;
    }
}

extern "C" int test_invalid_cancellation() {
    try {
        Flight f("GE101", 4);
        bool invalidSeat = false;
        bool invalidPassenger = false;
        try { f.cancelBooking(0, "A"); }
        catch (const InvalidSeatException&) { invalidSeat = true; }
        try { f.cancelBooking(1, ""); }
        catch (const InvalidPassengerException&) { invalidPassenger = true; }
        return invalidSeat && invalidPassenger && f.getFailedBookings() == 0;
    }
    catch (...) {
        return 0;
    }
}
