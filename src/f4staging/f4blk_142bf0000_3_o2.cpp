// src/f4staging/f4blk_142bf0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bf3310
namespace f4m_142bf3310 {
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
void DestroyNiPtrArray_142bf3310() {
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
}   // namespace f4m_142bf3310

// @f4 0x142bf3370
namespace f4m_142bf3370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf3370()
{
}
}   // namespace f4m_142bf3370

// @f4 0x142bf3380
namespace f4m_142bf3380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf3380()
{
}
}   // namespace f4m_142bf3380

// @f4 0x142bf3390
namespace f4m_142bf3390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf3390()
{
}
}   // namespace f4m_142bf3390

// @f4 0x142bf33a0
namespace f4m_142bf33a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf33a0()
{
}
}   // namespace f4m_142bf33a0

// @f4 0x142bf33b0
namespace f4m_142bf33b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf33b0()
{
}
}   // namespace f4m_142bf33b0

// @f4 0x142bf33c0
namespace f4m_142bf33c0 {
struct RefObject_142bf33c0
{
    virtual ~RefObject_142bf33c0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bf33c0* DAT_145adbe38;

void FUN_142bf33c0()
{
    RefObject_142bf33c0* object = DAT_145adbe38;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bf33c0

// @f4 0x142bf33e0
namespace f4m_142bf33e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbe40;
void FUN_141b41e60(void *object);

void FUN_142bf33e0() { FUN_141b41e60(&DAT_145adbe40); }
}   // namespace f4m_142bf33e0

// @f4 0x142bf33f0
namespace f4m_142bf33f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbe90;
void FUN_141b41e60(void *object);

void FUN_142bf33f0() { FUN_141b41e60(&DAT_145adbe90); }
}   // namespace f4m_142bf33f0

// @f4 0x142bf3fc0
namespace f4m_142bf3fc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbe50;
void FUN_141b427e0(void *object);

void FUN_142bf3fc0() { FUN_141b427e0(&DAT_145adbe50); }
}   // namespace f4m_142bf3fc0

// @f4 0x142bf3fd0
namespace f4m_142bf3fd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbe48;
void FUN_141b427e0(void *object);

void FUN_142bf3fd0() { FUN_141b427e0(&DAT_145adbe48); }
}   // namespace f4m_142bf3fd0

// @f4 0x142bf3fe0
namespace f4m_142bf3fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbe58;
void FUN_141b427e0(void *object);

void FUN_142bf3fe0() { FUN_141b427e0(&DAT_145adbe58); }
}   // namespace f4m_142bf3fe0

// @f4 0x142bf3ff0
namespace f4m_142bf3ff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbe60;
void FUN_141b427e0(void *object);

void FUN_142bf3ff0() { FUN_141b427e0(&DAT_145adbe60); }
}   // namespace f4m_142bf3ff0
