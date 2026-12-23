// src/f4staging/f4blk_142490000_9_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"

// @f4 0x142499a50
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142499a50 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPathing {
class EdgeFoundVisitor {
public:
    virtual ~EdgeFoundVisitor() {}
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
    virtual ~SortIntersectingEdgesFunctor();
    IntersectingEdgeArray edges;
};

// src: PC_PDB_2019 0x142499a50
SortIntersectingEdgesFunctor::~SortIntersectingEdgesFunctor() {}
}
}   // namespace f4m_142499a50
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
