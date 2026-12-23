// src/f4staging/f4blk_1400d0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1400dc560
namespace f4m_1400dc560 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1400dc560
{
    explicit ScopedMemoryContext_1400dc560(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1400dc560() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiAVObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;     // 0x08
    char pad0c[0x28 - 0x0c];
    void* m_pkParent;               // 0x28
};

// TaskQueueInterface::QueueNodeDetach
void FUN_140d58ae0(void* queue, NiAVObject* object) throw();
extern void* DAT_145ac64f0;

// src: PC_PDB_2019 0x1400dc560
struct DataItem_1400dc560
{
    NiAVObject* spArrow3D;      // 0x00
    uint64_t uiTimeStamp;       // 0x08
    void* pSource;              // 0x10

    bool ReplaceWithNULL();
};

bool DataItem_1400dc560::ReplaceWithNULL()
{
    ScopedMemoryContext_1400dc560 scope(0x5e);
    bool result = false;
    if (spArrow3D)
    {
        result = true;
        if (spArrow3D->m_pkParent)
            FUN_140d58ae0(DAT_145ac64f0, spArrow3D);
    }
    NiAVObject* old = spArrow3D;
    if (old)
    {
        spArrow3D = 0;
        if (AtomicDecrement(&old->m_uiRefCount) == 0)
            old->DeleteThis();
    }
    uiTimeStamp = 0;
    pSource = 0;
    return result;
}
}   // namespace f4m_1400dc560
