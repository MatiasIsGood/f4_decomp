#include "f4_common.h"

class MemoryManager;
void operator delete(void* apMemory);

// The engine's memory manager singleton lives in a static buffer that is set up on first use.
extern char DAT_1438cc980[];           // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;     // MemoryManager uiinitFence

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The game replaces the global operator delete with the memory manager's.
inline void operator delete(void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

#include <string>

// FaceGen binary file reader (only what this function needs).
class FutBinaryFileC {
public:
    FutBinaryFileC(const std::string& aFileName);
    virtual ~FutBinaryFileC();

    bool isCorrectFileId(const std::string& aFileName);

    std::string m_fileName;
    std::string m_fileId;
};

// src: PC_PDB_2019 0x14292f1c0
bool fanIsFgFile(const std::string& fname)
{
    FutBinaryFileC bfile(std::string("FRFG0001"));
    return bfile.isCorrectFileId(fname);
}
