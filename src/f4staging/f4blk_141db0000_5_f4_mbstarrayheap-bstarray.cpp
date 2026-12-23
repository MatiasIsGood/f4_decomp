// src/f4staging/f4blk_141db0000_5_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141db5380
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141db5380 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141db5380 (function name)
// src: PDB 1.10.155 (class, base, member, method, parameter and enumerator names, layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x140011fe0); the game's code inlines it.// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_HAVOK_CONTROLLER = 0x38
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (the
// verified form of 0x141c95bc0 and 0x14031e300)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the default constructor, Clear with its
// parameter); Clear with its body as the template defines it
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (member, the constructor with the body of the game's own copy 0x14000d3e0)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (members, the constructor and Clear with the bodies of the game's own copies 0x1400e9b00 and
// 0x1411eb650)
class BSPrecisionTimer
{
public:
    BSPrecisionTimer() : iStartTime(0), iTargetTime(0) {}

    void Clear() { iTargetTime = 0; }

private:
    __int64 iStartTime;
    __int64 iTargetTime;
};

// src: PDB 1.10.155 (the virtual destructor in slot 0); the ragdoll's ray cast interface
class hkaNpRagdollRaycastInterface
{
public:
    virtual ~hkaNpRagdollRaycastInterface();
};

// src: PDB 1.10.155 (bases, members, the constructor and the virtual destructor); the world pointer and the
// collision group are not used here; a private stand-in until include/ has it
class bhkRagdollPenetrationUtil : public hkaNpRagdollRaycastInterface, public BSIntrusiveRefCounted
{
public:
    class ConstrainedSystem;

    bhkRagdollPenetrationUtil();
    virtual ~bhkRagdollPenetrationUtil();

private:
    BSTArray<ConstrainedSystem*, BSTArrayHeapAllocator> ActiveSystems;
    uint8_t unknown028[0x8];
    BSPrecisionTimer DetectionTimer;
    uint8_t unknown040[0x4];
    unsigned int uiInitAttempts;
    bool bAttemptToInitializeNextUpdate;
};

// A ragdoll penetration helper with no constrained systems, its detection timer cleared and no initialization
// attempts yet; the systems' list is emptied in the Havok controller's memory context.
bhkRagdollPenetrationUtil::bhkRagdollPenetrationUtil()
    : uiInitAttempts(0),
      bAttemptToInitializeNextUpdate(false)
{
    AutoMemContext memContext(MC_HAVOK_CONTROLLER, false, __FILE__, __LINE__);
    ActiveSystems.Clear(true);
    DetectionTimer.Clear();
}
}   // namespace f4m_141db5380
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
