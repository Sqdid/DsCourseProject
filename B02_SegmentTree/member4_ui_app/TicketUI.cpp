#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include "TicketUI.h"
using namespace std;

const char* stateMsg(State s)
{
    if (s == OK) return "操作成功";
    if (s == ERR_RANGE) return "站点区间越界";
    if (s == ERR_NO_TICKET) return "余票不足";
    if (s == ERR_INVALID) return "参数非法";
    return "文件读写失败";
}

static bool readInt(int& x)
{
    if (!(cin >> x))
    {
        cin.clear();
        cin.ignore(1024, '\n');
        return false;
    }
    return true;
}

void printMenu()
{
    cout << "\n========== 高铁区间余票调度系统 ==========\n";
    cout << " 1. 查看线路余票与订单    2. 查询区间余票\n";
    cout << " 3. 购买车票              4. 办理退票\n";
    cout << " 5. 车厢调座              6. 区段统计与上座率\n";
    cout << " 7. 线段树 vs 暴力压测    8. 从 line.txt 重新加载\n";
    cout << " 9. 导出统计报告          0. 退出系统\n";
    cout << "==========================================\n";
    cout << "请输入选项：";
}

void showLineStatus(TicketSystem& sys)
{
    vector<OrderRecord> orders;
    SegmentTree seg;
    vector<string> stations;
    vector<int> seats;
    int cap = 0;
    sys.getAll(orders, seg, stations, cap);
    sys.getAllSegmentSeats(seats);

    cout << "\n--- 高铁线路余票（满员：" << cap << "）---\n";
    if (stations.size() < 2)
    {
        cout << "当前没有线路数据。\n";
    }
    else
    {
        for (int i = 0; i + 1 < (int)stations.size() && i < (int)seats.size(); i++)
        {
            cout << " [" << i << "]" << stations[i] << " -> [" << i + 1 << "]" << stations[i + 1]
                 << "  余票：" << seats[i] << "/" << cap << "\n";
        }
    }

    cout << "\n最近订单（共 " << orders.size() << " 条）：\n";
    int start = (int)orders.size() > 6 ? (int)orders.size() - 6 : 0;
    for (int i = start; i < (int)orders.size(); i++)
    {
        cout << " #" << orders[i].orderId + 1 << " [" << (orders[i].type == 1 ? "购票" : "退票") << "] ";
        if (orders[i].fromStation >= 0 && orders[i].fromStation < (int)stations.size() &&
            orders[i].toStation >= 0 && orders[i].toStation < (int)stations.size())
            cout << stations[orders[i].fromStation] << " -> " << stations[orders[i].toStation];
        else
            cout << orders[i].fromStation << " -> " << orders[i].toStation;
        cout << "  " << orders[i].count << " 张\n";
    }
}

void run()
{
    system("chcp 65001 > nul");
    srand((unsigned)time(NULL));

    TicketSystem sys;
    TicketBenchTool tool;
    BenchResult bench = { 0, 0, 0.0, 0.0 };

    if (tool.loadFromFile("line.txt", sys) != OK)
    {
        vector<string> defStations = { "北京", "秦皇岛", "沈阳", "长春", "哈尔滨" };
        sys.initLine(defStations, 1000);
        tool.addSystem(sys);
    }

    int choice = -1;
    while (true)
    {
        printMenu();
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(1024, '\n');
            cout << "输入无效，请重新输入数字。\n";
            continue;
        }

        if (choice == 0)
        {
            cout << "已退出系统。\n";
            break;
        }
        else if (choice == 1)
        {
            showLineStatus(sys);
        }
        else if (choice == 2)
        {
            int from = 0, to = 0, rem = 0;
            cout << "输入起点站下标：";
            if (!readInt(from))
            {
                cout << "输入无效。\n";
                continue;
            }
            cout << "输入终点站下标：";
            if (!readInt(to))
            {
                cout << "输入无效。\n";
                continue;
            }
            State s = sys.queryRemain(from, to, rem);
            if (s == OK)
                cout << "区间 [" << from << " -> " << to << "] 最多可购 " << rem << " 张。\n";
            else
                cout << stateMsg(s) << "\n";
        }
        else if (choice == 3)
        {
            int from = 0, to = 0, cnt = 0;
            cout << "输入起点站下标：";
            if (!readInt(from))
            {
                cout << "输入无效。\n";
                continue;
            }
            cout << "输入终点站下标：";
            if (!readInt(to))
            {
                cout << "输入无效。\n";
                continue;
            }
            cout << "输入购票张数：";
            if (!readInt(cnt))
            {
                cout << "输入无效。\n";
                continue;
            }
            cout << stateMsg(sys.buyTicket(from, to, cnt)) << "\n";
        }
        else if (choice == 4)
        {
            int from = 0, to = 0, cnt = 0;
            cout << "输入起点站下标：";
            if (!readInt(from))
            {
                cout << "输入无效。\n";
                continue;
            }
            cout << "输入终点站下标：";
            if (!readInt(to))
            {
                cout << "输入无效。\n";
                continue;
            }
            cout << "输入退票张数：";
            if (!readInt(cnt))
            {
                cout << "输入无效。\n";
                continue;
            }
            cout << stateMsg(sys.refundTicket(from, to, cnt)) << "\n";
        }
        else if (choice == 5)
        {
            int delta = 0;
            cout << "输入全线增减座位数（正数加挂，负数缩编）：";
            if (!readInt(delta))
            {
                cout << "输入无效。\n";
                continue;
            }
            cout << stateMsg(sys.adjustCapacity(delta)) << "\n";
        }
        else if (choice == 6)
        {
            int from = 0, to = 0;
            RangeStats st = { 0, 0, 0 };
            double rate = 0.0;
            cout << "输入区段起点下标：";
            if (!readInt(from))
            {
                cout << "输入无效。\n";
                continue;
            }
            cout << "输入区段终点下标：";
            if (!readInt(to))
            {
                cout << "输入无效。\n";
                continue;
            }
            State s = sys.getSectionStats(from, to, st, rate);
            if (s == OK)
                printf("区段 [%d -> %d] 最小余票:%d  最大余票:%d  总余票:%d  平均上座率:%.1f%%\n",
                    from, to, st.minVal, st.maxVal, st.sumVal, rate * 100.0);
            else
                cout << stateMsg(s) << "\n";
        }
        else if (choice == 7)
        {
            cout << "正在执行 2000 站 / 20000 次操作压测...\n";
            State s = tool.runBenchmark(2000, 1000, 20000, bench);
            if (s == OK)
            {
                double ratio = bench.segTreeMs > 0.0001 ? bench.bruteForceMs / bench.segTreeMs : 1.0;
                printf("线段树耗时：%.2f ms\n暴力数组耗时：%.2f ms\n加速比：%.2f 倍\n",
                    bench.segTreeMs, bench.bruteForceMs, ratio);
            }
            else
            {
                cout << stateMsg(s) << "\n";
            }
        }
        else if (choice == 8)
        {
            cout << stateMsg(tool.loadFromFile("line.txt", sys)) << "\n";
        }
        else if (choice == 9)
        {
            State s = tool.saveStatsReport("report.txt", sys, bench);
            tool.addSystem(sys);
            cout << (s == OK ? "已导出到 report.txt" : stateMsg(s)) << "\n";
        }
        else
        {
            cout << "请输入 0~9 之间的选项。\n";
        }
    }
}
