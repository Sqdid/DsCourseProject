#include"DomainTree.h"
#include"DomainTree.h"

DomainTree:: DomainTree()
{
    root=new TreeNode;
    root->isValid=false;
    root->label[0]='.';
    root->label[1]='\0';
    root->firstChild=nullptr;
    root->nextSibling=nullptr;
}

DomainTree:: ~DomainTree()
{
    destroyTree(root);
}