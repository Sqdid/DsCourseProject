#include "../common/splitDomain.h"
#include "DomainOperator.h"
#include <cstdlib>

Status DomainOperator::findInTree(DomainTree& tree,const char* fullDomain,DomainInfo& outInfo) {//逐层查找
    TreeNode* n=DomainOperator::findNode(tree,fullDomain);
    if (n==nullptr||!n->isValid) {
        return Status::ERR_NOT_FOUND;
    }
    outInfo=n->info;
    return Status::OK;
}

Status DomainOperator::updateDomain(DomainTree &tree, const char *fullDomain, const DomainInfo &newInfo) {
    TreeNode* n=DomainOperator::findNode(tree,fullDomain);
    if (n==nullptr||!n->isValid) {
        return Status::ERR_NOT_FOUND;
    }
    n->info=newInfo;
    return Status::OK;
}

Status DomainOperator::removeDomain(DomainTree& tree,const char* fullDomain) {
    TreeNode* root = tree.getRoot();
    if (root==nullptr||fullDomain==nullptr) {
        return Status::ERR_NOT_FOUND;
    }
    int setNum=0;
    int maxCap=1;
    for (const char *c = fullDomain;*c!='\0';c++) {
        if (*c=='.') {
            maxCap++;
        }
    }
    auto seg=new char [maxCap][256];
    splitDomain(fullDomain,seg,maxCap,setNum);
    for (int i=0;i<setNum-1;i++) {
        root=find(seg[i],root);
    }
    bool found=false;
    if (setNum<=0) {
        return Status::ERR_NOT_FOUND;
    }
    found=removeChildTree(root,seg[setNum-1]);
    if (found==false) {
        return Status::ERR_NOT_FOUND;
    }
    return Status::OK;
}

Status DomainOperator::getStats(DomainTree &tree, int &outTotal, int &outHeight) {
    TreeNode* root=tree.getRoot();
    outTotal=0;
    outHeight=0;
    if (root==nullptr) {
        return Status::ERR_NOT_FOUND;
    }
    outTotal=0;
    outHeight=0;
    stats(root,0,outTotal,outHeight);
    return Status::OK;
}
