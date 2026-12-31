#include <iostream>
#include <string>
#include "../src/warehouse_map.h"
#include "../src/reservation_table.h"

static int failures = 0;
static void check(bool ok, const std::string& name) {
    if (!ok) { std::cout << "FAIL: " << name << "\n"; failures++; }
}

int main() {
    ReservationTable t(13, 9);

    // locations
    check(t.is_free(Coords(5, 4), 7), "nothing reserved yet: free");
    t.reserve(Coords(5, 4), 7);
    check(!t.is_free(Coords(5, 4), 7), "reserved location is taken at that tick");
    check(t.is_free(Coords(5, 4), 6), "same location, earlier tick is still free");
    check(t.is_free(Coords(5, 4), 8), "same location, later tick is still free");
    check(t.is_free(Coords(6, 4), 7), "next location, same tick is still free");
    check(t.is_free(Coords(4, 5), 7), "different location, same tick is still free");

    // keys must not mix different (location, tick) pairs
    t.reserve(Coords(0, 0), 13);
    check(t.is_free(Coords(0, 1), 0), "(0,1) at tick 0 is not confused with (0,0) at tick 13");
    check(!t.is_free(Coords(0, 0), 13), "(0,0) at tick 13 is taken");

    // moves
    check(!t.blocked(Coords(6, 4), Coords(5, 4), 7), "nothing recorded yet: not blocked");
    t.reserve_move(Coords(5, 4), Coords(6, 4), 7);   // robot A: (5,4) -> (6,4)
    check(t.blocked(Coords(6, 4), Coords(5, 4), 7), "the opposite move at the same tick is blocked");
    check(!t.blocked(Coords(5, 4), Coords(6, 4), 7), "the same move is not blocked by itself");
    check(!t.blocked(Coords(6, 4), Coords(5, 4), 6), "opposite move at another tick is fine");
    check(!t.blocked(Coords(6, 4), Coords(5, 4), 8), "opposite move at a later tick is fine");
    check(!t.blocked(Coords(6, 4), Coords(7, 4), 7), "a different move is fine");

    // the two tables are separate: a move does not reserve a location
    check(t.is_free(Coords(6, 4), 7), "recording a move does not reserve a location");

    // parking: a parked location is blocked from the park tick onward, until unpark
    {
        ReservationTable table(13, 9);
        table.park(Coords(3, 3), 5);
        check(table.is_free(Coords(3, 3), 4), "parked: free before the park tick");
        check(!table.is_free(Coords(3, 3), 5), "parked: blocked at the park tick");
        check(!table.is_free(Coords(3, 3), 500), "parked: blocked long after");
        table.unpark(Coords(3, 3));
        check(table.is_free(Coords(3, 3), 500), "unparked: free again");
    }

    if (failures == 0) std::cout << "ALL PASSED\n";
    return failures == 0 ? 0 : 1;
} // clang++ -std=c++17 -Wall -Wextra tests/test_reservation_table.cpp -o test_reservation_table && ./test_reservation_table