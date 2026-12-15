#include "DomainDataTool.h"

void DomainDataTool::releasePointer()
{
    if (pointer) 
    {
        delete[] pointer;
        pointer = nullptr;
        domain_capacity = 0;
    }
}

void DomainDataTool::ensureCapacity(int need)
{
    if (need <= domain_capacity) 
        return;
    int newCapacity;
    if(domain_capacity != 0)
        newCapacity = domain_capacity;
    else
        newCapacity = 1;
    while (newCapacity < need) 
        newCapacity *= 2;
    DomainInfo* newPointer = new DomainInfo[newCapacity];
    if (!newPointer) 
        return;
    delete[] pointer;
    pointer = newPointer;
    domain_capacity = newCapacity;
    return;
}

int DomainDataTool::getCount(DomainTree &tree)
{
    int count = 0;
    DomainInfo* tempPointer=new DomainInfo[1024];
    tree.getAll(tempPointer, 1024, count);
    delete[] tempPointer;
    return count;
}

int DomainDataTool::stringCmp(const char* a, const char* b) const
{
    while (*a && *b) 
    {
        if (*a != *b) 
            return *a - *b;
        a++; b++;
    }
    return *a - *b;
}

bool DomainDataTool::lessThan(const DomainInfo& x, const DomainInfo& y, int sortBy) const
{
    if(sortBy == 0) 
        return stringCmp(x.fullDomain, y.fullDomain) < 0;
    else if(sortBy == 1) 
        return stringCmp(x.category, y.category) < 0;
    else if(sortBy == 2) 
        return stringCmp(x.ip, y.ip) < 0;
    else if(sortBy == 3) 
        return x.hitCount < y.hitCount;
    else 
        return false;
}

Status DomainDataTool::generateRandom(int count, DomainTree& tree)
{
    srand(static_cast<unsigned int>(time(nullptr)));
    for (int i = 0; i < count; ++i) 
    {
        DomainInfo RandomInfo;
        snprintf(RandomInfo.fullDomain, sizeof(RandomInfo.fullDomain), "www.testdomain%d.com", rand() % 10000);
        snprintf(RandomInfo.category, sizeof(RandomInfo.category), "category%d", rand() % 10);
        snprintf(RandomInfo.ip, sizeof(RandomInfo.ip), "%d.%d.%d.%d", rand() % 256, rand() % 256, rand() % 256, rand() % 256);
        RandomInfo.hitCount = rand() % 1000;
        tree.insertDomain(RandomInfo);
    }
    return Status::OK;
}

void DomainDataTool::compareSpeed(DomainTree& tree, DomainOperator& oper, DomainDataTool& tool, const char *aimInfo)
{
    clock_t start, end;
    int count = 0;
    ensureCapacity(getCount(tree));
    tree.getAll(pointer, domain_capacity, count);

    start = clock();
    DomainInfo temp;
    oper.findInTree(tree, aimInfo, temp);
    end = clock();
    double treesearchTime = static_cast<double>(end - start) / CLOCKS_PER_SEC;

    start = clock();
    DomainInfo *sortedArr = tool.quickSort(pointer, count, 0);
    tool.binarySearch(sortedArr, count, aimInfo, temp);
    end = clock();
    double binarysearchTime = static_cast<double>(end - start) / CLOCKS_PER_SEC;

    printf("树内查找时间: %.6f seconds\n", treesearchTime);
    printf("排序后折半查找时间: %.6f seconds\n", binarysearchTime);
    delete[] sortedArr;
    releasePointer();
}
