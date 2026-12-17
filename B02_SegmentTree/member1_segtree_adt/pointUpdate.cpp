#include"SegmentTree.h"

void SegmentTree::updatePoint(int treeIndex,int left,int right,int index,int newVal)
{
    if(left==right)
    {
        segTree[treeIndex].sumVal=newVal;
        segTree[treeIndex].minVal=newVal;
        segTree[treeIndex].maxVal=newVal;
        return;
    }
    int mid=(left+right)/2;
    if(index<=mid)
    {
        updatePoint(2*treeIndex,left,mid,index,newVal);
    }
    else
    {
        updatePoint(2*treeIndex+1,mid+1,right,index,newVal);
    }
    pushUp(treeIndex);
}

State SegmentTree::pointUpdate(int index,int newVal)
{
    if((num==0)||(index<0||index>=num))
    {
        return ERR_RANGE;
    }
    int treeIndex=1;
    int left=0;
    int right=num-1; 
    updatePoint(treeIndex,left,right,index,newVal);
    return OK;
}