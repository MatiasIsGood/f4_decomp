#include "f4_common.h"
#include <memory>

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Allocates raw storage for a number of elements.
Element* FUN_14022cec0(size_t count)
{
    std::allocator<Element> allocator;
    return allocator.allocate(count);
}
