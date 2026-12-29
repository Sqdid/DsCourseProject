#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include "TicketSystem.h"
#include <cmath>
#include <iostream>

int main() {
    TicketSystem sys;
    std::vector<std::string> names{"A", "B", "C", "D"}, saved;
    std::vector<OrderRecord> orders;
    SegmentTree tree;
    int capacity = 0, remain = -1;
    RangeStats s{};
    double load = -1;
    auto seats = [&](std::vector<int> expected) {
        std::vector<int> actual;
        return sys.getAllSegmentSeats(actual) == OK && actual == expected;
    };
    assert(sys.adjustCapacity(1) == ERR_INVALID);
    assert(sys.initLine({"A"}, 3) == ERR_INVALID);
    assert(sys.initLine(names, 0) == ERR_INVALID);
    assert(sys.initLine(names, 5) == OK && seats({5, 5, 5}));
    assert(sys.queryRemain(-1, 2, remain) == ERR_RANGE);
    assert(sys.buyTicket(1, 1, 1) == ERR_RANGE);
    assert(sys.refundTicket(3, 1, 1) == ERR_RANGE);
    assert(sys.getSectionStats(0, 4, s, load) == ERR_RANGE);
    assert(sys.buyTicket(0, 1, 0) == ERR_INVALID);
    assert(sys.refundTicket(1, 2, -1) == ERR_INVALID);

    assert(sys.buyTicket(0, 2, 3) == OK && seats({2, 2, 5}));
    assert(sys.buyTicket(1, 3, 2) == OK && seats({2, 0, 3}));
    assert(sys.queryRemain(0, 3, remain) == OK && remain == 0);
    assert(sys.queryRemain(2, 3, remain) == OK && remain == 3);
    assert(sys.buyTicket(0, 3, 1) == ERR_NO_TICKET);
    assert(sys.refundTicket(1, 3, 3) == ERR_INVALID);
    assert(sys.adjustCapacity(-1) == ERR_INVALID && seats({2, 0, 3}));
    assert(sys.refundTicket(1, 3, 1) == OK && seats({2, 1, 4}));
    assert(sys.getSectionStats(0, 3, s, load) == OK);
    assert(s.sumVal == 7 && s.minVal == 1 && s.maxVal == 4);
    assert(std::abs(load - 8.0 / 15) < 1e-9);
    assert(sys.adjustCapacity(-1) == OK && seats({1, 0, 3}));
    assert(sys.adjustCapacity(2) == OK && seats({3, 2, 5}));
    assert(sys.getAll(orders, tree, saved, capacity) == OK);
    assert(saved == names && capacity == 6 && tree.size() == 3);
    assert(orders.size() == 3);
    const OrderRecord expected[] = {{0,0,2,3,1}, {1,1,3,2,1}, {2,1,3,1,0}};
    for (int i = 0; i < 3; ++i) {
        const auto &a = orders[i], &b = expected[i];
        assert(a.orderId == b.orderId && a.type == b.type && a.count == b.count);
        assert(a.fromStation == b.fromStation && a.toStation == b.toStation);
    }
    assert(sys.initLine({"X", "Y"}, 2) == OK && seats({2}));
    assert(sys.getAll(orders, tree, saved, capacity) == OK && orders.empty());
    assert(sys.adjustCapacity(-2) == OK);
    assert(sys.getSectionStats(0, 1, s, load) == OK && load == 0 && s.sumVal == 0);
    std::cout << "PASS member2: ticket lifecycle and boundaries\n";
}
