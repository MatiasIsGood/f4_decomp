// src/f4staging/f4blk_1428c0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1428c5d40
namespace f4m_1428c5d40 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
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

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    uint32_t refCount;
};

// src: RTTI
class NiFloatInterpController : public NiObject {
protected:
    // NiFloatInterpController::NiFloatInterpController  // src: PC_PDB_2019 0x141c565e0
    NiFloatInterpController();
    uint8_t pad010[0x40];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSEffectShaderPropertyFloatController : public NiFloatInterpController {
public:
    BSEffectShaderPropertyFloatController() : field050(0) {}
    static NiObject* CreateObject();

    uint32_t field050;  // src: reasoned (+0x50)
    uint32_t unk054;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x1428c5d40
NiObject* BSEffectShaderPropertyFloatController::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(BSEffectShaderPropertyFloatController), 0, false);
    if (memory) {
        return new (memory) BSEffectShaderPropertyFloatController;
    }
    return 0;
}
}   // namespace f4m_1428c5d40
