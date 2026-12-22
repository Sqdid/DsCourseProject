#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <chrono>
#include "DomainUI.h"
using namespace std;

#define MAX_N 512

static void toLower(char* s)
{
    for (int i = 0; s[i]; i++)
    {
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] += 32;
    }
}

static const char* statusMsg(Status s)
{
    if (s == OK) return "操作成功";
    if (s == ERR_INVALID) return "域名或 IP 格式非法";
    if (s == ERR_EXISTS) return "域名已存在";
    if (s == ERR_NOT_FOUND) return "未找到该域名";
    return "文件读写失败";
}

static void printNode(TreeNode* p, int d, const char* pre)
{
    if (p == NULL) return;
    char full[257];
    if (pre[0] == '\0')
        strcpy_s(full, sizeof(full), p->label);
    else
        sprintf_s(full, sizeof(full), "%s.%s", p->label, pre);

    for (int i = 0; i < d; i++) cout << "  ";
    if (d > 0) cout << "|- ";
    cout << full;
    if (p->isValid)
        cout << "  [" << p->info.category << "]  IP:" << p->info.ip << "  点击:" << p->info.hitCount;
    cout << "\n";

    printNode(p->firstChild, d + 1, full);
    printNode(p->nextSibling, d, pre);
}

void DomainUI::printMenu()
{
    cout << "\n========== 互联网域名信息管理系统 ==========\n";
    cout << " 1. 显示域名树        2. 查询域名\n";
    cout << " 3. 添加域名          4. 删除域名\n";
    cout << " 5. 修改域名          6. 统计信息\n";
    cout << " 7. 域名排序          8. 按顶层域筛选\n";
    cout << " 9. 查询测速对比     10. 随机生成 20 条\n";
    cout << "11. 从文件加载       12. 保存到文件\n";
    cout << " 0. 退出系统\n";
    cout << "============================================\n";
    cout << "请输入选项：";
}

void DomainUI::showTree()
{
    cout << "\n--- 域名树结构 ---\n";
    TreeNode* first = tree.getRoot()->firstChild;
    if (first == NULL)
    {
        cout << "(空树)\n";
        return;
    }
    for (TreeNode* q = first; q; q = q->nextSibling)
        printNode(q, 0, "");
}

void DomainUI::run()
{
    system("chcp 65001 > nul");
    srand((unsigned)time(NULL));
    tool.loadFile("domains.txt", tree);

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
            showTree();
        }
        else if (choice == 2)
        {
            char dom[257];
            DomainInfo res = {};
            cout << "输入完整域名：";
            cin >> dom;
            toLower(dom);
            Status s = oper.findInTree(tree, dom, res);
            if (s == OK)
                cout << "域名：" << res.fullDomain << "  分类：" << res.category
                     << "  IP：" << res.ip << "  点击：" << res.hitCount << "\n";
            else
                cout << statusMsg(s) << "\n";
        }
        else if (choice == 3)
        {
            DomainInfo info = {};
            cout << "输入完整域名 分类 IP（无 IP 填 0.0.0.0）：";
            cin >> info.fullDomain >> info.category >> info.ip;
            toLower(info.fullDomain);
            Status s = (tool.checkDomain(info.fullDomain) && tool.checkIP(info.ip))
                ? tree.insertDomain(info) : ERR_INVALID;
            cout << statusMsg(s) << "\n";
        }
        else if (choice == 4)
        {
            char dom[257];
            cout << "输入要删除的域名：";
            cin >> dom;
            toLower(dom);
            cout << statusMsg(oper.removeDomain(tree, dom)) << "\n";
        }
        else if (choice == 5)
        {
            char dom[257];
            DomainInfo info = {};
            cout << "输入要修改的域名：";
            cin >> dom;
            toLower(dom);
            Status s = oper.findInTree(tree, dom, info);
            if (s != OK)
            {
                cout << statusMsg(s) << "\n";
            }
            else
            {
                cout << "输入新分类 新 IP：";
                cin >> info.category >> info.ip;
                s = tool.checkIP(info.ip) ? oper.updateDomain(tree, dom, info) : ERR_INVALID;
                cout << statusMsg(s) << "\n";
            }
        }
        else if (choice == 6)
        {
            int total = 0, height = 0, cnt = 0, n = 0;
            oper.getStats(tree, total, height);
            cout << "有效域名总数：" << total << "  树高：" << height << " 层\n";

            DomainInfo arr[MAX_N];
            char types[20][20];
            int tcnt[20] = { 0 };
            tree.getAll(arr, MAX_N, cnt);
            for (int i = 0; i < cnt; i++)
            {
                if (arr[i].category[0] == '\0') continue;
                int j = 0;
                while (j < n && strcmp(types[j], arr[i].category) != 0) j++;
                if (j == n && n < 20) strcpy_s(types[n++], 20, arr[i].category);
                if (j < n) tcnt[j]++;
            }
            for (int i = 0; i < n; i++)
                cout << "  [" << types[i] << "]：" << tcnt[i] << " 个\n";
        }
        else if (choice == 7)
        {
            DomainInfo arr[MAX_N];
            int cnt = 0;
            tree.getAll(arr, MAX_N, cnt);
            tool.quickSort(arr, cnt, 0);
            cout << "共 " << cnt << " 条（按域名升序）：\n";
            for (int i = 0; i < cnt; i++)
                cout << i + 1 << ". " << arr[i].fullDomain << "  [" << arr[i].category
                     << "]  " << arr[i].ip << "  点击:" << arr[i].hitCount << "\n";
        }
        else if (choice == 8)
        {
            char tld[64];
            DomainInfo arr[MAX_N];
            int cnt = 0;
            cout << "输入顶层域（如 cn / com）：";
            cin >> tld;
            toLower(tld);
            Status s = tree.listByTLD(tld, arr, MAX_N, cnt);
            if (s != OK)
            {
                cout << statusMsg(s) << "\n";
            }
            else
            {
                cout << "顶层域 ." << tld << " 下共 " << cnt << " 条子域名：\n";
                for (int i = 0; i < cnt; i++)
                    cout << "  " << arr[i].fullDomain << "  [" << arr[i].category << "]  " << arr[i].ip << "\n";
            }
        }
        else if (choice == 9)
        {
            DomainInfo arr[MAX_N], tmp;
            int cnt = 0;
            tree.getAll(arr, MAX_N, cnt);
            auto t1 = chrono::high_resolution_clock::now();
            for (int i = 0; i < cnt; i++) oper.findInTree(tree, arr[i].fullDomain, tmp);
            auto t2 = chrono::high_resolution_clock::now();
            DomainInfo* sorted = tool.quickSort(arr, cnt, 0);
            auto t3 = chrono::high_resolution_clock::now();
            for (int i = 0; i < cnt; i++) tool.binarySearch(sorted, cnt, arr[i].fullDomain, tmp);
            auto t4 = chrono::high_resolution_clock::now();
            double treeMs = chrono::duration<double, milli>(t2 - t1).count();
            double binMs = chrono::duration<double, milli>(t4 - t3).count();
            printf("测速样本 %d 条：树内查找 %.4f ms，快排后折半查找 %.4f ms\n", cnt, treeMs, binMs);
        }
        else if (choice == 10)
        {
            tool.generateRandom(20, tree);
            cout << "已随机生成 20 条域名。\n";
        }
        else if (choice == 11)
        {
            cout << statusMsg(tool.loadFile("domains.txt", tree)) << "\n";
        }
        else if (choice == 12)
        {
            cout << statusMsg(tool.saveFile("domains.txt", tree)) << "\n";
        }
        else
        {
            cout << "请输入 0~12 之间的选项。\n";
        }
    }
}
