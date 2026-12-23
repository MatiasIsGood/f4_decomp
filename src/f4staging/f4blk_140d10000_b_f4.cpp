// src/f4staging/f4blk_140d10000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140d1b020
namespace f4m_140d1b020 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140d1b020
{
    explicit ScopedMemoryContext_140d1b020(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140d1b020() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct BGSImpactManagerDebugDatum;

namespace BGSImpactManager {
class ImpactDebugDataManager
{
public:
    void Disable();

    BSTArrayHeapAllocator DebugDataAlloc;  // 0
    uint32_t DebugDataSize;                // 0x10 (BSTArray size)
    uint32_t pad14;
    BSSpinLock DebugDataLock;              // 0x18
    uint32_t uiTrackerIndex;               // 0x20
    uint32_t eCurrentLogLevel;             // 0x24
    bool bDebugEnabled;                    // 0x28
    bool bDataChanged;                     // 0x29
};
}

// src: PC_PDB_2019 0x140d1b020
void BGSImpactManager::ImpactDebugDataManager::Disable()
{
    DebugDataLock.Lock();
    if (bDebugEnabled)
    {
        ScopedMemoryContext_140d1b020 scope(8);
        bDebugEnabled = false;
        if (DebugDataAlloc.data)
        {
            DebugDataAlloc.Deallocate();
            DebugDataSize = 0;
        }
    }
    DebugDataLock.Unlock();
}
}   // namespace f4m_140d1b020
