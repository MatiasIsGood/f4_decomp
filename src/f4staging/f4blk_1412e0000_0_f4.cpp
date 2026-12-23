// src/f4staging/f4blk_1412e0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1412e0170
namespace f4m_1412e0170 {
// An interned engine string: only its destruction is needed here.
// src: RTTI (??1BSFixedString@@QEAA@XZ)
class BSFixedString {
public:
    ~BSFixedString();

    void* data;  // 0x00
};

// src: shared symbol (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
extern "C" void FUN_141b0f450(MemoryManager* manager, int* state);
extern "C" MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

// A reference-counted object holding two interned strings above its count.
// src: reasoned name (the count at +0x00 and the two string members)
struct RefObject {
    volatile long refCount;  // 0x00
    uint32_t pad004;         // 0x04
    BSFixedString first;     // 0x08
    BSFixedString second;    // 0x10

    void Release();          // src: reasoned name (reference-counted release)

    ~RefObject()
    {
    }
};

// Drops the reference count; on the last reference, destroys the two strings
// and returns the block to the engine heap.  src: reasoned name
void RefObject::Release()
{
    if (this != NULL && _InterlockedDecrement(&refCount) == 0)
    {
        this->~RefObject();

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        DAT_1438cc980.Deallocate(this, false);
    }
}
}   // namespace f4m_1412e0170
