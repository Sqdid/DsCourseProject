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
    std::vector<OrderRecord>().swap(outOrders);
    outOrders.resize(orderCount);
    for(int i=0;i<orderCount;i++)
    {
        newRecord.orderId=i+1;
        newRecord.fromStation=rand() % stationCount;
        newRecord.toStation=rand() % stationCount;
        while(newRecord.fromStation==newRecord.toStation)
        {
            newRecord.toStation=rand()% stationCount;
        };
        newRecord.count=rand() % 6;
        newRecord.type=rand() % 2;
        outOrders.push_back(newRecord);
    }
    return State::OK;
}

State TicketBenchTool::runBenchmark(int stationCount, int seats, int opCount, BenchResult& outResult)
{
    clock_t start,end;
    std::vector<OrderRecord> outOrders;
    TicketSystem sys=ticketSystem[0];
    std::vector<int> ticketArr(stationCount,seats);
    generateRandomOrders(stationCount,opCount,outOrders);

    start=clock();
    for(int i=0;i<opCount;i++)
    {
        if(outOrders[i].type==0)
            sys.refundTicket(outOrders[i].fromStation,outOrders[i].toStation,outOrders[i].count);
        else if(outOrders[i].type==1)
            sys.buyTicket(outOrders[i].fromStation,outOrders[i].toStation,outOrders[i].count);
    }
    end=clock();
    outResult.segTreeMs=(static_cast<double>(end- start) / CLOCKS_PER_SEC)*1000;

    start=clock();
    int istart,iend;
    for(int i=0;i<opCount;i++)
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
                if(j>=istart && j<=iend)
                {
                    if(outOrders[i].count>ticketArr[j])
                    {
                        printf("票数不足\n");
                        continue;
                    }
                    else
                        ticketArr[j]=ticketArr[j]-outOrders[i].count;
                }
            }
        }
        if(outOrders[i].type==0)
        {
            for(int j=0;j<stationCount;j++)
            {
                if(j>=istart && j<=iend)
                {
                    if(outOrders[i].count + ticketArr[j]>seats)
                        ticketArr[j]=seats;
                    else
                        ticketArr[j]=ticketArr[j]+outOrders[i].count;
                }
            }
        }

    }
    end=clock();
    outResult.bruteForceMs=(static_cast<double>(end - start) / CLOCKS_PER_SEC)*1000;
    outResult.opCount=opCount;
    outResult.stationCount=stationCount;
    return State::OK;
}