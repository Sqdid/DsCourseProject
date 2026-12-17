#include"SegmentTree.h"
#include<algorithm>

RangeStats SegmentTree::queryRange(int treeIndex,int left,int right,int targetLeft,int targetRight)
{
    if(targetLeft<=left&&targetRight>=right)
    {
        return segTree[treeIndex];
    }
    int mid=(left+right)/2;
    if(targetRight<=mid)
    {
        return queryRange(2*treeIndex,left,mid,targetLeft,targetRight);
    }
    else if(targetLeft>mid)
    {
        return queryRange(2*treeIndex+1,mid+1,right,targetLeft,targetRight);
    }
    else
    {
        RangeStats leftStats = queryRange(2*treeIndex,left,mid,targetLeft,targetRight);
        RangeStats rightStats = queryRange(2*treeIndex+1,mid+1,right,targetLeft,targetRight);
        RangeStats finalStats;
        finalStats.maxVal=std::max(leftStats.maxVal,rightStats.maxVal);
        finalStats.minVal=std::min(leftStats.minVal,rightStats.minVal);
        finalStats.sumVal=leftStats.sumVal+rightStats.sumVal;
        return finalStats;
    }
}

State SegmentTree::rangeQuery(int targetLeft,int targetRight,RangeStats&outStats)
{
    if((num==0)||(targetLeft<0||targetRight>=num)||(targetLeft>targetRight))
    {
        return ERR_RANGE;
    }
    int treeIndex=1;
    int left=0;
    int right=num-1;
    outStats=queryRange(treeIndex,left,right,targetLeft,targetRight);
    return OK;
}