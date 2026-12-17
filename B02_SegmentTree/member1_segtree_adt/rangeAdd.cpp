#include"SegmentTree.h"

void SegmentTree::addRange(int treeIndex,int left,int right,int targetLeft,int targetRight,int addVal)
{
    if(left==right)//叶子节点直接加
    {
        segTree[treeIndex].maxVal+=addVal;
        segTree[treeIndex].minVal+=addVal;
        segTree[treeIndex].sumVal+=addVal;
        return;
    }
    int mid=(left+right)/2;
    if(targetLeft<=mid)//检测左右边界是否包裹mid
    {
        addRange(2*treeIndex,left,mid,targetLeft,targetRight,addVal);
    }
    if(targetRight>mid)
    {
        addRange(2*treeIndex+1,mid+1,right,targetLeft,targetRight,addVal);
    }
    pushUp(treeIndex);//从叶子节点回溯更新父亲节点值
}

State SegmentTree::rangeAdd(int targetLeft,int targetRight,int addVal)
{
    if((num==0)||(targetLeft<0||targetRight>=num)||(targetLeft>targetRight))
    {
        return ERR_RANGE;
    }
    int treeIdex=1;
    int left=0;
    int right=num-1;
    addRange(treeIdex,left,right,targetLeft,targetRight,addVal);
    return OK;
} 