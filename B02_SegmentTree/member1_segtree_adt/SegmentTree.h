#pragma once
#include"../common/Type.h"
#include"../common/State.h"
#include<vector>

class SegmentTree
{
    private:
        std::vector<RangeStats>segTree;
        int num=0;
        void buildTree(int index,int left,int right,std::vector<RangeStats>initDatas);//build私有递归函数
    public:
        SegmentTree()=default;
        ~SegmentTree()=default;
        State build(const std::vector<int>& initDatas);//传入各站点票数初始化线段树
        State pointUpdate(int index,int newVal);//修改单点座位数
        State rangeAdd(int left,int right,int addVal);//区间增加座位数
        State rangeQuery(int left,int right,RangeStats & outStats);//区间查询信息
        int size();//返回当前区间长度
};