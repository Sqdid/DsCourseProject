#pragma once
#include "../common/DomainInfo.h"
#include "../common/Status.h"
#include "../common/TreeNode.h"
#include "../common/splitDomain.h"
#include "../member1_tree/DomainTree.h"
#include "../member2_query/DomainOperator.h"
#include "../member3_io_valid/DomainDataTool.h"

class DomainUI
{
private:
    DomainTree tree;
    DomainOperator oper;
    DomainDataTool tool;

    void printMenu();
    void showTree();

public:
    void run();
};
