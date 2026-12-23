// src/f4staging/f4blk_1406b0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1406b9760
namespace f4m_1406b9760 {
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState() {}
};

extern void FUN_141b10fc0(BSTArrayBase* elements);
extern void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct ChildArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
    ~ChildArray() {
        if (allocator.data) {
            allocator.Deallocate();
            elements.size = 0;
        }
        FUN_141b10fc0(&elements);
        FUN_141b11250(&allocator);
    }
};

class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState {
public:
    virtual ~BGSProcedureTreeSimultaneousExecState();
    virtual void RecycleChildren();

    ChildArray children;
};

// src: PC_PDB_2019 0x1406b9760
BGSProcedureTreeSimultaneousExecState::~BGSProcedureTreeSimultaneousExecState()
{
    RecycleChildren();
}
}   // namespace f4m_1406b9760
