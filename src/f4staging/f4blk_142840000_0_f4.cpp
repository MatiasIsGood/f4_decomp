// src/f4staging/f4blk_142840000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142840d60
namespace f4m_142840d60 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator&);
extern void FUN_141b10d00(BSTArrayBase&);
template<class T, class Allocator> class BSTArray {
    Allocator allocator;
    BSTArrayBase elements;
public:
    BSTArray() {
        FUN_141b10fd0(allocator);
        FUN_141b10d00(elements);
    }
    ~BSTArray();
private:
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

class BSMeshCombiner {
public:
    struct ShapeEntry;
    struct DescEntry {
        unsigned __int64 uldesc;
        BSTArray<ShapeEntry, BSTArrayHeapAllocator> shapes[3];
        unsigned uiNumVerts;
        float fExtraLeafAnimData[2];
        bool bHasExtraLeafAnimData;

        DescEntry() : uldesc(0), uiNumVerts(0), bHasExtraLeafAnimData(false) {
            fExtraLeafAnimData[0] = fExtraLeafAnimData[1] = 0.0f;
        }
    };
};

template<>
// src: PC_PDB_2019 0x142840d60
void BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSMeshCombiner::DescEntry* next = static_cast<BSMeshCombiner::DescEntry*>(allocator.data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSMeshCombiner::DescEntry;
}
}   // namespace f4m_142840d60
