#pragma once
#include"../common/Type.h"
#include"../common/State.h"
#include<vector>

class SegmentTree
{
    private:
        std::vector<RangeStats>segTree;//使用vector存储线段树（默认n*4个节点，形成完全二叉树）
        int num=0;
        void buildTree(int index,int left,int right,const std::vector<int>&initDatas);//build私有递归函数
        void pushUp(int treeIndex);//回溯建树
        void updatePoint(int treeIndex,int left,int right,int index,int newVal);//pointUpdate私有递归函数
        void addRange(int treeIndex,int left,int right,int targrtLeft,int targetRight,int addVal);//rangeAdd私有递归函数
        RangeStats queryRange(int treeIndex,int left,int right,int targetLeft,int targetRight);//区间搜索私有函数
    public:
        SegmentTree()=default;
        ~SegmentTree()=default;
        State build(const std::vector<int>& initDatas);//传入各站点票数初始化线段树
        State pointUpdate(int index,int newVal);//修改单点座位数
        State rangeAdd(int targetLeft,int targetRight,int addVal);//区间增加座位数
        State rangeQuery(int left,int right,RangeStats & outStats);//区间查询信息
        int size();//返回当前区间长度
};