// src/f4staging/f4blk_142530000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x142536580
namespace f4m_142536580 {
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

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// A message to a moving actor.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MovementMessage {
public:
    MovementMessage() : type(0) {}
    virtual ~MovementMessage();

    uint32_t type;
};

// Tells a moving actor to warp along several points.  src: RTTI (vtable name); layout src: reasoned
class MovementMessageWarpToMultiple : public MovementMessage {
public:
    MovementMessageWarpToMultiple()
    {
    }
    ~MovementMessageWarpToMultiple();

    BSTArray points;
};

// Allocates and constructs a new MovementMessageWarpToMultiple.  src: modding community (Buffout 4 PDB)
template <>
MovementMessage* BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x28, 0, false);  // sizeof(MovementMessageWarpToMultiple)
    return memory ? new (memory) MovementMessageWarpToMultiple : 0;
}
}   // namespace f4m_142536580
