#include"DomainTree.h"
#include"../common/splitDomain.h"
#include"../common/String.h"

Status DomainTree::insert(TreeNode*parent,const DomainInfo&info,char seg[][256],int segNum,int depth)
{
    if(depth==segNum)
    {
        if(parent->isValid==true)
        {
            return ERR_EXISTS;
        }
    parent->isValid=true;
    parent->info=info;
    return OK;
    }
    TreeNode* curr=parent->firstChild;
    while(curr!=nullptr)
    {
        if(strCmp(curr->label,seg[depth]))
        {
            break;
        }
        curr=curr->nextSibling;
    }
    if(curr==nullptr)
    {
        TreeNode* newNode=new TreeNode;
        newNode->isValid=false;
        strCopy(newNode->label,seg[depth]);
        newNode->firstChild=nullptr;
        newNode->nextSibling=parent->firstChild;
        parent->firstChild=newNode;
        curr=newNode;
    }
    return insert(curr,info,seg,segNum,depth+1);
}

Status DomainTree::insertDomain(const DomainInfo&info)
{
    int maxCap=256;
    char seg[256][256];
    int segNum=0;
    int depth=0;
    splitDomain(info.fullDomain,seg,maxCap,segNum);
    if(segNum==0)
    {
        return ERR_INVALID;
    }
    return insert(root,info,seg,segNum,depth);
}