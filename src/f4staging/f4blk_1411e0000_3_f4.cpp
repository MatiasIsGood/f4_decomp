// src/f4staging/f4blk_1411e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1411e3c20
namespace f4m_1411e3c20 {
// src: reasoned name unknown; kept as the placeholder.
// Collects candidates into a scrap array (FUN_1411e3880) and, when there are any, lets FUN_1411e3cf0 pick from them.

void FUN_141b10d00(BSTArrayBase* base);   // BSTArrayBase's constructor
void FUN_141b10fc0(BSTArrayBase* base);   // BSTArrayBase's destructor

class ScrapHeap;

// The block of a BSScrapArray: the scrap heap it came from, the data and its capacity.
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArray1411e3c20
{
    ScrapArray1411e3c20() { FUN_141b10d00(&base); }
    ~ScrapArray1411e3c20()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

bool FUN_1411e3880(void* owner, void* source, float radius, ScrapArray1411e3c20* candidates);
bool FUN_1411e3cf0(void* owner, void* source, float radius, void* filter, ScrapArray1411e3c20* candidates,
                   void* result);

bool FUN_1411e3c20(void* owner, void* source, float radius, void* filter, void* result)
{
    bool found = false;
    ScrapArray1411e3c20 candidates;
    if (FUN_1411e3880(owner, source, radius, &candidates))
        found = FUN_1411e3cf0(owner, source, radius, filter, &candidates, result);
    return found;
}
}   // namespace f4m_1411e3c20
