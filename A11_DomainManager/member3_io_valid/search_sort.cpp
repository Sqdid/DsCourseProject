#include"DomainDataTool.h"

DomainInfo* DomainDataTool::quickSort(DomainInfo* arr, int count, int sortBy)
{
    if (count <= 1) return arr;
    else
    {
        DomainInfo mid = arr[count / 2];
        int i = 0, j = count - 1;
        while (i <= j) 
        {
            while (lessThan(arr[i], mid, sortBy)) i++;
            while (lessThan(mid, arr[j], sortBy)) j--;
            if (i <= j) 
            {
                DomainInfo temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
                i++; j--;
            }
        }
        quickSort(arr, j + 1, sortBy);
        quickSort(arr + i, count - i, sortBy);
    }
    return arr;
}

Status DomainDataTool::binarySearch(const DomainInfo* sortedArr, int count, const char* fullDomain, DomainInfo& outPutInfo)
{
    int left = 0, right = count - 1;
    while (left <= right) 
    {
        int mid = left + (right - left) / 2;
        int cmp = stringCmp(sortedArr[mid].fullDomain, fullDomain);
        if (cmp == 0) 
        {
            outPutInfo = sortedArr[mid];
            return Status::OK;
        }
        else if (cmp < 0) 
            left = mid + 1;
        else 
            right = mid - 1;
    }
    return Status::ERR_NOT_FOUND;
}