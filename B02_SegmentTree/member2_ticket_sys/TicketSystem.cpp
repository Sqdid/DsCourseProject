#include "TicketSystem.h"
TicketSystem::TicketSystem() {

}
TicketSystem::~TicketSystem() {

}

State TicketSystem::initLine(const std::vector<std::string> &stations, int seats) {
    if (seats >=0) {
        this->capacity = seats;
    }
    else {
        return State::ERR_INVALID;
    }
    if (stations.size() >=0) {
        this->pos = stations;
    }
    else {
        return State::ERR_INVALID;
    }
    return State::OK;
}
State TicketSystem::queryRemain(int from, int to, int& outRemain) {

}
