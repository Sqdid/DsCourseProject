#pragma once
#include <string>
#include <vector>
class TicketSystem {
    private:
    SegmentTree<long long> segmentTree;
    std::vector<std::string> pos;
    int capacity;
    std::vector<OrderRecord> orders;
    public:
    TicketSystem();
    ~TicketSystem();
    B02Status initLine(const std::vector<std::string>& stations, int seats);//初始化线路和区间余票
    B02Status queryRemain(int from, int to, long long& outRemain);//获取最小余票
    B02Status buyTicket(int from, int to, int count);//检查余票，足够则-count,记录订单
    B02Status refundTicket(int from, int to, int count);//+count并记录订单
    B02Status adjustCapacity(int delta);//全线统一增减座位
    B02Status getSectionStats(int from, int to, RangeStats& outStats, double& outLoadRate);//区间查询
    B02Status getAllSegmentSeats(std::vector<long long>& outSeats);//导出相邻区间余票
};
