// src/f4staging/f4blk_1403e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1403e0000
namespace f4m_1403e0000 {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

// src: reasoned
struct Reference_1403e0000
{
    uint8_t           unk000[0x20];
    BSHandleRefObject handleRef; // 0x20
    uint8_t           unk030[0xB0];
    void*             parentCell; // 0xE0
};

bool FUN_14000ab60(const uint32_t* handle, Reference_1403e0000** reference); // looks a handle up

// src: reasoned
struct Owner_1403e0000
{
    void FUN_1403e0000(const uint32_t* handle, bool flag);
    void FUN_1403df920(Reference_1403e0000* reference, bool flag);
};

// Processes the handle's reference when it is in a cell.
void Owner_1403e0000::FUN_1403e0000(const uint32_t* handle, bool flag)
{
    Reference_1403e0000* found = NULL;
    FUN_14000ab60(handle, &found);
    Reference_1403e0000* reference = found;
    if (reference)
    {
        if (reference->parentCell)
            FUN_1403df920(reference, flag);
        BSHandleRefObject* counted = &reference->handleRef;
        if (((_InterlockedExchangeAdd(&counted->refCount, -1) - 1) & 0x3FF) == 0)
        {
            counted->DeleteThis();
        }
    }
}
}   // namespace f4m_1403e0000
