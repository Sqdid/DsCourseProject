#pragma once
#include "../common/DomainInfo.h"
#include "../common/Status.h"
#include "../common/TreeNode.h"
#include "../member1_tree/DomainTree.h"
class DomainOperator {
    private:
    TreeNode* find(char* target,TreeNode* parent);
    static bool equals(char *a, char *b);
    TreeNode* findNode(DomainTree& tree,const char* fullDomain);
    bool removeChildTree(TreeNode* parent,char* label);
    void freeTree(TreeNode* parent);
    void stats(TreeNode* root,int depth,int &total,int &height);
public:
    DomainOperator();
    ~DomainOperator();
    Status findInTree(DomainTree& tree,const char* fullDomain,DomainInfo& outInfo);//逐层查找
    Status updateDomain(DomainTree& tree, const char* fullDomain, const DomainInfo& newInfo);//修改已有域名属性
    Status removeDomain(DomainTree& tree, const char* fullDomain);//摘链，递归释放
    Status getStats(DomainTree& tree, int& outTotal, int& outHeight);//统计有效域名数量，树高，顶层域数量
};