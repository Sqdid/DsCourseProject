#include"SegmentTree.h"
#include<algorithm>

void SegmentTree::pushUp(int index)//在叶子节点变更后调用，更新父亲节点值
{
    segTree[index].maxVal=std::max(segTree[index*2].maxVal,segTree[index*2+1].maxVal);
    segTree[index].minVal=std::min(segTree[index*2].minVal,segTree[index*2+1].minVal);
    segTree[index].sumVal=segTree[index*2].sumVal+segTree[index*2+1].sumVal;
    return;
}