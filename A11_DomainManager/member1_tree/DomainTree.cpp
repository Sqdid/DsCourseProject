#include"DomainTree.h"
#include"DomainTree.h"

DomainTree:: DomainTree()//域名树构造函数
{
    root=new TreeNode;
    root->isValid=false;
    root->label[0]='.';
    root->label[1]='\0';
    root->firstChild=nullptr;
    root->nextSibling=nullptr;
}

DomainTree:: ~DomainTree()//域名树析构函数
{
    destroyTree(root);
}