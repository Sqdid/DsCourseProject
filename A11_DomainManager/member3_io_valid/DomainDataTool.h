#ifndef DOMAINDATATOOL_H
#define DOMAINDATATOOL_H

#include "../common/DomainInfo.h"
#include "../common/Status.h"
#include "../common/TreeNode.h"
#include "../member1_tree/DomainTree.h"
#include "../member2_query/DomainOperator.h"
#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <ctime>

class DomainDataTool
{
    private:
    DomainInfo* pointer = nullptr;
    int domain_capacity = 0;
    void ensureCapacity(int need);//确保数组容量
    int getCount(DomainTree &tree);//获取树中域名数量
    void releasePointer();
    int stringCmp(const char* a, const char* b) const;
    bool lessThan(const DomainInfo& x, const DomainInfo& y, int sortBy) const;

    public:
    DomainDataTool() : pointer(nullptr), domain_capacity(0) {}
    ~DomainDataTool() { releasePointer(); }
    DomainDataTool(const DomainDataTool&) = delete;
    DomainDataTool& operator=(const DomainDataTool&) = delete;
    bool checkIP(const char* ip);//检查IP地址是否合法
    bool checkDomain(const char* domain);//检查域名是否合法
    Status loadFile(const char* path, DomainTree& tree);//从文件中读取域名信息并插入到树中
    Status saveFile(const char* path, DomainTree& tree);//将树中的域名信息保存到文件中
    Status generateRandom(int count, DomainTree& tree);//生成随机域名信息并插入到树中
    DomainInfo* quickSort(DomainInfo* arr, int count, int sortBy);//对域名信息数组进行快速排序
    Status binarySearch(const DomainInfo* sortedArr, int count, const char* fullDomain, DomainInfo& outPutInfo);//对排序后的域名信息数组进行折半查找
    void compareSpeed(DomainTree& tree, DomainOperator& oper, DomainDataTool &tool, const char *aiminfo);//比较树内查找和折半查找的速度
};

#endif