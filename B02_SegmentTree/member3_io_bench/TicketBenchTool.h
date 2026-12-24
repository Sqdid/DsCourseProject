#ifndef TICKETBENCHTOOL_H
#define TICKETBENCHTOOL_H

#include "../common/State.h"
#include "../common/Type.h"
#include "../member1_segtree_adt/SegmentTree.h"
#include "../member2_ticket_sys/TicketSystem.h"
#include<cstdio>
#include<cstdlib>
#include<cctype>
#include<ctime>
#include<string>
#include<sstream>
#include<vector>
#include<random>

class TicketBenchTool
{
    private:
    std::vector<TicketSystem> ticketSystem;   
    void releasePointer(); 
    public:
    TicketBenchTool() : ticketSystem() {}
    ~TicketBenchTool() { releasePointer(); }
    void addSystem(TicketSystem system);
    State loadFromFile(const std::string& path, TicketSystem& sys);
    State saveFile(const std::string& path, TicketSystem& system);
    State generateRandomOrders(int stationCount, int orderCount, std::vector<OrderRecord>& outOrders);
    State saveStatsReport(const std::string& path, TicketSystem& sys, const BenchResult& bench);
    State runBenchmark(int stationCount, int seats, int opCount, BenchResult& outResult);
};

#endif