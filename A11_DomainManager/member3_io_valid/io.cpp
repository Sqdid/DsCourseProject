#include"io_valid.h"

Status DomainDataTool::loadFile(const char* path, DomainTree& tree)
{
    FILE* file = fopen(path, "r");
    if (!file) 
        return Status::ERR_NOT_FOUND;
    DomainInfo info;
    while (fscanf(file, "%256s %19s %19s %d", info.fullDomain, info.category, info.ip, &info.hitCount) == 4) 
    {
        tree.insertDomain();
    }

    fclose(file);
    return Status::OK;
}

Status DomainDataTool::saveFile(const char* path, DomainTree& tree)
{
    FILE* file = fopen(path, "w");
    if (!file) 
        return Status::ERR_NOT_FOUND;
    DomainInfo* allDomains;
    int count = tree.getAll();

    for (int i = 0; i < count; ++i) 
    {
        fprintf(file, "%s %s %s %d\n", allDomains[i].fullDomain, allDomains[i].category, allDomains[i].ip, allDomains[i].hitCount);
    }

    fclose(file);
    return Status::OK;
}