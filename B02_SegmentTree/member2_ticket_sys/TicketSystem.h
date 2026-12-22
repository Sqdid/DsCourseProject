#pragma once
#include <string>
#include <vector>
#include "../common/State.h"
#include "../common/Type.h"
#include "../member1_segtree_adt/SegmentTree.h"
class TicketSystem {
    private:
    SegmentTree segmentTree;
    std::vector<std::string> pos;
    int capacity=0;
    std::vector<OrderRecord> orders;
    public:
    TicketSystem();
    ~TicketSystem();
    State initLine(const std::vector<std::string>& stations, int seats);//初始化线路和区间余票
    State queryRemain(int from, int to, int& outRemain);//获取最小余票
    State buyTicket(int from, int to, int count);//检查余票，足够则-count,记录订单
    State refundTicket(int from, int to, int count);//+count并记录订单
    State adjustCapacity(int delta);//全线统一增减座位
    State getSectionStats(int from, int to, RangeStats& outStats, double& outLoadRate);//区间查询
    State getAllSegmentSeats(std::vector<int>& outSeats);//导出相邻区间余票
    State getAll(std::vector<OrderRecord>& outOrders,SegmentTree& outSegmentTree,std::vector<std::string>& outStations,int &outCapacity);
};
