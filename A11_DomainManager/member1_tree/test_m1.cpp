#include<iostream>
#include"DomainTree.h"
#include"../common/String.h"
#include""
using namespace std;

Status res;

int main()
{
    int n;
    cin >> n;
    DomainTree *root=new(DomainTree);
    while(n--)
    {
        char domain[257];
        cin >> domain;
        DomainInfo info;
        info.category[0]='\0';
        strCopy(info.fullDomain,domain);
        info.hitCount=0;
        info.ip[0]='\0';
        res=root->insertDomain(info);
        if(res==ERR_EXISTS)
        {
            cout << "the domain has existed\n";
        }
    }
    while(1)
    {
        char search[257];
        cin >> search;

    }
}