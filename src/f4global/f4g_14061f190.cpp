#include "f4_common.h"
#include "Setting.h"

// src: PC_PDB_2019 0x14061f190
// Shared/TESForms/Character/TESTopicInfo.cpp

class TESResponse
{
public:
    TESResponse();
    void Copy(TESResponse* apCopy);

    void* pResponseText;        // 0x00
    TESResponse* pNext;         // 0x08
    unsigned int Data;          // 0x10
    unsigned int FaceArchetype; // 0x14
};

class ResponseListWrapper
{
public:
    void ClearResponseList();
    void CopyResponseList(TESResponse* apHead);

    TESResponse* pHead; // 0x00
};

extern "C"
{
    void FUN_141b0f450(char* apBuffer, unsigned int* apInitState);
    void* FUN_141b0efd0(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

inline void* operator new(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, auiSize, 0, false);
}

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class MemoryContext
{
public:
    MemoryContext(unsigned int auiContext) : m_uiPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~MemoryContext() { DAT_146a8c9c0 = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

void ResponseListWrapper::CopyResponseList(TESResponse* apHead)
{
    ClearResponseList();

    TESResponse* pPrevious = 0;
    while (apHead)
    {
        MemoryContext context(87);

        TESResponse* pCopy = new TESResponse;
        pCopy->Copy(apHead);

        if (pPrevious)
        {
            pPrevious->pNext = pCopy;
        }
        else if (!pHead)
        {
            pHead = pCopy;
        }
        else
        {
            TESResponse* pTail = pHead;
            while (pTail->pNext)
                pTail = pTail->pNext;
            pTail->pNext = pCopy;
        }

        pPrevious = pCopy;
        apHead = apHead->pNext;
    }
}
