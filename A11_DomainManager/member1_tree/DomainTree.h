#pragma once 
#include"../common/TreeNode.h"

class DomainTree
{
    private:
    TreeNode* root;
    void destroyTree(TreeNode*root);//析构函数私有函数，递归地删除兄弟孩子树
    void getInfo(TreeNode*root,DomainInfo*outArr,int&maxCap,int&outCount);//getAll函数私有递归查询函数
    Status insert(TreeNode*parent,const DomainInfo&info,char seg[][256],int segNum,int depth);//insertDomain私有递归插入函数
    public:
    DomainTree();
    ~DomainTree();
    TreeNode* getRoot();
    Status listByTLD(const char *tld,DomainInfo* outArr,int maxCap,int &outCount);//输入tld（顶层域名）输出排序结果到outArr里，并且传入maxCap防止溢出
    void getAll(DomainInfo* outArr,int maxCap,int &outCount);
    Status insertDomain(const DomainInfo&info);
};