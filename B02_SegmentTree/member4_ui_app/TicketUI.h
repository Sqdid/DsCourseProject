#pragma once
#include <string>
#include <vector>
#include "../common/State.h"
#include "../common/Type.h"
#include "../member2_ticket_sys/TicketSystem.h"
#include "../member3_io_bench/TicketBenchTool.h"

const char* stateMsg(State s);
void printMenu();
void showLineStatus(TicketSystem& sys);
void run();
