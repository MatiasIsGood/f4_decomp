// src/f4staging/f4blk_140560000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140562800
namespace f4m_140562800 {
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_140044040(void*, void*, int);
bool FUN_140131a50(void*, char*) throw();

struct TESFile_140562800
{
    uint8_t pad0[0x2b8];
    uint32_t uiChunkSize;
};

struct MemoryContextScope_140562800
{
    int iSaved;

    MemoryContextScope_140562800(int aiContext) throw()
        : iSaved(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aiContext;
    }

    ~MemoryContextScope_140562800() throw()
    {
        DAT_146a8c9c0 = iSaved;
    }
};

struct BGSEntryPointFunctionDataBooleanGraphVariable_140562800
{
    bool FUN_140562800(TESFile_140562800* apFile);
};

bool BGSEntryPointFunctionDataBooleanGraphVariable_140562800::FUN_140562800(TESFile_140562800* apFile)
{
    MemoryContextScope_140562800 scope(0x62);
    MemoryManager::AutoScrapBuffer buffer(apFile->uiChunkSize, 8);
    char* pBuffer = static_cast<char*>(buffer.pPtr);
    FUN_140131a50(apFile, pBuffer);
    FUN_140044040((uint8_t*)this + 0x18, pBuffer, 0);
    return true;
}
}   // namespace f4m_140562800
