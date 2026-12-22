#include"SegmentTree.h"

void SegmentTree::buildTree(int index,int left,int right,const std::vector<int>&initDatas)
{
    if(left==right)//出递归，叶子节点直接赋值单点座位数
    {
        segTree[index].sumVal=initDatas[left];
        segTree[index].maxVal=initDatas[left];
        segTree[index].minVal=initDatas[left];
        return;
    }
    int mid=(left+right)/2;
    buildTree(index*2,left,mid,initDatas);
    buildTree(index*2+1,mid+1,right,initDatas);
    pushUp(index);
}

State SegmentTree::build(const std::vector<int>&initDatas)
{
    if(initDatas.empty())
    {
        num=0;
        segTree.clear();
        return ERR_INVALID;
    }
    num=initDatas.size();
    segTree.assign(4*num,{0,0,0});//给所有节点初始化为0
    int rootIndex=1;
    int left=0;
    int right=num-1;
    buildTree(rootIndex,left,right,initDatas);
    return OK;
}