#include"DomainDataTool.h"

bool DomainDataTool::checkDomain(const char* domain)
{
    if (domain == nullptr || *domain == '\0') 
        return false;
    for (;*domain != '\0';domain++) 
    {
        char ch = *domain;
        if (!((ch >='A' && ch <= 'Z') || (ch >='a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '.' || ch == '-')) 
            return false;
    }
    return true;
}

bool DomainDataTool::checkIP(const char* ip)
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