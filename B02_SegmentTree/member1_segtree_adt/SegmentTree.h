#pragma once
#include"../common/Type.h"
#include"../common/Status.h"
#include<vector>

class SegmentTree
{
    private:
        std::vector<RangeStats> SegTree;
        int num=0;
    public:
        Status build(const std::vector<long long>& initDatas);//传入各站点票数初始化线段树
        Status pointUpdate(int index,)
};