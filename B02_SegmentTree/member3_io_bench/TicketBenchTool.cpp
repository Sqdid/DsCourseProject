#include"TicketBenchTool.h"

void TicketBenchTool::releasePointer()
{
    if(!ticketSystem.empty())
    {
        std::vector<TicketSystem>().swap(ticketSystem);
    }
}

void TicketBenchTool::addSystem(TicketSystem sys)
{
    ticketSystem.push_back(sys);
    return;
}

State TicketBenchTool::generateRandomOrders(int stationCount, int orderCount, std::vector<OrderRecord>& outOrders)
{
    srand(static_cast<unsigned int>(time(nullptr)));
    OrderRecord newRecord;
    outOrders.resize(orderCount);
    for(int i=0;i<orderCount;i++)
    {
        newRecord.orderId=i+1;
        newRecord.fromStation=rand() % stationCount +1;
        newRecord.toStation=rand() % stationCount +1;
        while(newRecord.fromStation==newRecord.toStation)
        {
            newRecord.toStation=rand()% stationCount +1;
        };
        newRecord.count=rand() % 10;
        newRecord.type=rand() % 2;
        outOrders.push_back(newRecord);
    }
    return State::OK;
}

void TicketBenchTool::runBenchmark(int stationCount, int seats, int opCount, BenchResult& outResult)
{
    clock_t start,end;
    std::vector<OrderRecord> outOrders;
    TicketSystem sys=ticketSystem[0];
    std::vector<int> ticketArr(stationCount,seats);
    int orderCount = 10;
    generateRandomOrders(stationCount,orderCount,outOrders);

    start=clock();
    for(int i=0;i<orderCount;i++)
    {
        if(outOrders[i].type==0)
            sys.refundTicket(outOrders[i].fromStation,outOrders[i].toStation,outOrders[i].count);
        if(outOrders[i].type==1)
            sys.buyTicket(outOrders[i].fromStation,outOrders[i].toStation,outOrders[i].count);
    }
    end=clock();
    outResult.segTreeMs=static_cast<double>(end- start) / CLOCKS_PER_SEC;

    start=clock();
    int istart,iend;
    for(int i=0;i<orderCount;i++)
    {
        istart=outOrders[i].fromStation;
        iend=outOrders[i].toStation;
        if(istart>iend)
        {
            int temp=istart;
            istart=iend;
            iend=temp;
        }
        if(outOrders[i].type==1)
        {
            for(int j=0;j<stationCount;j++)
            {
                if(j>=start && j<=iend)
                {
                    if(outOrders[i].count>ticketArr[j])
                    {
                        printf("票数不足\n");
                        continue;
                    }
                    ticketArr[j]=ticketArr[j]-outOrders[i].count;
                }
            }
        }
        if(outOrders[i].type==0)
        {
            for(int j=0;j<stationCount;j++)
            {
                if(j>=start && j<=iend)
                {
                    if(outOrders[i].count + ticketArr[j]>seats)
                        ticketArr[j]=seats;
                    ticketArr[j]=ticketArr[j]+outOrders[i].count;
                }
            }
        }

    }
     
    end=clock();
    outResult.bruteForceMs=static_cast<double>(end - start) / CLOCKS_PER_SEC;
    outResult.opCount=opCount;
    outResult.stationCount=stationCount;
    return;
}