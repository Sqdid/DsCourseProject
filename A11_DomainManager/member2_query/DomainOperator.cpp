#include "DomainOperator.h"

#include <cstdlib>
#include <cstring>
#include "../common/splitDomain.h"
DomainOperator::DomainOperator() {

}
DomainOperator::~DomainOperator() {

}

bool DomainOperator::equals(char* a,char* b) {
   while (*a==*b) {
       if (*a=='\0') {
           return true;
       }
       ++a;
       ++b;
   }
    return false;
}

bool DomainOperator::removeChildTree(TreeNode *parent, char *label) {
    if (parent==nullptr||label==nullptr) {
        return false;
    }
    TreeNode** link=&parent->firstChild;
    while (*link!=nullptr) {
        if (!equals((*link)->label,label)) {
            link=&(*link)->nextSibling;
        }
        else {
            break;
        }
    }
    if (*link==nullptr) {
        return false;
    }
    TreeNode* temp=*link;
    *link=temp->nextSibling;
    temp->nextSibling=nullptr;
    freeTree(temp);
    return true;
}
void DomainOperator::freeTree(TreeNode* parent) {
    TreeNode* child=parent->firstChild;
    while (child!=nullptr) {
        TreeNode* next=child->nextSibling;
        freeTree(child);
        child=next;
    }
    delete parent;
}
TreeNode* DomainOperator::find(char* target,TreeNode* parent) {
    if (parent== nullptr||target == nullptr) return nullptr;
    TreeNode* root = parent->firstChild;
    while (root!=nullptr&&!equals(root->label,target)) {
        root=root->nextSibling;
    }
    return root;
}

TreeNode* DomainOperator::findNode(DomainTree& tree,const char* fullDomain) {//逐层查找
    TreeNode* root=tree.getRoot();
    int setNum=0;
    int maxCap=1;
    for (const char *c = fullDomain;*c!='\0';c++) {
        if (*c=='.') {
            maxCap++;
        }
    }
    auto seg=new char [maxCap][256];
    splitDomain(fullDomain,seg,maxCap,setNum);
    TreeNode* cur=root;
    for (int i=0;i<setNum;i++) {
        cur=find(seg[i],cur);
        if (cur==nullptr||!cur->isValid) {
            break;
        }
    }
    delete [] seg;
    return cur;
}

void DomainOperator::stats(TreeNode* root, int depth, int &total, int &height) {
    if (root==nullptr) return;
    if (root->isValid) {
        total++;
    }
    if (depth>height) {
        height=depth;
    }
    for (TreeNode* child=root->firstChild;child!=nullptr;child=child->nextSibling) {
        stats(child,depth+1,total,height);
    }
}
