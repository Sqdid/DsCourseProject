#include <iostream>
#include <graphics.h>
#include <conio.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include "DomainUI.h"
#pragma comment(lib, "EasyXw.lib")
using namespace std;

#define MAX_N 512

// UTF-8转宽字符供EasyX显示中文
static void toWide(const char* s, wchar_t* out, int cap)
{
    MultiByteToWideChar(CP_UTF8, 0, s, -1, out, cap);
}

// 弹窗获取输入并转回UTF-8
static bool askUtf8(const wchar_t* prompt, const wchar_t* title, char* out, int cap, bool low = false)
{
    wchar_t wbuf[260] = L"";
    if (!InputBox(wbuf, 256, prompt, title, L"", 0, 0, false))
        return false;
    WideCharToMultiByte(CP_UTF8, 0, wbuf, -1, out, cap, NULL, NULL);
    if (low)
    {
        for (int i = 0; out[i]; i++)
        {
            if (out[i] >= 'A' && out[i] <= 'Z')
                out[i] += 32;
        }
    }
    return true;
}

// 状态码转中文提示
static const wchar_t* errText(Status s)
{
    if (s == OK) return L"操作成功";
    if (s == ERR_INVALID) return L"域名或 IP 格式非法";
    if (s == ERR_EXISTS) return L"域名已存在";
    if (s == ERR_NOT_FOUND) return L"未找到该域名";
    return L"文件读写失败";
}

// 先序递归画孩子兄弟链表，顺便把逆序标签拼回完整域名
static void drawTreeNode(TreeNode* p, int d, const char* pre, int& row, int scroll)
{
    if (p == NULL) return;
    char full[257], line[360];
    if (pre[0] == '\0')
        strcpy_s(full, sizeof(full), p->label);
    else
        sprintf_s(full, sizeof(full), "%s.%s", p->label, pre);

    int y = 102 + row * 28 - scroll;
    if (y > 90 && y < 650)
    {
        if (p->isValid)
            sprintf_s(line, sizeof(line), "%s%s   [%s]   IP:%s   点击:%d",
                d ? "|- " : "", full, p->info.category, p->info.ip, p->info.hitCount);
        else
            sprintf_s(line, sizeof(line), "%s%s", d ? "|- " : "", full);

        wchar_t wline[360];
        toWide(line, wline, 360);
        settextstyle(18, 0, _T("微软雅黑"));
        if (d == 0) settextcolor(RGB(190, 55, 55));
        else if (p->isValid) settextcolor(RGB(35, 38, 45));
        else settextcolor(RGB(135, 140, 150));
        outtextxy(280 + d * 30, y, wline);
    }
    row++;
    drawTreeNode(p->firstChild, d + 1, full, row, scroll);
    drawTreeNode(p->nextSibling, d, pre, row, scroll);
}

// 画横向柱状图（分类统计和测速）
static void drawBar(int y, const wchar_t* name, double val, double maxVal, const wchar_t* txt, COLORREF col)
{
    settextstyle(20, 0, _T("微软雅黑"));
    settextcolor(RGB(35, 38, 45));
    outtextxy(290, y + 4, name);

    setfillcolor(RGB(225, 232, 242));
    solidroundrect(450, y + 4, 920, y + 34, 6, 6);

    int w = 8;
    if (maxVal > 0 && val > 0)
    {
        w = (int)(val / maxVal * 470);
        if (w < 8) w = 8;
    }
    setfillcolor(col);
    solidroundrect(450, y + 4, 450 + w, y + 34, 6, 6);
    outtextxy(935, y + 4, txt);
}

// 欢迎界面
void DomainUI::drawStartUI()
{
    initgraph(1200, 720);
    setbkcolor(RGB(240, 248, 255));
    cleardevice();
    setlinecolor(RGB(60, 90, 150));
    setfillcolor(WHITE);
    settextcolor(RGB(30, 50, 100));
    setbkmode(TRANSPARENT);

    settextstyle(56, 0, _T("微软雅黑"));
    outtextxy(295, 150, _T("欢迎来到互联网域名管理系统"));

    settextstyle(34, 0, _T("微软雅黑"));
    for (int i = 0; i < 2; i++)
        fillroundrect(420, 320 + i * 120, 780, 400 + i * 120, 20, 20);

    outtextxy(515, 342, _T("进入管理系统"));
    outtextxy(565, 462, _T("退出"));
}

// 欢迎界面鼠标点击判断
int DomainUI::startChoose(int& judgeflag)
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

// 画主界面公共框架
void DomainUI::mainBody(const wchar_t* tip)
{
    int total = 0, height = 0;
    oper.getStats(tree, total, height); // 调成员2统计有效域名数和树高

    setbkcolor(RGB(245, 248, 252));
    cleardevice();
    setbkmode(TRANSPARENT);

    setfillcolor(RGB(42, 64, 118));
    solidrectangle(0, 0, 1200, 78);
    setlinecolor(RGB(195, 205, 222));
    setlinestyle(PS_SOLID, 2);
    line(250, 78, 250, 720);

    settextstyle(30, 0, _T("微软雅黑"));
    settextcolor(WHITE);
    outtextxy(25, 22, _T("互联网域名信息管理系统"));

    wchar_t top[100];
    swprintf_s(top, 100, L"已登记：%d 条   树高：%d 层", total, height);
    settextstyle(20, 0, _T("微软雅黑"));
    outtextxy(680, 28, top);

    setfillcolor(RGB(75, 105, 175));
    setlinecolor(WHITE);
    fillroundrect(1080, 17, 1180, 61, 10, 10);
    settextstyle(24, 0, _T("微软雅黑"));
    outtextxy(1106, 27, _T("返回"));

    const wchar_t* names[12] = {
        L"域名树总览", L"查询域名", L"添加域名", L"删除域名", L"修改域名", L"统计图表",
        L"域名排序", L"按顶层域筛选", L"测速对比", L"随机生成", L"文件加载", L"保存文件"
    };
    setfillcolor(WHITE);
    setlinecolor(RGB(120, 150, 210));
    settextstyle(20, 0, _T("微软雅黑"));
    for (int i = 0; i < 12; i++)
    {
        fillroundrect(25, 92 + i * 50, 225, 132 + i * 50, 8, 8);
        settextcolor(RGB(40, 65, 135));
        outtextxy(25 + (200 - textwidth(names[i])) / 2, 101 + i * 50, names[i]);
    }

    if (tip != NULL && tip[0] != L'\0')
    {
        settextstyle(19, 0, _T("微软雅黑"));
        settextcolor(RGB(205, 90, 35));
        outtextxy(280, 672, tip);
    }
}

// 视图0：域名树总览
void DomainUI::drawTreeView()
{
    int row = 0;
    // 调成员1取虚拟根节点的孩子链，从顶层域开始递归画树
    for (TreeNode* q = tree.getRoot()->firstChild; q; q = q->nextSibling)
        drawTreeNode(q, 0, "", row, scroll);
}

// 视图1：分类统计柱状图
void DomainUI::drawStatsView()
{
    DomainInfo arr[MAX_N];
    int cnt = 0, n = 0, tcnt[12] = { 0 }, maxC = 1;
    char types[12][20];
    tree.getAll(arr, MAX_N, cnt); // 调成员1导出全部有效域名
    for (int i = 0; i < cnt; i++)
    {
        if (arr[i].category[0] == '\0') continue;
        int j = 0;
        while (j < n && strcmp(types[j], arr[i].category) != 0) j++;
        if (j == n && n < 12) strcpy_s(types[n++], 20, arr[i].category);
        if (j < n && ++tcnt[j] > maxC) maxC = tcnt[j];
    }
    for (int i = 0; i < n && i < 10; i++)
    {
        wchar_t wn[32], wv[32];
        toWide(types[i], wn, 32);
        swprintf_s(wv, 32, L"%d 个", tcnt[i]);
        drawBar(116 + i * 52, wn, tcnt[i], maxC, wv, RGB(66, 133, 244));
    }
}

// 视图2：排序或顶层域筛选结果列表
void DomainUI::drawListView()
{
    settextstyle(18, 0, _T("微软雅黑"));
    settextcolor(RGB(35, 38, 45));
    for (int i = 0; i < sortCnt; i++)
    {
        int y = 104 + i * 30 - scroll;
        if (y < 90 || y > 650) continue;
        char line[360];
        wchar_t wline[360];
        sprintf_s(line, sizeof(line), "%d.  %s   [%s]   IP:%s   点击:%d",
            i + 1, sortArr[i].fullDomain, sortArr[i].category, sortArr[i].ip, sortArr[i].hitCount);
        toWide(line, wline, 360);
        outtextxy(280, y, wline);
    }
}

// 视图3：树内查找与快排折半耗时对比图
void DomainUI::drawSpeedView()
{
    double maxMs = treeMs > binMs ? treeMs : binMs;
    wchar_t t1[40], t2[40];
    swprintf_s(t1, 40, L"%.4f ms", treeMs);
    swprintf_s(t2, 40, L"%.4f ms", binMs);
    drawBar(180, L"树内逐层查找", treeMs, maxMs, t1, RGB(66, 133, 244));
    drawBar(260, L"快排折半查找", binMs, maxMs, t2, RGB(52, 168, 83));
}

// 统一重绘外壳和当前右侧视图
void DomainUI::drawCurrentView(const wchar_t* tip)
{
    mainBody(tip);
    if (curView == 0) drawTreeView();
    else if (curView == 1) drawStatsView();
    else if (curView == 2) drawListView();
    else if (curView == 3) drawSpeedView();
}

// 主工作台事件循环，串联12项功能
void DomainUI::chooseAndDeal(int& judgeflag)
{
    ExMessage msg = { 0 };
    if (!loaded)
    {
        srand((unsigned)time(NULL));
        tool.loadFile("domains.txt", tree); // 首次进入调成员3加载初始文件
        loaded = true;
    }

    initgraph(1200, 720);
    wchar_t tip[256] = L"已加载 domains.txt，点击左侧按钮操作（滚轮可滚动列表）";
    curView = 0;
    scroll = 0;
    drawCurrentView(tip);

    while (true)
    {
        if (peekmessage(&msg, EX_MOUSE))
        {
            if (msg.message == WM_MOUSEWHEEL && (curView == 0 || curView == 2))
            {
                scroll -= msg.wheel / 2;
                if (scroll < 0) scroll = 0;
                drawCurrentView(tip);
            }
            else if (msg.message == WM_LBUTTONDOWN)
            {
                if (msg.x > 25 && msg.x < 225)
                {
                    // 1. 域名树总览
                    if (msg.y > 92 && msg.y < 132)
                    {
                        curView = 0;
                        scroll = 0;
                        swprintf_s(tip, 256, L"显示域名树总览");
                        drawCurrentView(tip);
                    }
                    // 2. 查询域名
                    else if (msg.y > 142 && msg.y < 182)
                    {
                        char dom[257], txt[360];
                        DomainInfo res = {};
                        if (askUtf8(L"完整域名（如 www.neu.edu.cn）：", L"查询域名", dom, sizeof(dom), true))
                        {
                            Status s = oper.findInTree(tree, dom, res); // 调成员2树内查找
                            swprintf_s(tip, 256, L"%s", errText(s));
                            drawCurrentView(tip);
                            if (s == OK)
                            {
                                sprintf_s(txt, sizeof(txt), "域名：%s\n分类：%s\nIP：%s\n查询次数：%d",
                                    res.fullDomain, res.category, res.ip, res.hitCount);
                                wchar_t wtxt[360];
                                toWide(txt, wtxt, 360);
                                MessageBoxW(GetHWnd(), wtxt, L"查询结果", MB_OK);
                            }
                        }
                    }
                    // 3. 添加域名
                    else if (msg.y > 192 && msg.y < 232)
                    {
                        DomainInfo info = {};
                        if (askUtf8(L"完整域名：", L"添加 1/3", info.fullDomain, sizeof(info.fullDomain), true))
                        {
                            if (!tool.checkDomain(info.fullDomain)) // 调成员3前置校验域名格式
                            {
                                swprintf_s(tip, 256, L"%s", errText(ERR_INVALID));
                                drawCurrentView(tip);
                            }
                            else if (askUtf8(L"分类（如 教育/商业）：", L"添加 2/3", info.category, sizeof(info.category)) &&
                                askUtf8(L"IP（无 IP 填 0.0.0.0，留空默认 0.0.0.0）：", L"添加 3/3", info.ip, sizeof(info.ip)))
                            {
                                if (info.ip[0] == '\0') strcpy_s(info.ip, sizeof(info.ip), "0.0.0.0");
                                if (info.category[0] == '\0') strcpy_s(info.category, sizeof(info.category), "未分类");
                                Status s = tool.checkIP(info.ip) ? tree.insertDomain(info) : ERR_INVALID; // 调成员3校验IP、成员1插入树
                                swprintf_s(tip, 256, L"%s", errText(s));
                                curView = 0;
                                scroll = 0;
                                drawCurrentView(tip);
                            }
                        }
                    }
                    // 4. 删除域名
                    else if (msg.y > 242 && msg.y < 282)
                    {
                        char dom[257];
                        if (askUtf8(L"要删除的域名：", L"删除域名", dom, sizeof(dom), true))
                        {
                            swprintf_s(tip, 256, L"%s", errText(oper.removeDomain(tree, dom))); // 调成员2删节点释放子树
                            curView = 0;
                            scroll = 0;
                            drawCurrentView(tip);
                        }
                    }
                    // 5. 修改域名
                    else if (msg.y > 292 && msg.y < 332)
                    {
                        char dom[257];
                        DomainInfo info = {};
                        if (askUtf8(L"要修改的域名：", L"修改 1/3", dom, sizeof(dom), true))
                        {
                            Status s = oper.findInTree(tree, dom, info); // 先调成员2查原记录，保留原域名和点击量
                            if (s != OK)
                            {
                                swprintf_s(tip, 256, L"%s", errText(s));
                            }
                            else if (askUtf8(L"新分类：", L"修改 2/3", info.category, sizeof(info.category)) &&
                                askUtf8(L"新 IP（可留空）：", L"修改 3/3", info.ip, sizeof(info.ip)))
                            {
                                if (info.ip[0] == '\0') strcpy_s(info.ip, sizeof(info.ip), "0.0.0.0");
                                swprintf_s(tip, 256, L"%s", errText(tool.checkIP(info.ip) ? oper.updateDomain(tree, dom, info) : ERR_INVALID)); // 调成员3校验IP、成员2更新
                            }
                            curView = 0;
                            scroll = 0;
                            drawCurrentView(tip);
                        }
                    }
                    // 6. 统计图表
                    else if (msg.y > 342 && msg.y < 382)
                    {
                        curView = 1;
                        swprintf_s(tip, 256, L"显示分类统计柱状图");
                        drawCurrentView(tip);
                    }
                    // 7. 域名排序
                    else if (msg.y > 392 && msg.y < 432)
                    {
                        sortCnt = 0;
                        tree.getAll(sortArr, MAX_N, sortCnt); // 调成员1导出全部域名
                        tool.quickSort(sortArr, sortCnt, 0);  // 调成员3按字典序快排
                        curView = 2;
                        scroll = 0;
                        swprintf_s(tip, 256, L"已按域名快速排序（共 %d 条）", sortCnt);
                        drawCurrentView(tip);
                    }
                    // 8. 按顶层域筛选
                    else if (msg.y > 442 && msg.y < 482)
                    {
                        char tld[64];
                        if (askUtf8(L"输入顶层域（如 cn / com / edu）：", L"按顶层域筛选", tld, sizeof(tld), true))
                        {
                            sortCnt = 0;
                            Status s = tree.listByTLD(tld, sortArr, MAX_N, sortCnt); // 调成员1按顶层域筛选
                            if (s == OK)
                            {
                                wchar_t wtld[64];
                                toWide(tld, wtld, 64);
                                curView = 2;
                                scroll = 0;
                                swprintf_s(tip, 256, L"顶层域 .%s 下共 %d 条子域名", wtld, sortCnt);
                            }
                            else
                            {
                                swprintf_s(tip, 256, L"%s", errText(s));
                            }
                            drawCurrentView(tip);
                        }
                    }
                    // 9. 测速对比
                    else if (msg.y > 492 && msg.y < 532)
                    {
                        DomainInfo arr[MAX_N], tmp;
                        speedCnt = 0;
                        tree.getAll(arr, MAX_N, speedCnt); // 调成员1导出测速样本
                        if (speedCnt > 0)
                            tool.compareSpeed(tree, oper, tool, arr[0].fullDomain); // 调成员3测速接口
                        // 界面层补做高精度计时，方便画对比柱状图
                        LARGE_INTEGER freq, t1, t2, t3, t4;
                        QueryPerformanceFrequency(&freq);
                        QueryPerformanceCounter(&t1);
                        for (int i = 0; i < speedCnt; i++) oper.findInTree(tree, arr[i].fullDomain, tmp); // 调成员2树内查找
                        QueryPerformanceCounter(&t2);
                        DomainInfo* sorted = tool.quickSort(arr, speedCnt, 0); // 调成员3快排
                        QueryPerformanceCounter(&t3);
                        for (int i = 0; i < speedCnt; i++) tool.binarySearch(sorted, speedCnt, arr[i].fullDomain, tmp); // 调成员3折半查找
                        QueryPerformanceCounter(&t4);
                        treeMs = speedCnt ? (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)freq.QuadPart : 0.0;
                        binMs = speedCnt ? (double)(t4.QuadPart - t3.QuadPart) * 1000.0 / (double)freq.QuadPart : 0.0;
                        curView = 3;
                        swprintf_s(tip, 256, L"测速完成（样本 %d 条）：树 %.4f ms，折半 %.4f ms", speedCnt, treeMs, binMs);
                        drawCurrentView(tip);
                    }
                    // 10. 随机生成
                    else if (msg.y > 542 && msg.y < 582)
                    {
                        tool.generateRandom(20, tree); // 调成员3随机生成20条域名
                        curView = 0;
                        scroll = 0;
                        swprintf_s(tip, 256, L"已随机生成 20 条域名");
                        drawCurrentView(tip);
                    }
                    // 11. 文件加载
                    else if (msg.y > 592 && msg.y < 632)
                    {
                        Status s = tool.loadFile("domains.txt", tree); // 调成员3从文件加载
                        curView = 0;
                        scroll = 0;
                        swprintf_s(tip, 256, s == OK ? L"已从 domains.txt 加载" : errText(s));
                        drawCurrentView(tip);
                    }
                    // 12. 保存文件
                    else if (msg.y > 642 && msg.y < 682)
                    {
                        Status s = tool.saveFile("domains.txt", tree); // 调成员3保存到文件
                        swprintf_s(tip, 256, s == OK ? L"已保存到 domains.txt" : errText(s));
                        drawCurrentView(tip);
                    }
                }
                else if (msg.x > 1080 && msg.x < 1180 && msg.y > 17 && msg.y < 61)
                {
                    judgeflag = 1;
                    break;
                }
            }
        }
    }
}

// 统一启动入口
void DomainUI::run()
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
