#include "f4_common.h"
#include "Setting.h"

// src: PC_PDB_2019 0x14013ff70
// Shared/FormComponents/BGSIdleCollection.cpp

class TESIdleForm;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class BGSIdleCollection : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);

    unsigned char cIdleFlags;        // 0x08
    unsigned char cIdleCount;        // 0x09
    TESIdleForm** pIdleArray;        // 0x10
    float fTimerCheckForIdle;        // 0x18
};

extern "C"
{
    void FUN_141b0f450(char* apBuffer, unsigned int* apInitState);
    void* FUN_141b0efd0(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
    void FUN_141b0f2e0(char* apBuffer, void* apData, bool abUnknown);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

inline void* operator new[](size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, auiSize, 0, false);
}

inline void operator delete[](void* apData)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, apData, false);
}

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

void BGSIdleCollection::CopyComponent(BaseFormComponent* apCopyFC)
{
    MemoryContext context(98);

    BGSIdleCollection* pCopy = dynamic_cast<BGSIdleCollection*>(apCopyFC);
    if (!pCopy)
        return;

    cIdleFlags = pCopy->cIdleFlags;

    delete[] pIdleArray;
    pIdleArray = 0;
    cIdleCount = 0;

    if (pCopy->cIdleCount)
    {
        pIdleArray = new TESIdleForm*[pCopy->cIdleCount];
        memcpy(pIdleArray, pCopy->pIdleArray, pCopy->cIdleCount * sizeof(TESIdleForm*));
        cIdleCount = pCopy->cIdleCount;
    }

    fTimerCheckForIdle = pCopy->fTimerCheckForIdle;
}
