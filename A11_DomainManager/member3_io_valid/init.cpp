#include "io_valid.h"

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
        DomainInfo info;
    }
    return Status::OK;
}

void DomainDataTool::compareSpeed(DomainTree& tree, DomainOperator& oper, const char* path)
{
    clock_t start, end;
    start = clock();

    end = clock();
    double treesearchTime = static_cast<double>(end - start) / CLOCKS_PER_SEC;

    start = clock();
    
    end = clock();
    double binarysearchTime = static_cast<double>(end - start) / CLOCKS_PER_SEC;

    printf("树内查找时间: %.6f seconds\n", treesearchTime);
    printf("折半查找时间: %.6f seconds\n", binarysearchTime);
}

