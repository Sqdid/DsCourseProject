#include<iostream>
#include"DomainTree.h"
#include"../common/String.h"
#include"../member2_query/DomainOperator.h"
using namespace std;

Status res;

int main()
{
    int n;
    cin >> n;
    DomainTree *root=new(DomainTree);
    DomainOperator *op=new(DomainOperator);
    while(n--)
    {
        char domain[257];
        cin >> domain;
        DomainInfo info;
        info.category[0]='\0';
        strCopy(info.fullDomain,domain);
        info.hitCount=0;
        info.ip[0]='0';
        info.ip[1]='\0';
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
        DomainInfo info1;
        res=op->findInTree(*root,search,info1);
        if(res==ERR_NOT_FOUND)
        {
            continue;
        }
        cout << info1.ip << "\n";
        cout << info1.fullDomain;
    }
}