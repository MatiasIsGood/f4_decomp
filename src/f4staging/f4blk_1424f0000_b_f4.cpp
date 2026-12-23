// src/f4staging/f4blk_1424f0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1424fb140
namespace f4m_1424fb140 {
// The live count that NiRefObject's destructor drops.
extern "C" long DAT_145c08e70;

// The destructor of BSTArrayBase and the destructor of BSTArrayHeapAllocator are not
// declared in the image, so they are called by placeholder as free functions.
extern "C" void FUN_141b10fc0(BSTArrayBase* base);
extern "C" void FUN_141b11250(BSTArrayHeapAllocator* allocator);

template <class T, class Allocator>
struct BSTArray {
    Allocator allocator;
    BSTArrayBase base;

    ~BSTArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

class NiRefObject {
public:
    virtual ~NiRefObject() { _InterlockedDecrement(&DAT_145c08e70); }
    unsigned int uiRefCount;
};

class BSNavmeshObstacleCoverData : public NiRefObject {
public:
    virtual ~BSNavmeshObstacleCoverData();

    BSTArray<struct BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x1424fb140
BSNavmeshObstacleCoverData::~BSNavmeshObstacleCoverData()
{
}
}   // namespace f4m_1424fb140
