#include "../common/splitDomain.h"
#include "DomainOperator.h"
#include <cstdlib>

Status DomainOperator::findInTree(DomainTree& tree,const char* fullDomain,DomainInfo& outInfo) {//逐层查找
    TreeNode* n=DomainOperator::findNode(tree,fullDomain);
    if (n==nullptr||!n->isValid) {
        return Status::ERR_NOT_FOUND;
    }
    n->info.hitCount++;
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
    if (setNum<=0) {
        delete [] seg;
        return Status::ERR_NOT_FOUND;
    }
    TreeNode** path=new TreeNode*[maxCap];
    path[0]=root;
    for (int i=0;i<setNum-1;i++) {
        path[i+1]=find(seg[i],path[i]);
        if (path[i+1]==nullptr) {
            delete [] path;
            delete [] seg;
            return Status::ERR_NOT_FOUND;
        }
    }
    bool found=false;
    found=removeChildTree(path[setNum-1],seg[setNum-1]);
    if (found) {
        for (int i=setNum-1;i>0;i--) {
            if (path[i]->isValid||path[i]->firstChild != nullptr) {
                break;
            }
            removeChildTree(path[i-1],seg[i-1]);
        }
    }
    delete [] path;
    delete [] seg;
    return found ? Status::OK:Status::ERR_NOT_FOUND;
}

Status DomainOperator::getStats(DomainTree &tree, int &outTotal, int &outHeight) {
    TreeNode* root=tree.getRoot();
    outTotal=0;
    outHeight=1;
    if (root==nullptr) {
        return Status::ERR_NOT_FOUND;
    }
    stats(root,1,outTotal,outHeight);
    return Status::OK;
}
