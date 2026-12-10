#ifndef IO_VALID_H
#define IO_VALID_H

#include "DomainInfo.h"
#include "Status.h"
#include "TreeNode.h"
#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <ctime>

enum Status 
{
    OK,
    ERROR,
    FILE_ERR,
    INVALID_ARG
};

class DomainTree;
class DomainOperator;

class DomainDataTool
{
    private:

    DomainInfo* sortBuf;
    int bufCount;
    int bufCapacity;
    bool Bufexpand(int newCap);
    int stringCmp(const char* a, const char* b) const;
    bool lessThan(const DomainInfo& x, const DomainInfo& y, int sortBy) const;
    int partition(DomainInfo* arr, int l, int r, int sortBy);
    void qsRec(DomainInfo* arr, int l, int r, int sortBy);

    public:

    bool checkIP(const char* ip)
    {
        if (ip == nullptr || *ip == '\0') 
            return false;
        int length = 0, num = 0, dotCount = 0;
        while (*ip != '\0') 
        {
            if (*ip == '.') 
            {
                if (length == 0 || num > 255) 
                    return false;
                length = 0; num = 0; dotCount++;
                ip++;
                continue;
            }
            if (!isdigit(*ip)) 
                return false;
            num = num * 10 + (*ip - '0');
            length++;
            ip++;
        }
        return dotCount == 3 && length > 0 && num <= 255;
    }
    bool checkDomain(const char* domain)
    {
        if (domain == nullptr || *domain == '\0') 
            return false;
        for (;*domain != '\0';domain++) 
        {
            char ch = *domain;
        if (!((ch >='a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '.' || ch == '-')) 
            return false;
        }
        return true;
    }
    Status loadFile(const char* path, DomainTree& tree);
    Status saveFile(const char* path, DomainTree& tree);
    Status generateRandom(int count, DomainTree& tree);
    void quickSort(DomainInfo* arr, int count, int sortBy);
    Status binarySearch(const DomainInfo* sortedArr, int count, const char* fullDomain, DomainInfo& outInfo);
    void compareSpeed(DomainTree& tree, DomainOperator& oper, const char* path);
};

#endif