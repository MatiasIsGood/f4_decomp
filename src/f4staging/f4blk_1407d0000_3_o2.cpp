// src/f4staging/f4blk_1407d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1407d3150
namespace f4m_1407d3150 {
struct TerrainManager;

// The allocator that keeps a bounded array's first elements inside itself.  src: RTTI
template <unsigned int InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndStorage;
};

typedef BSTSmallArrayHeapAllocator<108> EntryStorage;
typedef BSTArrayAllocatorFunctor<EntryStorage> EntryAllocator;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern TerrainManager* DAT_145a57a20;
extern EntryStorage DAT_143749fe0;
extern uint32_t DAT_14374a058;
extern uint32_t DAT_143749f88;
extern uint32_t DAT_143749fa0;
extern bool DAT_145a579f0;

bool FUN_141b10f40(uint32_t* count, EntryAllocator* allocator, uint32_t capacity,
                   uint32_t minimumCapacity, uint32_t elementSize);

// Puts the per-thread allocation context back when the block ends.
struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

// Opens the terrain entry table for a new manager and reports whether it was rebuilt.
TerrainManager* FUN_1407d3150(TerrainManager* manager)
{
    DAT_145a57a20 = manager;
    AllocationContextScope scope;
    scope.Enter(0x2f);

    EntryAllocator allocator(&DAT_143749fe0);
    FUN_141b10f40(&DAT_14374a058, &allocator, DAT_143749fe0.capacityAndStorage & 0x7fffffffu,
                  DAT_143749f88 + 1, 12);

    if (DAT_143749f88 > 0)
    {
        DAT_145a579f0 = true;
        if (DAT_143749fa0 > 0)
        {
            scope.Leave();
            return manager;
        }
    }
    DAT_145a579f0 = false;
    scope.Leave();
    return manager;
}
}   // namespace f4m_1407d3150

// @f4 0x1407d3ef0
namespace f4m_1407d3ef0 {
extern "C" void* DAT_145a57a18;

struct TargetStruct
{
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x132 - 0x18];
    uint16_t unk132;
};

extern "C" bool FUN_1407d3ef0(void* unused, TargetStruct* self)
{
    if (self != nullptr)
    {
        if (self->unk10 == DAT_145a57a18)
        {
            if (self->unk132 > 0)
            {
                return true;
            }
        }
    }

    return false;
}
}   // namespace f4m_1407d3ef0
