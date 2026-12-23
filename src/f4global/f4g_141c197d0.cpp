#include "f4_common.h"
#include <intrin.h>

// src: PC_PDB_2019 0x141c197d0
// NiControllerSequence::InterpArrayItem's vector deleting destructor: walk the
// item array backwards, release each item's two smart pointers, then release
// the block through the memory manager.

class NiRefObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();

    volatile long m_uiRefCount;         // +0x08

    void DecRefCount()
    {
        long remaining = _InterlockedDecrement(&m_uiRefCount);
        if (remaining == 0)
            DeleteThis();
    }
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);

public:
    void Deallocate(void* apBlock, bool abFreeMemory);
};

// A derived helper reaches the protected static function without changing MemoryManager itself.
class MemoryManagerAccess : public MemoryManager
{
public:
    static void UpdateInit(char* apBuffer, unsigned int* apInitFence)
    {
        UpdateInitState(apBuffer, apInitFence);
    }
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

// The engine's delete settles the memory manager before it releases a block.
inline void operator delete(void* apBlock) throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManagerAccess::UpdateInit(DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)DAT_1438cc980)->Deallocate(apBlock, false);
}

template <class T> class NiPointer
{
public:
    T* m_pObject;

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

namespace NiControllerSequence {

class InterpArrayItem
{
public:
    NiPointer<NiRefObject> m_spInterpolator;    // +0x00
    NiPointer<NiRefObject> m_spInterpCtlr;      // +0x08
    void* m_pkBlendInterp;                      // +0x10
    unsigned char m_ucBlendIdx;                 // +0x18
    unsigned char m_ucPriority;                 // +0x19
};

} // namespace NiControllerSequence

template <class T> void ReleaseItems(T* apItems) { delete[] apItems; }
template void ReleaseItems<NiControllerSequence::InterpArrayItem>(NiControllerSequence::InterpArrayItem*);
