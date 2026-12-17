#pragma once

struct RangeStats//车站区间统计
{
    int sumVal;//票数之和
    int minVal;//最小票数
    int maxVal;//最大票数
};

struct OrderRecord//订单记录
{
    int orderId;//订单编号
    int fromStation;//出发站点
    int toStation;//终点站
    int count;//该记录的票数数量
    int type;//0表示退票，1表示购票记录
};

struct BenchResult
{
    int stationCount;//站点数
    int opCount;//操作数量
    double segTreeMs;//线段树操作耗时
    double bruteForceMs;//暴力操作耗时
};