#pragma once
#include <string>
#include <vector>
#include "../common/State.h"
#include "../common/Type.h"
#include "../member2_ticket_sys/TicketSystem.h"

class TicketBenchTool
{
public:
    State loadFromFile(const std::string& path, TicketSystem& sys);
    State saveStatsReport(const std::string& path, TicketSystem& sys, const BenchResult& bench);
    State generateRandomOrders(int stationCount, int orderCount, std::vector<OrderRecord>& outOrders);
    State runBenchmark(int stationCount, int seats, int opCount, BenchResult& outResult);
};

const char* stateMsg(State s);
void printMenu();
void showLineStatus(TicketSystem& sys);
void run();
