#define _CRT_SECURE_NO_WARNINGS
#include"DomainDataTool.h"
#include"../member2_query/DomainOperator.h"
#include <cstdio>
#include <cstring>

static int failed = 0;

static void check(bool ok, const char* name)
{
    if (!ok)
        failed++;
    printf("%s %s\n", ok ? "[通过]" : "[失败]", name);
}

int main()
{
    DomainDataTool tool;
    DomainOperator oper;
    DomainTree tree;

    check(tool.checkIP("192.168.1.1") && !tool.checkIP("256.1.1.1") && !tool.checkIP("1.2.3"),
        "checkIP：合法IP返回true，越界/段数不足返回false\n");
    char test1[256], test2[256];
    for (;;)
    {
        printf("输入待检验IP(quit进行下一项):");
        scanf("%s", &test1);
        if (strcmp(test1, "quit") == 0)
            break;
        else if (tool.checkIP(test1))
            printf("IP合法\n");
        else
            printf("IP非法\n");
    }
    check(tool.checkDomain("www.baidu.com") && !tool.checkDomain("www_baidu.com"),
        "checkDomain；合法域名返回true，含非法字符返回false\n");
    for (;;)
    {
        printf("输入待检验域名(quit进行下一项):");
        scanf("%s", &test2);
        if (strcmp(test2, "quit") == 0)
            break;
        else if (tool.checkDomain(test2))
            printf("域名合法\n");
        else
            printf("域名非法\n");
    }
    check(tool.generateRandom(100, tree) == Status::OK, "generateRandom：返回Status::OK");
    DomainInfo arr[128];
    int count = 0;
    tree.getAll(arr, 128, count);
    check(count > 0, "generateRandom：域名已插入树中");
    printf("树中域名数量：%d\n", count);
    if (count == 0)
    {
        printf("没有插入任何域名，测试终止\n");
        return 1;
    }

    check(tool.saveFile("domain.txt", tree) == Status::OK, "saveFile：保存成功");
    DomainTree tree2;
    check(tool.loadFile("domain.txt", tree2) == Status::OK, "loadFile：读取成功");
    DomainInfo tmp[128];
    int count2 = 0;
    tree2.getAll(tmp, 128, count2);
    check(count2 == count, "saveFile/loadFile：读回数量与保存前一致");
    remove("domain.txt");

    tool.quickSort(arr, count, 0);
    bool sorted = true;
    for (int i = 1; i < count; i++)
        if (strcmp(arr[i - 1].fullDomain, arr[i].fullDomain) > 0)
            sorted = false;
    check(sorted, "quickSort：按域名升序排序");

    DomainInfo found;
    check(tool.binarySearch(arr, count, arr[count / 2].fullDomain, found) == Status::OK,
        "binarySearch：查找到存在的域名");
    check(tool.binarySearch(arr, count, "no.such.domain", found) == Status::ERR_NOT_FOUND,
        "binarySearch：不存在的域名返回ERR_NOT_FOUND");

    printf("\ncompareSpeed（树内查找与排序+折半查找的耗时）：\n");
    tool.compareSpeed(tree, oper, tool, arr[count / 2].fullDomain);

    printf("\n测试结束：%s\n", failed == 0 ? "全部通过" : "存在失败项");
    return 0;
}
