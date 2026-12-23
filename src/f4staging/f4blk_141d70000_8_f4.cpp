// src/f4staging/f4blk_141d70000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141d78870
namespace f4m_141d78870 {
// Destroys the three deferred-command arrays of one thread: each array gives its block back to its allocator, then
// its base and its allocator are destroyed (the last of them called in tail position).

// The heap block of a BSTArray over a 16-byte aligned allocator.  src: PDB 1.10.155 (type and member layout)
class BSTAlignedHeapArrayAllocatorBase
{
public:
    void*    pBuffer;
    uint32_t iAllocSize;
};

void FUN_141b11720(BSTAlignedHeapArrayAllocatorBase* allocator);   // BSTAlignedHeapArrayAllocatorBase::Deallocate (src: PDB 1.10.155)
void FUN_141b11790(BSTAlignedHeapArrayAllocatorBase* allocator);   // its destructor (src: PDB 1.10.155)
void FUN_141b10fc0(BSTArrayBase* base);                            // BSTArrayBase's destructor (src: PDB 1.10.155)

// A BSTArray over the aligned allocator; only its teardown is modelled.
struct AlignedHeapArray
{
    ~AlignedHeapArray()
    {
        if (allocator.pBuffer)
        {
            FUN_141b11720(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11790(&allocator);
    }

    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
};

// src: PDB 1.10.155 (class names, member names and layout)
class bhkCharRigidBodyManager
{
public:
    struct ThreadLocalCharRBDeferredCmds
    {
        ~ThreadLocalCharRBDeferredCmds();

        AlignedHeapArray SetCharRBLinVelCmdA;
        AlignedHeapArray AddConstraintImmCmdA;
        AlignedHeapArray HandleBumpedCharacterCmdA;
    };
};

// src: PDB 1.10.155 (function name)
bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::~ThreadLocalCharRBDeferredCmds()
{
}
}   // namespace f4m_141d78870
