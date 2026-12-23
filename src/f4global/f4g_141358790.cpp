#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <ctype.h>

// src: PC_PDB_2019 (BSFixedString: the interned string handle; assignment from text bound in the map)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);

    void* pData;
};

// src: PC_PDB_2019 (ScrapHeap: the thread's scratch allocator; Allocate and Deallocate bound in the map)
class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
    void Deallocate(void* apMemory);
};

extern const uint64_t DAT_1438110a8;   // the length of "scripts:" (a file static of the unit, no map name)

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x141358790
void ConvertObjPathToName(const char* asObjPath, BSFixedString& arsObjName)
{
    const unsigned int uiLength = (unsigned int)strlen(asObjPath);
    char* pPath = (char*)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiLength + 1, 8);
    char* pLowerPath = (char*)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiLength + 1, 8);
    for (unsigned int i = 0; i < uiLength + 1; ++i)
    {
        char cChar = asObjPath[i];
        if (cChar == '\\' || cChar == '/')
            cChar = ':';
        pPath[i] = cChar;
        pLowerPath[i] = (char)tolower(cChar);
    }

    // Q14: the first search comes before the two cursors are set (the game sets them after the strstr call)
    char* pFound = strstr(pLowerPath, "scripts:");
    char* pSearch = pLowerPath;
    char* pName = pLowerPath;
    while (pFound)
    {
        if (pFound == pSearch || pFound[-1] == ':')
            pName = pFound + DAT_1438110a8;
        pSearch = pFound + DAT_1438110a8;
        pFound = strstr(pSearch, "scripts:");
    }

    pName += pPath - pLowerPath;
    char* pExtension = strchr(pName, '.');
    if (pExtension)
        *pExtension = '\0';
    arsObjName = pName;

    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pLowerPath);
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pPath);
}
}
}
