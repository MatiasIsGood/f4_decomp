#include "f4_common.h"
#include "Setting.h"

// src: PC_PDB_2019 0x14014e450
// Shared/FormComponents/TESContainer.cpp

// The memory context a container entry copy runs in.
const uint32_t kContextContainerCopy = 0x62;

class TESBoundObject;

class ContainerItemExtra
{
public:
    ContainerItemExtra();
    void Copy(const ContainerItemExtra* apCopy);
    bool IsDefault() const;

    uint64_t unk00; // 0x00
    uint64_t unk08; // 0x08
    uint64_t unk10; // 0x10
};

class ContainerObject
{
public:
    void Copy(ContainerObject* apCopy);

    int i_count;                    // 0x00
    TESBoundObject* pObj;           // 0x08
    ContainerItemExtra* pItemExtra; // 0x10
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
    void* FUN_141b0efd0(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t DAT_1438cce00;
    extern char DAT_1438cc980[];
}

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

void ContainerObject::Copy(ContainerObject* apCopy)
{
    BSMemoryContext context(kContextContainerCopy);

    if (!apCopy)
        return;

    pObj = apCopy->pObj;
    i_count = apCopy->i_count;

    if (!apCopy->pItemExtra)
        return;

    if (apCopy->pItemExtra->IsDefault())
        return;

    pItemExtra = new ContainerItemExtra();
    pItemExtra->Copy(apCopy->pItemExtra);
}
