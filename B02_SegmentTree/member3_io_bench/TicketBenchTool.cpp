#include"TicketBenchTool.h"

void TicketBenchTool::releasePointer()
{
    if(!ticketSystem.empty())
    {
        std::vector<TicketSystem>().swap(ticketSystem);
    }
}

State TicketBenchTool::generateRandomOrders(int stationCount, int orderCount, std::vector<OrderRecord>& outOrders)
{
    srand(static_cast<unsigned int>(time(nullptr)));
    OrderRecord newRecord;
    outOrders.resize(orderCount);
    for(int i=0;i<orderCount;i++)
    {
        newRecord.orderId=i+1;
        newRecord.fromStation=rand() % stationCount +1;
        newRecord.toStation=rand() % stationCount +1;
        while(newRecord.fromStation==newRecord.toStation)
        {
            newRecord.toStation=rand()% stationCount +1;
        };
        newRecord.count=rand() % 300;
        newRecord.type=rand() % 2;
        outOrders.push_back(newRecord);
    }
    return State::OK;
}

void TicketBenchTool::runBenchmark(int stationCount, int seats, int opCount, BenchResult& outResult)
{
    clock_t start, end;
    start=clock();

    end=clock();
    outResult.segTreeMs=static_cast<double>(end- start) / CLOCKS_PER_SEC;

    start=clock();

    end=clock();
    outResult.bruteForceMs=static_cast<double>(end - start) / CLOCKS_PER_SEC;

    return;
}