#include <iostream>
#include <graphics.h>
#include <conio.h>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include "TicketUI.h"
#pragma comment(lib, "EasyXw.lib")
using namespace std;

// UTF-8转宽字符，供EasyX显示中文
static void toWide(const char* s, wchar_t* out, int cap)
{
    MultiByteToWideChar(CP_UTF8, 0, s, -1, out, cap);
}

// 弹窗获取输入并转回UTF-8
static bool askLine(const wchar_t* prompt, const wchar_t* title, char* buf, int cap)
{
    wchar_t wbuf[128] = L"";
    if (!InputBox(wbuf, 120, prompt, title, L"", 0, 0, false))
        return false;
    WideCharToMultiByte(CP_UTF8, 0, wbuf, -1, buf, cap, NULL, NULL);
    return true;
}

// 中文站名转站点下标，找不到返回-1
static int findStation(TicketSystem& sys, const char* name)
{
    vector<OrderRecord> orders;
    SegmentTree seg;
    vector<string> stations;
    int cap = 0;
    sys.getAll(orders, seg, stations, cap); // 调成员2获取站点列表
    for (int i = 0; i < (int)stations.size(); i++)
    {
        if (stations[i] == name)
            return i;
    }
    return -1;
}

// 状态码转中文提示
static const wchar_t* stateText(State s)
{
    if (s == OK) return L"操作成功";
    if (s == ERR_RANGE) return L"站点区间越界";
    if (s == ERR_NO_TICKET) return L"余票不足";
    if (s == ERR_INVALID) return L"参数非法";
    return L"文件读写失败";
}

// 画横向柱状图
static void drawBar(int y, const wchar_t* name, double val, double maxVal, const wchar_t* txt, COLORREF col)
{
    settextstyle(20, 0, _T("微软雅黑"));
    settextcolor(RGB(35, 38, 45));
    outtextxy(310, y + 4, name);

    setfillcolor(RGB(225, 232, 242));
    solidroundrect(470, y + 4, 920, y + 34, 6, 6);

    int w = 8;
    if (maxVal > 0 && val > 0)
    {
        w = (int)(val / maxVal * 450);
        if (w < 8) w = 8;
    }
    setfillcolor(col);
    solidroundrect(470, y + 4, 470 + w, y + 34, 6, 6);
    outtextxy(935, y + 4, txt);
}

// 启动加载line.txt，失败则建默认5站线路
void TicketUI::initDefaultData()
{
    if (loaded) return;
    srand((unsigned)time(NULL));
    if (tool.loadFromFile("line.txt", sys) != OK) // 调成员3从文件加载线路与订单
    {
        vector<string> defStations = { "北京", "秦皇岛", "沈阳", "长春", "哈尔滨" };
        sys.initLine(defStations, 1000); // 调成员2初始化线路（底层成员1建线段树）
        tool.addSystem(sys);             // 同步给成员3工具对象
    }
    loaded = true;
}

// 画欢迎界面
void TicketUI::drawStartUI()
{
    initgraph(1200, 720);
    setbkcolor(RGB(240, 248, 255));
    cleardevice();
    setlinecolor(RGB(60, 90, 150));
    setfillcolor(WHITE);
    settextcolor(RGB(30, 50, 100));
    setbkmode(TRANSPARENT);

    settextstyle(56, 0, _T("微软雅黑"));
    outtextxy(270, 150, _T("欢迎来到高铁区间余票调度系统"));

    settextstyle(34, 0, _T("微软雅黑"));
    for (int i = 0; i < 2; i++)
        fillroundrect(420, 320 + i * 120, 780, 400 + i * 120, 20, 20);

    outtextxy(515, 342, _T("进入调度系统"));
    outtextxy(565, 462, _T("退出"));
}

// 欢迎界面鼠标点击判断
int TicketUI::startChoose(int& judgeflag)
{
    ExMessage msg = { 0 };
    while (true)
    {
        if (peekmessage(&msg, EX_MOUSE))
        {
            if (msg.message == WM_LBUTTONDOWN)
            {
                if (msg.x > 420 && msg.x < 780)
                {
                    if (msg.y > 320 && msg.y < 400)
                    {
                        cleardevice();
                        judgeflag = 2;
                        return 1;
                    }
                    else if (msg.y > 440 && msg.y < 520)
                    {
                        return 0;
                    }
                }
            }
        }
    }
}

// 画主界面公共框架（顶栏概况、左侧9个按钮、底部提示）
void TicketUI::mainBody(const wchar_t* tip)
{
    vector<OrderRecord> orders;
    SegmentTree seg;
    vector<string> stations;
    int cap = 0;
    sys.getAll(orders, seg, stations, cap); // 调成员2取站点数和满员数

    RangeStats allStats = { 0, 0, 0 };
    double allRate = 0.0;
    if (stations.size() >= 2)
        sys.getSectionStats(0, (int)stations.size() - 1, allStats, allRate); // 调成员2算全线上座率（底层成员1区间查询）

    setbkcolor(RGB(245, 248, 252));
    cleardevice();
    setbkmode(TRANSPARENT);

    setfillcolor(RGB(42, 64, 118));
    solidrectangle(0, 0, 1200, 80);
    setlinecolor(RGB(195, 205, 222));
    setlinestyle(PS_SOLID, 2);
    line(250, 80, 250, 720);

    settextstyle(30, 0, _T("微软雅黑"));
    settextcolor(WHITE);
    outtextxy(25, 24, _T("高铁区间余票调度系统"));

    wchar_t top[120];
    swprintf_s(top, 120, L"站点：%d   满员：%d   平均上座率：%.1f%%", (int)stations.size(), cap, allRate * 100.0);
    settextstyle(20, 0, _T("微软雅黑"));
    outtextxy(540, 30, top);

    setfillcolor(RGB(75, 105, 175));
    setlinecolor(WHITE);
    fillroundrect(1080, 18, 1180, 62, 10, 10);
    settextstyle(24, 0, _T("微软雅黑"));
    outtextxy(1106, 28, _T("返回"));

    const wchar_t* names[9] = {
        L"线路热力图", L"查询余票", L"购买车票", L"办理退票",
        L"车厢调座", L"区段统计", L"性能压测", L"加载线路", L"导出报告"
    };
    setfillcolor(WHITE);
    setlinecolor(RGB(120, 150, 210));
    settextstyle(22, 0, _T("微软雅黑"));
    for (int i = 0; i < 9; i++)
    {
        fillroundrect(25, 100 + i * 62, 225, 148 + i * 62, 10, 10);
        settextcolor(RGB(40, 65, 135));
        outtextxy(25 + (200 - textwidth(names[i])) / 2, 112 + i * 62, names[i]);
    }

    if (tip != NULL && tip[0] != L'\0')
    {
        settextstyle(20, 0, _T("微软雅黑"));
        settextcolor(RGB(205, 90, 35));
        outtextxy(290, 668, tip);
    }
}

// 画三色铁轨余票热力图和最近订单记录
void TicketUI::drawHeatmap()
{
    vector<OrderRecord> orders;
    SegmentTree seg;
    vector<string> stations;
    vector<int> seats;
    int cap = 0;
    sys.getAll(orders, seg, stations, cap); // 调成员2取站点与历史订单
    sys.getAllSegmentSeats(seats);          // 调成员2取各段余票（底层成员1区间查询）

    settextstyle(18, 0, _T("微软雅黑"));
    settextcolor(RGB(100, 110, 125));
    outtextxy(290, 106, _T("铁轨余票热力：绿色(>50% 充足)   黄色(20%~50% 紧张)   红色(<20% 紧缺)"));

    int n = (int)stations.size();
    if (n >= 2 && (int)seats.size() >= n - 1)
    {
        int x0 = 330, span = 780 / (n - 1), cy = 240;
        for (int i = 0; i < n - 1; i++)
        {
            int x1 = x0 + i * span, x2 = x0 + (i + 1) * span;
            double r = cap > 0 ? (double)seats[i] / cap : 0.0;
            COLORREF col = RGB(220, 68, 55);
            if (r > 0.5) col = RGB(52, 168, 83);
            else if (r >= 0.2) col = RGB(240, 165, 35);

            setfillcolor(col);
            solidrectangle(x1, cy - 7, x2, cy + 7);

            wchar_t num[32];
            swprintf_s(num, 32, L"余 %d", seats[i]);
            settextstyle(19, 0, _T("微软雅黑"));
            settextcolor(col);
            outtextxy((x1 + x2 - textwidth(num)) / 2, cy - 36, num);
        }

        for (int i = 0; i < n; i++)
        {
            int x = x0 + i * span;
            setfillcolor(RGB(42, 64, 118));
            solidcircle(x, cy, 11);
            setfillcolor(WHITE);
            solidcircle(x, cy, 5);

            wchar_t wn[48];
            toWide(stations[i].c_str(), wn, 48);
            settextstyle(18, 0, _T("微软雅黑"));
            settextcolor(RGB(35, 38, 45));
            outtextxy(x - textwidth(wn) / 2, cy + 22, wn);
        }
    }

    settextstyle(20, 0, _T("微软雅黑"));
    settextcolor(RGB(42, 64, 118));
    outtextxy(290, 340, _T("最近订单记录："));
    settextcolor(RGB(50, 55, 65));

    int start = 0;
    if ((int)orders.size() > 7)
        start = (int)orders.size() - 7;
    for (int i = start; i < (int)orders.size(); i++)
    {
        if (orders[i].fromStation < 0 || orders[i].fromStation >= n ||
            orders[i].toStation < 0 || orders[i].toStation >= n)
            continue;
        wchar_t f[32], t[32], lineBuf[160];
        toWide(stations[orders[i].fromStation].c_str(), f, 32);
        toWide(stations[orders[i].toStation].c_str(), t, 32);
        swprintf_s(lineBuf, 160, L"#%d  [%s]  %s -> %s   %d 张",
            orders[i].orderId + 1, orders[i].type == 1 ? L"购票" : L"退票", f, t, orders[i].count);
        outtextxy(290, 380 + (i - start) * 34, lineBuf);
    }
}

// 画指定区段余票统计和平均上座率进度条
void TicketUI::drawSectionStats()
{
    wchar_t wf[32], wt[32], info[180], rtxt[40];
    toWide(statLName.c_str(), wf, 32);
    toWide(statRName.c_str(), wt, 32);
    swprintf_s(info, 180, L"区段 [%s -> %s]   最小余票：%d   最大余票：%d   余票总和：%d",
        wf, wt, secStats.minVal, secStats.maxVal, secStats.sumVal);
    settextstyle(22, 0, _T("微软雅黑"));
    settextcolor(RGB(35, 38, 45));
    outtextxy(310, 150, info);

    swprintf_s(rtxt, 40, L"%.1f%%", secRate * 100.0);
    drawBar(230, L"区段平均上座率", secRate * 100.0, 100.0, rtxt, RGB(66, 133, 244));
}

// 画线段树与暴力数组压测耗时对比图
void TicketUI::drawBenchChart()
{
    wchar_t head[140], t1[40], t2[40];
    double ratio = bench.segTreeMs > 0.0001 ? bench.bruteForceMs / bench.segTreeMs : 1.0;
    swprintf_s(head, 140, L"压测规模：%d 站 / %d 次操作   线段树加速比：%.2f 倍",
        bench.stationCount, bench.opCount, ratio);
    settextstyle(22, 0, _T("微软雅黑"));
    settextcolor(RGB(35, 38, 45));
    outtextxy(310, 140, head);

    double maxMs = bench.segTreeMs > bench.bruteForceMs ? bench.segTreeMs : bench.bruteForceMs;
    swprintf_s(t1, 40, L"%.2f ms", bench.segTreeMs);
    swprintf_s(t2, 40, L"%.2f ms", bench.bruteForceMs);
    drawBar(220, L"线段树耗时", bench.segTreeMs, maxMs, t1, RGB(52, 168, 83));
    drawBar(300, L"暴力数组耗时", bench.bruteForceMs, maxMs, t2, RGB(231, 76, 60));
}

// 主工作台事件循环，串联9项业务功能
void TicketUI::chooseAndDeal(int& judgeflag)
{
    ExMessage msg = { 0 };
    initDefaultData();
    initgraph(1200, 720);
    mainBody(L"已加载默认线路，点击左侧按钮操作");
    drawHeatmap();

    while (true)
    {
        if (peekmessage(&msg, EX_MOUSE))
        {
            if (msg.message == WM_LBUTTONDOWN)
            {
                char fromName[64] = "", toName[64] = "", in[128] = "";
                wchar_t tip[200] = L"", wf[32] = L"", wt[32] = L"";
                int a = 0, b = 0, c = 0;

                if (msg.x > 25 && msg.x < 225)
                {
                    // 1. 线路热力图
                    if (msg.y > 100 && msg.y < 148)
                    {
                        mainBody(L"显示高铁线路余票热力图");
                        drawHeatmap();
                    }
                    // 2. 查询余票
                    else if (msg.y > 162 && msg.y < 210)
                    {
                        if (askLine(L"输入起点站名（如 北京）：", L"查询余票 1/2", fromName, sizeof(fromName)))
                        {
                            a = findStation(sys, fromName);
                            if (a == -1)
                            {
                                mainBody(L"未找到该站点");
                                drawHeatmap();
                            }
                            else if (askLine(L"输入终点站名（如 长春）：", L"查询余票 2/2", toName, sizeof(toName)))
                            {
                                b = findStation(sys, toName);
                                if (b == -1)
                                {
                                    mainBody(L"未找到该站点");
                                }
                                else
                                {
                                    int rem = 0;
                                    State s = sys.queryRemain(a, b, rem); // 调成员2查余票（底层成员1区间最小值）
                                    if (s == OK)
                                    {
                                        toWide(fromName, wf, 32);
                                        toWide(toName, wt, 32);
                                        swprintf_s(tip, 200, L"区间 [%s -> %s] 最多可购 %d 张", wf, wt, rem);
                                        mainBody(tip);
                                    }
                                    else
                                        mainBody(stateText(s));
                                }
                                drawHeatmap();
                            }
                        }
                    }
                    // 3. 购买车票
                    else if (msg.y > 224 && msg.y < 272)
                    {
                        if (askLine(L"输入起点站名（如 北京）：", L"购买车票 1/3", fromName, sizeof(fromName)))
                        {
                            a = findStation(sys, fromName);
                            if (a == -1)
                            {
                                mainBody(L"未找到该站点");
                                drawHeatmap();
                            }
                            else if (askLine(L"输入终点站名（如 沈阳）：", L"购买车票 2/3", toName, sizeof(toName)))
                            {
                                b = findStation(sys, toName);
                                if (b == -1)
                                {
                                    mainBody(L"未找到该站点");
                                }
                                else if (askLine(L"输入购票张数（如 200）：", L"购买车票 3/3", in, sizeof(in)))
                                {
                                    State s = (sscanf(in, "%d", &c) == 1) ? sys.buyTicket(a, b, c) : ERR_INVALID; // 调成员2购票（底层成员1区间减）
                                    mainBody(stateText(s));
                                }
                                drawHeatmap();
                            }
                        }
                    }
                    // 4. 办理退票
                    else if (msg.y > 286 && msg.y < 334)
                    {
                        if (askLine(L"输入起点站名（如 北京）：", L"办理退票 1/3", fromName, sizeof(fromName)))
                        {
                            a = findStation(sys, fromName);
                            if (a == -1)
                            {
                                mainBody(L"未找到该站点");
                                drawHeatmap();
                            }
                            else if (askLine(L"输入终点站名（如 沈阳）：", L"办理退票 2/3", toName, sizeof(toName)))
                            {
                                b = findStation(sys, toName);
                                if (b == -1)
                                {
                                    mainBody(L"未找到该站点");
                                }
                                else if (askLine(L"输入退票张数（如 100）：", L"办理退票 3/3", in, sizeof(in)))
                                {
                                    State s = (sscanf(in, "%d", &c) == 1) ? sys.refundTicket(a, b, c) : ERR_INVALID; // 调成员2退票（底层成员1区间加）
                                    mainBody(stateText(s));
                                }
                                drawHeatmap();
                            }
                        }
                    }
                    // 5. 车厢调座
                    else if (msg.y > 348 && msg.y < 396)
                    {
                        if (askLine(L"输入全线增减座位数（如 200 或 -100）：", L"车厢调座", in, sizeof(in)))
                        {
                            State s = (sscanf(in, "%d", &a) == 1) ? sys.adjustCapacity(a) : ERR_INVALID; // 调成员2全线调座（底层成员1全区间加）
                            mainBody(stateText(s));
                            drawHeatmap();
                        }
                    }
                    // 6. 区段统计
                    else if (msg.y > 410 && msg.y < 458)
                    {
                        if (askLine(L"输入区段起点站名（如 北京）：", L"区段统计 1/2", fromName, sizeof(fromName)))
                        {
                            a = findStation(sys, fromName);
                            if (a == -1)
                            {
                                mainBody(L"未找到该站点");
                                drawHeatmap();
                            }
                            else if (askLine(L"输入区段终点站名（如 哈尔滨）：", L"区段统计 2/2", toName, sizeof(toName)))
                            {
                                b = findStation(sys, toName);
                                if (b == -1)
                                {
                                    mainBody(L"未找到该站点");
                                    drawHeatmap();
                                }
                                else
                                {
                                    State s = sys.getSectionStats(a, b, secStats, secRate); // 调成员2查区段统计（底层成员1区间查询）
                                    mainBody(stateText(s));
                                    if (s == OK)
                                    {
                                        statLName = fromName;
                                        statRName = toName;
                                        drawSectionStats();
                                    }
                                    else
                                        drawHeatmap();
                                }
                            }
                        }
                    }
                    // 7. 性能压测
                    else if (msg.y > 472 && msg.y < 520)
                    {
                        State s = tool.runBenchmark(2000, 1000, 20000, bench); // 调成员3跑2000站压测（对比成员1线段树与暴力数组）
                        if (s == OK)
                            swprintf_s(tip, 200, L"压测完成：线段树 %.2f ms，暴力 %.2f ms", bench.segTreeMs, bench.bruteForceMs);
                        else
                            swprintf_s(tip, 200, L"%s", stateText(s));
                        mainBody(tip);
                        if (s == OK) drawBenchChart();
                        else drawHeatmap();
                    }
                    // 8. 加载线路
                    else if (msg.y > 534 && msg.y < 582)
                    {
                        State s = tool.loadFromFile("line.txt", sys); // 调成员3重载线路文件
                        mainBody(s == OK ? L"已从 line.txt 加载线路与订单" : stateText(s));
                        drawHeatmap();
                    }
                    // 9. 导出报告
                    else if (msg.y > 596 && msg.y < 644)
                    {
                        State s = tool.saveStatsReport("report.txt", sys, bench); // 调成员3导出统计报告
                        tool.addSystem(sys); // 导出后同步sys状态给成员3
                        mainBody(s == OK ? L"已导出统计报告到 report.txt" : stateText(s));
                        drawHeatmap();
                    }
                }
                else if (msg.x > 1080 && msg.x < 1180 && msg.y > 18 && msg.y < 62)
                {
                    judgeflag = 1;
                    break;
                }
            }
        }
    }
}

// 统一启动入口
void TicketUI::run()
{
    int judgeflag = 1;
    while (true)
    {
        if (judgeflag == 1)
        {
            judgeflag = 0;
            drawStartUI();
            if (startChoose(judgeflag) == 0)
            {
                closegraph();
                return;
            }
        }
        else if (judgeflag == 2)
        {
            judgeflag = 0;
            chooseAndDeal(judgeflag);
        }
    }
}
