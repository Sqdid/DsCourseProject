#include"DomainDataTool.h"

Status DomainDataTool::loadFile(const char* path, DomainTree& tree)
{
    FILE* file = fopen(path, "r");
    if (!file) 
        return Status::ERR_NOT_FOUND;
    int count = 0;
    char line[1024];
    ensureCapacity(1024);
    while (fgets(line, sizeof(line), file)) 
    {
        if (sscanf(line, "%256s %19s %19s %d", pointer[count].fullDomain, pointer[count].category, pointer[count].ip, &pointer[count].hitCount) == 4) 
        {
            tree.insertDomain(pointer[count]);
            count++;
        }
    }
    releasePointer();
    fclose(file);
    return Status::OK;
}

Status DomainDataTool::saveFile(const char* path, DomainTree& tree)
{
    FILE* file = fopen(path, "w");
    if (!file) 
        return Status::ERR_NOT_FOUND;
    
    int count = 0;
    ensureCapacity(getCount(tree));
    tree.getAll(pointer, domain_capacity, count);

    for (int i = 0; i < count; ++i) 
    {
        fprintf(file, "%s %s %s %d\n", pointer[i].fullDomain, pointer[i].category, pointer[i].ip, pointer[i].hitCount);
    }

    fclose(file);
    releasePointer();
    return Status::OK;
}