// src/f4staging/f4blk_141c20000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiObject.h"


// @f4 0x141c27bf0
namespace f4m_141c27bf0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class NiBlendAccumTransformInterpolator : public NiObject {
public:
    // NiBlendAccumTransformInterpolator::NiBlendAccumTransformInterpolator  // src: modding community (Buffout 4 PDB)
    NiBlendAccumTransformInterpolator* FUN_141c29690();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiBlendAccumTransformInterpolator::CreateObject()
{
    MemoryContextScope context(116);
    void* memory = GetMemoryManager().FUN_141b0efd0(0x78, 0, false);  // sizeof(NiBlendAccumTransformInterpolator)
    if (memory) {
        return static_cast<NiBlendAccumTransformInterpolator*>(memory)->FUN_141c29690();
    }
    return 0;
}
}   // namespace f4m_141c27bf0
