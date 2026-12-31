#define _CRT_SECURE_NO_WARNINGS
#include "TicketBenchTool.h"
#include <cstdio>
#ifdef _WIN32
#include <windows.h>
#endif
#if defined(_MSC_VER)
#pragma execution_character_set("utf-8")
#endif
using namespace std;

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    vector<string> stations = {"A", "B", "C", "D", "E"};
    TicketSystem sys;
    sys.initLine(stations, 10);
    sys.buyTicket(0, 2, 3);
    sys.buyTicket(1, 4, 2);
    TicketBenchTool tool;
    tool.addSystem(sys);
    vector<OrderRecord> orders;
    State state = tool.generateRandomOrders(5, 10, orders);
    printf("(0为正常运行)\n");
    printf("generateRandomOrders:共 %d条订单\n",(int)orders.size());
    for (int i = 0; i < (int)orders.size(); i++)
    {
        printf(" 订单#%d\n", (int)orders[i].orderId);
        printf("%s->%s\n", stations[orders[i].fromStation].c_str(), stations[orders[i].toStation].c_str());
        printf("票数=%d，", (int)orders[i].count);
        if (orders[i].type == 1)
            printf("购票\n");
        else
            printf("退票\n");
    }
    state = tool.saveFile("tickets.txt", sys);
    printf("saveFile:%d\n", (int)state);
    TicketSystem loaded;
    state = tool.loadFromFile("tickets.txt", loaded);
    printf("loadFile:%d\n", (int)state);
    int remain = -1;
    loaded.queryRemain(0, 2, remain);
    printf("读取后 A->C 剩余票数:%d\n", remain);
    BenchResult bench;
    state = tool.runBenchmark(5, 100, 200, bench);
    printf("runBenchmark:%d\n", (int)state);
    printf("站点数=%d\n", bench.stationCount);
    printf("操作数=%d\n", bench.opCount);
    printf("线段树耗时=%f ms\n", bench.segTreeMs);
    printf("暴力耗时=%f ms\n", bench.bruteForceMs);
    state = tool.saveStatsReport("stats.log", sys, bench);
    printf("saveStatsReport:%d\n", (int)state);

    return 0;
}
