#pragma once
#include "../common/DomainInfo.h"
#include "../common/Status.h"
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

public:
    void run();
};
