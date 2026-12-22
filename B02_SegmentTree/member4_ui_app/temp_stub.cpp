#include <fstream>
#include <cstdlib>
#include <chrono>
#include "TicketUI.h"

State TicketBenchTool::loadFromFile(const std::string& path, TicketSystem& sys)
{
    std::ifstream in(path);
    if (!in.is_open()) return ERR_IO;
    int n = 0, seats = 0;
    if (!(in >> n >> seats) || n < 2 || seats <= 0) return ERR_INVALID;
    std::vector<std::string> stations(n);
    for (int i = 0; i < n; i++) in >> stations[i];
    State s = sys.initLine(stations, seats);
    if (s != OK) return s;

    std::string op;
    int a = 0, b = 0, c = 0, rem = 0;
    while (in >> op)
    {
        if (op == "BUY" && (in >> a >> b >> c)) sys.buyTicket(a, b, c);
        else if (op == "REFUND" && (in >> a >> b >> c)) sys.refundTicket(a, b, c);
        else if (op == "QUERY" && (in >> a >> b)) sys.queryRemain(a, b, rem);
    }
    return OK;
}

State TicketBenchTool::saveStatsReport(const std::string& path, TicketSystem& sys, const BenchResult& bench)
{
    std::ofstream out(path);
    if (!out.is_open()) return ERR_IO;
    std::vector<OrderRecord> orders;
    SegmentTree seg;
    std::vector<std::string> stations;
    std::vector<int> seats;
    int cap = 0;
    sys.getAll(orders, seg, stations, cap);
    sys.getAllSegmentSeats(seats);

    out << "Stations: " << stations.size() << ", Capacity: " << cap << "\n";
    for (size_t i = 0; i < seats.size(); i++)
        out << stations[i] << " -> " << stations[i + 1] << ": " << seats[i] << "\n";
    out << "Orders: " << orders.size() << "\n";
    if (bench.opCount > 0)
    {
        out << "Benchmark (" << bench.stationCount << " stations, " << bench.opCount << " ops): "
            << "SegTree=" << bench.segTreeMs << "ms, Brute=" << bench.bruteForceMs << "ms\n";
    }
    return OK;
}

State TicketBenchTool::generateRandomOrders(int stationCount, int orderCount, std::vector<OrderRecord>& outOrders)
{
    if (stationCount < 2 || orderCount <= 0) return ERR_INVALID;
    outOrders.clear();
    for (int i = 0; i < orderCount; i++)
    {
        int a = rand() % (stationCount - 1);
        int b = a + 1 + rand() % (stationCount - 1 - a);
        OrderRecord rec = { i, a, b, 1 + rand() % 5, (rand() % 10 == 0) ? 1 : 0 };
        outOrders.push_back(rec);
    }
    return OK;
}

State TicketBenchTool::runBenchmark(int stationCount, int seats, int opCount, BenchResult& outResult)
{
    if (stationCount < 2 || seats <= 0 || opCount <= 0) return ERR_INVALID;
    int segN = stationCount - 1;
    std::vector<int> init(segN, seats), brute(segN, seats);
    SegmentTree st;
    st.build(init);

    std::vector<int> ls(opCount), rs(opCount), opType(opCount), cnt(opCount);
    for (int i = 0; i < opCount; i++)
    {
        int a = rand() % segN;
        int b = a + rand() % (segN - a);
        ls[i] = a;
        rs[i] = b;
        opType[i] = (i % 20 == 0) ? 1 : 0;
        if (opType[i] == 1 && rs[i] - ls[i] > 5) rs[i] = ls[i] + 5;
        cnt[i] = 1 + rand() % 3;
    }

    long long check1 = 0, check2 = 0;
    auto t1 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < opCount; i++)
    {
        RangeStats stRes;
        if (opType[i] == 0)
        {
            st.rangeQuery(ls[i], rs[i], stRes);
            check1 += stRes.minVal;
        }
        else
        {
            st.rangeQuery(ls[i], rs[i], stRes);
            if (stRes.minVal >= cnt[i]) st.rangeAdd(ls[i], rs[i], -cnt[i]);
        }
    }
    auto t2 = std::chrono::high_resolution_clock::now();

    auto t3 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < opCount; i++)
    {
        int mn = brute[ls[i]];
        for (int j = ls[i] + 1; j <= rs[i]; j++)
            if (brute[j] < mn) mn = brute[j];
        if (opType[i] == 0) check2 += mn;
        else if (mn >= cnt[i])
        {
            for (int j = ls[i]; j <= rs[i]; j++) brute[j] -= cnt[i];
        }
    }
    auto t4 = std::chrono::high_resolution_clock::now();

    outResult.stationCount = stationCount;
    outResult.opCount = opCount;
    outResult.segTreeMs = std::chrono::duration<double, std::milli>(t2 - t1).count();
    outResult.bruteForceMs = std::chrono::duration<double, std::milli>(t4 - t3).count();
    return (check1 == check2) ? OK : ERR_INVALID;
}
