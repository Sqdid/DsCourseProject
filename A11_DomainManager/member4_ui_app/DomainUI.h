#pragma once
#include "../common/DomainInfo.h"
#include "../common/Status.h"
#include "../member1_tree/DomainTree.h"
#include "../member2_query/DomainOperator.h"
#include "../member3_io_valid/DomainDataTool.h"

void toLower(char* s);
const char* statusMsg(Status s);
void printMenu();
void run();
