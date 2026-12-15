#include <graphics.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include "DomainUI.h"
#pragma comment(lib, "EasyXw.lib")

#define WIN_W 1100
#define WIN_H 700
#define MAX_N 512

static const wchar_t* BTNS[12] = {
    L"域名树总览", L"查询域名", L"添加域名", L"删除域名", L"修改域名", L"统计图表",
    L"域名排序", L"按顶层域筛选", L"测速对比", L"随机生成", L"文件加载", L"保存文件"
};

static void toWide(const char* s, wchar_t* out, int cap) {
    MultiByteToWideChar(CP_UTF8, 0, s, -1, out, cap);
}

static bool askUtf8(const wchar_t* prompt, const wchar_t* title, char* out, int cap, bool low = false) {
    wchar_t wbuf[260] = L"";
    if (!InputBox(wbuf, 256, prompt, title, L"", 0, 0, false)) return false;
    WideCharToMultiByte(CP_UTF8, 0, wbuf, -1, out, cap, NULL, NULL);
    if (low) for (int i = 0; out[i]; i++) if (out[i] >= 'A' && out[i] <= 'Z') out[i] += 32;
    return true;
}

static const wchar_t* errText(Status s) {
    const wchar_t* t[] = { L"操作成功", L"域名或 IP 格式非法", L"域名已存在", L"未找到该域名", L"文件读写失败" };
    return (s >= OK && s <= ERR_IO) ? t[s] : L"操作失败";
}

static void drawTree(TreeNode* p, int d, const char* pre, int& row, int scroll) {
    if (p == NULL) return;
    char full[257], line[360];
    if (pre[0] == '\0') strcpy_s(full, sizeof(full), p->label);
    else sprintf_s(full, sizeof(full), "%s.%s", p->label, pre);

    int y = 96 + row * 28 - scroll;
    if (y > 82 && y < 606) {
        if (p->isValid) sprintf_s(line, sizeof(line), "%s%s   [%s]   IP:%s   点击:%d", d ? "|- " : "", full, p->info.category, p->info.ip, p->info.hitCount);
        else sprintf_s(line, sizeof(line), "%s%s", d ? "|- " : "", full);
        wchar_t wline[360];
        toWide(line, wline, 360);
        settextstyle(17, 0, L"微软雅黑");
        settextcolor(d == 0 ? RGB(190, 55, 55) : (p->isValid ? RGB(35, 38, 45) : RGB(135, 140, 150)));
        outtextxy(266 + d * 30, y, wline);
    }
    row++;
    drawTree(p->firstChild, d + 1, full, row, scroll);
    drawTree(p->nextSibling, d, pre, row, scroll);
}

static void drawBar(int y, const wchar_t* name, double val, double maxVal, const wchar_t* txt, COLORREF col) {
    settextstyle(18, 0, L"微软雅黑");
    settextcolor(RGB(35, 38, 45));
    outtextxy(270, y + 4, name);
    setfillcolor(RGB(228, 234, 244));
    solidroundrect(420, y + 4, 890, y + 32, 6, 6);
    int w = maxVal > 0 ? (int)(val / maxVal * 470) : 8;
    setfillcolor(col);
    solidroundrect(420, y + 4, 420 + (w < 8 ? 8 : w), y + 32, 6, 6);
    outtextxy(906, y + 4, txt);
}

void DomainUI::run() {
    initgraph(WIN_W, WIN_H);
    SetWindowTextW(GetHWnd(), L"互联网域名信息管理系统");
    setbkcolor(RGB(243, 246, 251));
    srand((unsigned)time(NULL));
    tool.loadFile("domains.txt", tree);

    int view = 0, scroll = 0, mx = 0, my = 0, sortCnt = 0, speedCnt = 0;
    double treeMs = 0.0, binMs = 0.0;
    DomainInfo sortArr[MAX_N];
    wchar_t msg[256] = L"已加载 domains.txt，点击左侧按钮操作（滚轮滚动，Esc 退出）";

    while (true) {
        BeginBatchDraw();
        cleardevice();
        setbkmode(TRANSPARENT);

        int total = 0, height = 0;
        oper.getStats(tree, total, height);
        setfillcolor(RGB(42, 64, 118));
        solidrectangle(0, 0, WIN_W, 60);
        settextstyle(26, 0, L"微软雅黑");
        settextcolor(RGB(255, 255, 255));
        outtextxy(24, 16, L"互联网域名信息管理系统");
        wchar_t top[80];
        swprintf_s(top, 80, L"已登记：%d 条   树高：%d 层", total, height);
        settextstyle(17, 0, L"微软雅黑");
        outtextxy(WIN_W - textwidth(top) - 24, 21, top);

        for (int i = 0; i < 12; i++) {
            int y = 74 + i * 46;
            bool hov = mx >= 20 && mx <= 216 && my >= y && my <= y + 38;
            setfillcolor(hov ? RGB(66, 108, 192) : RGB(255, 255, 255));
            setlinecolor(RGB(130, 158, 212));
            fillroundrect(20, y, 216, y + 38, 6, 6);
            settextstyle(18, 0, L"微软雅黑");
            settextcolor(hov ? RGB(255, 255, 255) : RGB(42, 68, 140));
            outtextxy(20 + (196 - textwidth(BTNS[i])) / 2, y + 9, BTNS[i]);
        }

        setfillcolor(RGB(255, 255, 255));
        setlinecolor(RGB(210, 218, 232));
        fillroundrect(240, 74, 1076, 624, 8, 8);

        if (view == 0) {
            int row = 0;
            for (TreeNode* q = tree.getRoot()->firstChild; q; q = q->nextSibling) drawTree(q, 0, "", row, scroll);
        } else if (view == 1) {
            DomainInfo arr[MAX_N];
            int cnt = 0, n = 0, tcnt[12] = { 0 }, maxC = 1;
            char types[12][20];
            tree.getAll(arr, MAX_N, cnt);
            for (int i = 0; i < cnt; i++) {
                if (arr[i].category[0] == '\0') continue;
                int j = 0;
                while (j < n && strcmp(types[j], arr[i].category) != 0) j++;
                if (j == n && n < 12) strcpy_s(types[n++], 20, arr[i].category);
                if (j < n && ++tcnt[j] > maxC) maxC = tcnt[j];
            }
            for (int i = 0; i < n && i < 9; i++) {
                wchar_t wn[32], wv[32];
                toWide(types[i], wn, 32);
                swprintf_s(wv, 32, L"%d 个", tcnt[i]);
                drawBar(106 + i * 50, wn, tcnt[i], maxC, wv, RGB(66, 133, 244));
            }
        } else if (view == 2) {
            settextstyle(17, 0, L"微软雅黑");
            settextcolor(RGB(35, 38, 45));
            for (int i = 0; i < sortCnt; i++) {
                int y = 98 + i * 30 - scroll;
                if (y < 86 || y > 602) continue;
                char line[360];
                wchar_t wline[360];
                sprintf_s(line, sizeof(line), "%d.  %s   [%s]   IP:%s   点击:%d", i + 1, sortArr[i].fullDomain, sortArr[i].category, sortArr[i].ip, sortArr[i].hitCount);
                toWide(line, wline, 360);
                outtextxy(268, y, wline);
            }
        } else if (view == 3) {
            double maxMs = treeMs > binMs ? treeMs : binMs;
            wchar_t t1[40], t2[40];
            swprintf_s(t1, 40, L"%.4f ms", treeMs);
            swprintf_s(t2, 40, L"%.4f ms", binMs);
            drawBar(160, L"树内逐层查找", treeMs, maxMs, t1, RGB(66, 133, 244));
            drawBar(240, L"快排折半查找", binMs, maxMs, t2, RGB(52, 168, 83));
        }

        settextstyle(17, 0, L"微软雅黑");
        settextcolor(RGB(205, 92, 38));
        outtextxy(24, 638, msg);
        FlushBatchDraw();
        EndBatchDraw();

        ExMessage m = getmessage(EX_MOUSE | EX_KEY);
        if (m.message == WM_MOUSEMOVE) { mx = m.x; my = m.y; }
        else if (m.message == WM_MOUSEWHEEL && (view == 0 || view == 2)) { scroll -= m.wheel / 2; if (scroll < 0) scroll = 0; }
        else if (m.message == WM_KEYDOWN && m.vkcode == VK_ESCAPE) break;
        else if (m.message == WM_LBUTTONUP && m.x >= 20 && m.x <= 216) {
            int idx = (m.y - 74) / 46;
            if (idx < 0 || idx >= 12 || (m.y - 74) % 46 > 38) continue;
            scroll = 0;
            if (idx == 0) view = 0;
            else if (idx == 1) {
                char dom[257], txt[360]; DomainInfo res = {};
                if (askUtf8(L"完整域名（如 www.neu.edu.cn）：", L"查询域名", dom, sizeof(dom), true)) {
                    Status s = oper.findInTree(tree, dom, res);
                    swprintf_s(msg, 256, L"%s", errText(s));
                    if (s == OK) {
                        sprintf_s(txt, sizeof(txt), "域名：%s\n分类：%s\nIP：%s\n查询次数：%d", res.fullDomain, res.category, res.ip, res.hitCount);
                        wchar_t wtxt[360]; toWide(txt, wtxt, 360);
                        MessageBoxW(GetHWnd(), wtxt, L"查询结果", MB_OK);
                    }
                }
            } else if (idx == 2) {
                DomainInfo info = {};
                if (askUtf8(L"完整域名：", L"添加 1/3", info.fullDomain, sizeof(info.fullDomain), true) && askUtf8(L"分类（如 教育/商业）：", L"添加 2/3", info.category, sizeof(info.category)) && askUtf8(L"IP（可留空）：", L"添加 3/3", info.ip, sizeof(info.ip))) {
                    if (info.ip[0] == '\0') strcpy_s(info.ip, sizeof(info.ip), "0.0.0.0");
                    if (info.category[0] == '\0') strcpy_s(info.category, sizeof(info.category), "未分类");
                    swprintf_s(msg, 256, L"%s", errText((tool.checkDomain(info.fullDomain) && tool.checkIP(info.ip)) ? tree.insertDomain(info) : ERR_INVALID));
                }
            } else if (idx == 3) {
                char dom[257];
                if (askUtf8(L"要删除的域名：", L"删除域名", dom, sizeof(dom), true)) swprintf_s(msg, 256, L"%s", errText(oper.removeDomain(tree, dom)));
            } else if (idx == 4) {
                char dom[257]; DomainInfo info = {};
                if (askUtf8(L"要修改的域名：", L"修改 1/3", dom, sizeof(dom), true)) {
                    Status s = oper.findInTree(tree, dom, info);
                    if (s != OK) swprintf_s(msg, 256, L"%s", errText(s));
                    else if (askUtf8(L"新分类：", L"修改 2/3", info.category, sizeof(info.category)) && askUtf8(L"新 IP（可留空）：", L"修改 3/3", info.ip, sizeof(info.ip))) {
                        if (info.ip[0] == '\0') strcpy_s(info.ip, sizeof(info.ip), "0.0.0.0");
                        swprintf_s(msg, 256, L"%s", errText(tool.checkIP(info.ip) ? oper.updateDomain(tree, dom, info) : ERR_INVALID));
                    }
                }
            } else if (idx == 5) view = 1;
            else if (idx == 6) { sortCnt = 0; tree.getAll(sortArr, MAX_N, sortCnt); tool.quickSort(sortArr, sortCnt, 0); view = 2; swprintf_s(msg, 256, L"已按域名快速排序（共 %d 条）", sortCnt); }
            else if (idx == 7) {
                char tld[64];
                if (askUtf8(L"输入顶层域（如 cn / com / edu）：", L"按顶层域筛选", tld, sizeof(tld), true)) {
                    sortCnt = 0;
                    Status s = tree.listByTLD(tld, sortArr, MAX_N, sortCnt);
                    if (s == OK) {
                        wchar_t wtld[64]; toWide(tld, wtld, 64);
                        view = 2;
                        swprintf_s(msg, 256, L"顶层域 .%s 下共 %d 条子域名", wtld, sortCnt);
                    } else swprintf_s(msg, 256, L"%s", errText(s));
                }
            } else if (idx == 8) {
                DomainInfo arr[MAX_N], tmp;
                speedCnt = 0;
                tree.getAll(arr, MAX_N, speedCnt);
                LARGE_INTEGER freq, t1, t2, t3, t4;
                QueryPerformanceFrequency(&freq);
                QueryPerformanceCounter(&t1);
                for (int i = 0; i < speedCnt; i++) oper.findInTree(tree, arr[i].fullDomain, tmp);
                QueryPerformanceCounter(&t2);
                DomainInfo* sorted = tool.quickSort(arr, speedCnt, 0);
                QueryPerformanceCounter(&t3);
                for (int i = 0; i < speedCnt; i++) tool.binarySearch(sorted, speedCnt, arr[i].fullDomain, tmp);
                QueryPerformanceCounter(&t4);
                treeMs = speedCnt ? (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)freq.QuadPart : 0.0;
                binMs = speedCnt ? (double)(t4.QuadPart - t3.QuadPart) * 1000.0 / (double)freq.QuadPart : 0.0;
                view = 3;
                swprintf_s(msg, 256, L"测速完成（样本 %d 条）：树 %.4f ms，折半 %.4f ms", speedCnt, treeMs, binMs);
            }
            else if (idx == 9) { tool.generateRandom(20, tree); view = 0; swprintf_s(msg, 256, L"已随机生成 20 条域名"); }
            else if (idx == 10) { Status s = tool.loadFile("domains.txt", tree); view = 0; swprintf_s(msg, 256, s == OK ? L"已从 domains.txt 加载" : errText(s)); }
            else if (idx == 11) { Status s = tool.saveFile("domains.txt", tree); view = 0; swprintf_s(msg, 256, s == OK ? L"已保存到 domains.txt" : errText(s)); }
        }
    }
    closegraph();
}
