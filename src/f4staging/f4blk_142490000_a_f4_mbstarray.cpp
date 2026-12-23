// src/f4staging/f4blk_142490000_a_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x14249a890
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14249a890 {
#define BSTARRAY_SPECIAL_MEMBERS

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(char* buffer, uint32_t* initFence);

namespace BSPathing {
class EdgeFoundVisitor {
public:
    virtual ~EdgeFoundVisitor() {}
    static void operator delete(void* memory) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(memory, false);
    }
};
}

struct IntersectingEdgeArray : BSScrapArrayAllocator, BSTArrayBase {
    ~IntersectingEdgeArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

namespace {
struct SortIntersectingEdgesFunctor : public BSPathing::EdgeFoundVisitor {
public:
    virtual ~SortIntersectingEdgesFunctor() {}
    void* FUN_14249a890(unsigned int flags);
    IntersectingEdgeArray edges;
};
}

// src: PC_PDB_2019 0x14249a890
void* SortIntersectingEdgesFunctor::FUN_14249a890(unsigned int flags) {
    this->SortIntersectingEdgesFunctor::~SortIntersectingEdgesFunctor();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace f4m_14249a890
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
