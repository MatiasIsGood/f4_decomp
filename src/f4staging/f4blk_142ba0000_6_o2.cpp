// src/f4staging/f4blk_142ba0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142ba66f0
namespace f4m_142ba66f0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142ba66f0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142ba66f0

// @f4 0x142ba6750
namespace f4m_142ba6750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142ba6750()
{
}
}   // namespace f4m_142ba6750

// @f4 0x142ba6760
namespace f4m_142ba6760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142ba6760()
{
}
}   // namespace f4m_142ba6760

// @f4 0x142ba6770
namespace f4m_142ba6770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142ba6770()
{
}
}   // namespace f4m_142ba6770

// @f4 0x142ba6780
namespace f4m_142ba6780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142ba6780()
{
}
}   // namespace f4m_142ba6780

// @f4 0x142ba6790
namespace f4m_142ba6790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dc350;
void FUN_1402d1cf0(void *object);

void FUN_142ba6790() { FUN_1402d1cf0(&DAT_1459dc350); }
}   // namespace f4m_142ba6790
