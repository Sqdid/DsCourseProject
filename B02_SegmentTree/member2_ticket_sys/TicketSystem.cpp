#include "TicketSystem.h"
TicketSystem::TicketSystem() {

}
TicketSystem::~TicketSystem() {

}

State TicketSystem::initLine(const std::vector<std::string> &stations, int seats) {
    if (seats <=0) {
        return State::ERR_INVALID;
    }
    if (stations.size() <2) {
        return State::ERR_INVALID;
    }
    int size=stations.size();
    std::vector<int> initTree (size-1,seats);
    State state=this->segmentTree.build(initTree);
    if (state!=State::OK) {
        return state;
    }
    this->pos=stations;
    this->orders.clear();
    this->capacity=seats;
    return State::OK;
}
State TicketSystem::queryRemain(int from, int to, int& outRemain) {
    RangeStats outStats;
    if (from<0||to>=this->pos.size()||from>=to) {
        return State::ERR_RANGE;
    }
    State state=segmentTree.rangeQuery(from, to-1, outStats);
    if (state!=State::OK) {
        return state;
    }
    outRemain = outStats.minVal;
    return State::OK;
}

State TicketSystem::buyTicket(int from, int to, int count) {
    if (from<0||to>=this->pos.size()||from>=to) {
        return State::ERR_RANGE;
    }
    if (count<=0) {
        return State::ERR_INVALID;
    }
    RangeStats outStats;
    State state=segmentTree.rangeQuery(from, to-1, outStats);
    if (state!=State::OK) {
        return state;
    }
    int min=outStats.minVal;
    if (count>min) {
        return State::ERR_NO_TICKET;
    }
    else {
        OrderRecord order;
        order.orderId=this->orders.size();
        order.fromStation=from;
        order.toStation=to;
        order.count=count;
        order.type=1;
        state=this->segmentTree.rangeAdd(from, to-1, -count);
        if (state!=State::OK) {
            return state;
        }
        this->orders.push_back(order);
        return State::OK;
    }

}

State TicketSystem::refundTicket(int from, int to, int count) {
    if (from<0||to>=this->pos.size()||from>=to) {
        return State::ERR_RANGE;
    }
    RangeStats outStats;
    if (count<=0) {
        return State::ERR_INVALID;
    }
    State state=segmentTree.rangeQuery(from, to-1, outStats);
    if (state!=State::OK) {
        return state;
    }
    int max=outStats.maxVal;
    if (count>this->capacity-max) {
        return State::ERR_INVALID;
    }
    else {
        OrderRecord order;
        order.orderId=this->orders.size();
        order.fromStation=from;
        order.toStation=to;
        order.count=count;
        order.type=0;
        state=this->segmentTree.rangeAdd(from, to-1, count);
        if (state!=State::OK) {
            return state;
        }
        this->orders.push_back(order);
        return State::OK;
    }
}

State TicketSystem::adjustCapacity(int delta) {
    if (pos.size()<2) {
        return State::ERR_INVALID;
    }
    if (delta<0) {
        RangeStats outStats;
        State state=segmentTree.rangeQuery(0,segmentTree.size()-1,outStats);
        if (state!=State::OK) {
            return state;
        }
        int min=outStats.minVal;
        if (min+delta<0) {
            return State::ERR_INVALID;
        }
    }
    State state=segmentTree.rangeAdd(0,segmentTree.size()-1,delta);
    if (state!=State::OK) {
        return state;
    }
    this->capacity+=delta;
    return State::OK;
}


State TicketSystem::getSectionStats(int from, int to, RangeStats &outStats, double &outLoadRate) {
    if (from<0||to>=this->pos.size()||from>=to) {
        return State::ERR_RANGE;
    }
    State state=segmentTree.rangeQuery(from,to-1,outStats);
    if (state!=State::OK) {
        return state;
    }
    int sum=outStats.sumVal;
    int length=to-from;
    if (this->capacity==0) {
        outLoadRate=0;
    }
    else {
        outLoadRate=1.0-static_cast<double>(sum)/(static_cast<double>(length) * capacity);
    }
    return State::OK;
}

State TicketSystem::getAllSegmentSeats(std::vector<int> &outSeats) {
    outSeats.clear();
    State state;
    for (int i=0;i<this->segmentTree.size();i++) {
        RangeStats outStats;
        state=this->segmentTree.rangeQuery(i,i,outStats);
        if (state!=State::OK) {
            return state;
        }
        outSeats.push_back(outStats.minVal);
    }
    return State::OK;
}

State TicketSystem::getAll(std::vector<OrderRecord> &outOrders, SegmentTree &outSegmentTree, std::vector<std::string> &outStations, int &outCapacity) {
    outOrders=this->orders;
    outCapacity=this->capacity;
    outSegmentTree=this->segmentTree;
    outStations=this->pos;
    return State::OK;
}



