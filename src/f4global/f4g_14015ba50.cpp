#include "f4_common.h"
#include "Setting.h"

// src: PC_PDB_2019 0x14015ba50
// Shared/FormComponents/TESLeveledList.cpp

// The memory context a leveled-list free runs in.
const uint32_t kContextFreeLeveledList = 0x62;

class TESForm;

class ContainerItemExtra
{
public:
    ~ContainerItemExtra();

    uint64_t unk00; // 0x00
    uint64_t unk08; // 0x08
    uint64_t unk10; // 0x10
};

struct LEVELED_OBJECT
{
    TESForm* pForm;                 // 0x00
    ContainerItemExtra* pItemExtra; // 0x08
    uint16_t usLevel;               // 0x10
    uint16_t usCount;               // 0x12
    uint8_t ucChanceNone;           // 0x14
    uint8_t ucUnk15[3];             // 0x15

    ~LEVELED_OBJECT();
};

inline LEVELED_OBJECT::~LEVELED_OBJECT()
{
    if (pItemExtra)
    {
        pItemExtra->~ContainerItemExtra();
        ::operator delete(pItemExtra);
    }
}

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopy);
};

class TESLeveledList : public BaseFormComponent
{
public:
    void FreeLeveledList();

    TESForm* pChanceGlobal;              // 0x08
    void* pKeywordChanceA;               // 0x10
    LEVELED_OBJECT* pLeveledListA;       // 0x18
    LEVELED_OBJECT** pScriptAddedListA;  // 0x20
    uint8_t ucScriptListCount;           // 0x28
    uint8_t ucBaseListCount;             // 0x29
    uint8_t cChanceNone;                 // 0x2A
    uint8_t cLLFlags;                    // 0x2B
    uint8_t cMaxUseAllCount;             // 0x2C
};

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~BSMemoryContext()
    {
        DAT_146a8c9c0 = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

extern "C"
{
    void FUN_141b0f450(char* cbuffer, unsigned int* fence);
    void FUN_141b0f2e0(char* cbuffer, void* pData, bool abUnk);
    extern uint32_t DAT_1438cce00;
    extern char DAT_1438cc980[];
}

inline void operator delete(void* pData)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, pData, false);
}

inline void operator delete[](void* pData)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, pData, false);
}

void TESLeveledList::FreeLeveledList()
{
    BSMemoryContext context(kContextFreeLeveledList);

    if (pLeveledListA)
        delete[] pLeveledListA;
    pLeveledListA = 0;
    ucBaseListCount = 0;

    delete[] pScriptAddedListA;
    pScriptAddedListA = 0;
    ucScriptListCount = 0;
}
