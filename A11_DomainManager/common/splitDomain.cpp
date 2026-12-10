#include"splitDomain.h"

void splitDomain(const char* fullDomain,char seg[][64],int maxCap,int&segNum)
{
    segNum=0;
    if(fullDomain==nullptr)
    {
        return;
    }
    int len=0;
    int charcnt=0;
    while(fullDomain[len]!='\0'&&fullDomain[len]!=' ')
    {
        len++;
    }
    for(int i=len-1;i>=0;i--)
    {
        if(segNum>=maxCap||charcnt>=63)
        {
            return;
        }
        if(fullDomain[i]=='.')
        {
            seg[segNum][charcnt]='\0';
            charcnt=0;
            segNum++;
        }
        else
        {
            seg[segNum][charcnt++]=fullDomain[i];
        }
        if(i==0)
        {
            seg[segNum][charcnt]='\0';
        }
    }
    for(int i=0;i<segNum;i++)
    {
        int charCnt=0;
        int num=0;
        while(seg[i][charCnt]!='\0')
        {
            num++;
            charCnt++;
        }
        char temp[64];
        for(int j=0;j<num;j++)
        {
            temp[j]=seg[i][num-j-1];
        }
        for(int j=0;j<num;j++)
        {
            seg[i][j]=temp[j];
        }
    }
}
