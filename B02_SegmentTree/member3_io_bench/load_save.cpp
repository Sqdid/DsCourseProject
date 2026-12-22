#include"TicketBenchTool.h"

State TicketBenchTool::loadFromFile(const std::string& path, TicketSystem& sys)
{
    FILE *file = fopen(path.c_str(), "r");
    if (!file) 
        return State::ERR_IO;
    char line[1024];
    int stationCount,seats;
    fgets(line, sizeof(line), file);
    sscanf(line, "%d %d",stationCount,seats);
    std::vector<std::string> stations;
    std::string singalstation;
    for(int i=0;i<stationCount;i++)
    {
        fscanf(file,"%s",singalstation);
        stations.push_back(singalstation);
    }
    sys.initLine(stations,seats);
    std::string type,start,end;
    int ticketCount,istart,iend,ticketRemain;
    while (fgets(line, sizeof(line), file)) 
    {
        if (sscanf(line, "%s %s %s %d", type, start, end, ticketCount) == 4) 
        {
            for(int i=0;i<stations.size();i++)
            {
                if(start==stations[i])
                    istart=i;
                if(end==stations[i])
                    iend=i;
            }
            if(type=="BUY")
                sys.buyTicket(istart,iend,ticketCount);
            if(type=="REFUND")
                sys.refundTicket(istart,iend,ticketCount);
        }
        else if (sscanf(line, "%s %s %s", type, start, end) == 3) 
        {
            for(int i=0;i<stations.size();i++)
            {
                if(start==stations[i])
                    istart=i;
                if(end==stations[i])
                    iend=i;
            }
            if(type=="QUERY")
                sys.queryRemain(istart,iend,ticketRemain);
        }
    }
    addSystem(sys);
    fclose(file);
    return State::OK;
}

State TicketBenchTool::saveFile(const std::string& path, TicketSystem& system)
{
    FILE *file = fopen(path.c_str(), "w");
    SegmentTree segmentTree;
    std::vector<std::string> stations;
    int capacity;
    std::vector<OrderRecord> order;
    system.getAll(order,segmentTree,stations,capacity);
    if (!file) 
        return State::ERR_IO;
    fprintf(file,"%d %d\n",stations.size(),capacity);
    for(int i=0;i<stations.size();i++)
    {
        fprintf(file,"%s ",stations[i]);
    }
    fprintf(file,"\n");
    int orderCount=order.size();
    for(int i=0;i<orderCount;i++)
    {
        if(order[i].type==0)
            fprintf(file,"REFUND %s %s %d\n",stations[order[i].fromStation],stations[order[i].toStation],order[i].count);
        if(order[i].type==1)
            fprintf(file,"BUY %s %s %d\n",stations[order[i].fromStation],stations[order[i].toStation],order[i].count);
    }
    fclose(file);
    return State::OK;
}


State TicketBenchTool::saveStatsReport(const std::string& log, TicketSystem& sys, const BenchResult& bench)
{
    FILE *file = fopen(log.c_str(), "a");
    if (!file) 
        return State::ERR_IO;
    SegmentTree segmentTree;
    std::vector<std::string> stations;
    int capacity;
    std::vector<OrderRecord> record;
    sys.getAll(record,segmentTree,stations,capacity);
    time_t now=time(nullptr);
    struct tm* t=localtime(&now);
    char ts[32];
    strftime(ts,sizeof(ts),"%y-%m-%d %H:%M:%S",t);
    fprintf(file,"[%s]:\n",ts);
    fprintf(file,"[OrderRecord]\n");
    for(int i=0;i<record.size();i++)
    {
        if(record[i].type)
            fprintf(file,"BUY:\n编号:%d\n始发站:%d\n终点站:%d\n票数:%d\n",record[i].orderId,record[i].fromStation,record[i].toStation,record[i].count);
        fprintf(file,"REFUND:\n编号:%d\n始发站:%d\n终点站:%d\n票数:%d\n",record[i].orderId,record[i].fromStation,record[i].toStation,record[i].count);
    }
    fprintf(file,"[BenchResult]\n");
    fprintf(file,"站点数:%d\n操作数量:%d\n线段树操作耗时:%lf\n暴力操作耗时:%lf\n\n",bench.stationCount,bench.opCount,bench.segTreeMs,bench.bruteForceMs);

    fclose(file);
    releasePointer();
    return State::OK;
}