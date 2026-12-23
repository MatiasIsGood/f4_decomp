// src/f4staging/f4blk_141c10000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141c1a780
namespace f4m_141c1a780 {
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
class NiInterpController : public NiObject {
protected:
    // NiInterpController::NiInterpController  // src: PC_PDB_2019 0x141c1b820
    NiInterpController();
    uint8_t pad010[0x38];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSMultiTargetTreadTransfController : public NiInterpController {
public:
    BSMultiTargetTreadTransfController() : field048(0), field050(0), field058(0), field060(0) {}
    static NiObject* CreateObject();

    void* field048;  // src: reasoned (+0x48)
    uint16_t field050;  // src: reasoned (+0x50)
    uint8_t unk052;  // src: reasoned (not set by the constructor)
    uint8_t unk053;  // src: reasoned (not set by the constructor)
    uint32_t unk054;  // src: reasoned (not set by the constructor)
    void* field058;  // src: reasoned (+0x58)
    uint16_t field060;  // src: reasoned (+0x60)
    uint8_t unk062;  // src: reasoned (not set by the constructor)
    uint8_t unk063;  // src: reasoned (not set by the constructor)
    uint32_t unk064;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c1a780
NiObject* BSMultiTargetTreadTransfController::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(BSMultiTargetTreadTransfController), 0, false);
    if (memory) {
        return new (memory) BSMultiTargetTreadTransfController;
    }
    return 0;
}
}   // namespace f4m_141c1a780
