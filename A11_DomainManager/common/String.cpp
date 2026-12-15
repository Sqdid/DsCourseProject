#include"String.h"

bool strCmp(const char*str1,const char*str2)
{
    int i=0;
    while(true)
    {
        if(str1[i]==str2[i])
        {
            if(str1[i]=='\0')
            {
                return true;
            }
            i++;
            continue;
        }
        return false;
    }
}

void strCopy(char*str1,const char *str2)
{
    int i=0;
    while(str2[i]!='\0')
    {
        str1[i]=str2[i];
        i++;
    }
    str1[i]='\0';
}