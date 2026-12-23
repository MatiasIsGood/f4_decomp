#include "f4_common.h"

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Array allocations of the game go through its memory manager.
void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Description with a small table of values copied by value.
struct ValueTableData
{
    uint64_t header;
    uint64_t source;
    uint64_t target;
    uint64_t* values;
    uint8_t valueCount;
    uint8_t mode;
    uint8_t priority;
    uint8_t flags;

    ValueTableData* FUN_14030ace0(const ValueTableData& other);
};

// Copies other into this object, giving it its own copy of the value table.
ValueTableData* ValueTableData::FUN_14030ace0(const ValueTableData& other)
{
    header = other.header;
    source = other.source;
    target = other.target;
    valueCount = other.valueCount;
    if (valueCount)
    {
        values = new uint64_t[valueCount];
        // Only four bytes per entry are copied.
        memcpy_s(values, valueCount * 4, other.values, valueCount * 4);
    }
    else
    {
        values = 0;
    }
    mode = other.mode;
    priority = other.priority;
    flags = other.flags;
    return this;
}
