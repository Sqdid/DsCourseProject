#include"DomainTree.h"
#include"..\common\String.h"

Status DomainTree::listByTLD(const char *tld,DomainInfo* outArr,int maxCap,int &outCount)
{
    TreeNode* node=root->firstChild;
    outCount=0;
    while(node!=nullptr)
    {
        if(strCmp(node->label,tld))
        {
            break;
        }
        node=node->nextSibling;
    }
    if(node==nullptr)
    {
        return ERR_NOT_FOUND;
    }
    getInfo(node->firstChild,outArr,maxCap,outCount);
    return OK;
}