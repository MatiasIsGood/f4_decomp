// src/f4staging/f4blk_142bf0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bf67c0
namespace f4m_142bf67c0 {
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
void DestroyNiPtrArray_142bf67c0() {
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
}   // namespace f4m_142bf67c0

// @f4 0x142bf6870
namespace f4m_142bf6870 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bf6870()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bf6870

// @f4 0x142bf68d0
namespace f4m_142bf68d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf68d0()
{
}
}   // namespace f4m_142bf68d0

// @f4 0x142bf68e0
namespace f4m_142bf68e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf68e0()
{
}
}   // namespace f4m_142bf68e0

// @f4 0x142bf6930
namespace f4m_142bf6930 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bf6930()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bf6930

// @f4 0x142bf69e0
namespace f4m_142bf69e0 {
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
void DestroyNiPtrArray_142bf69e0() {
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
}   // namespace f4m_142bf69e0

// @f4 0x142bf6a40
namespace f4m_142bf6a40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf6a40()
{
}
}   // namespace f4m_142bf6a40

// @f4 0x142bf6a50
namespace f4m_142bf6a50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf6a50()
{
}
}   // namespace f4m_142bf6a50

// @f4 0x142bf6a60
namespace f4m_142bf6a60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf6a60()
{
}
}   // namespace f4m_142bf6a60

// @f4 0x142bf6a70
namespace f4m_142bf6a70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf6a70()
{
}
}   // namespace f4m_142bf6a70

// @f4 0x142bf6a80
namespace f4m_142bf6a80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf6a80()
{
}
}   // namespace f4m_142bf6a80

// @f4 0x142bf6a90
namespace f4m_142bf6a90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf6a90()
{
}
}   // namespace f4m_142bf6a90

// @f4 0x142bf6aa0
namespace f4m_142bf6aa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf6aa0()
{
}
}   // namespace f4m_142bf6aa0

// @f4 0x142bf6ab0
namespace f4m_142bf6ab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf6ab0()
{
}
}   // namespace f4m_142bf6ab0

// @f4 0x142bf6ac0
namespace f4m_142bf6ac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14380ac50;
void FUN_1412c4220(void *object);

void FUN_142bf6ac0() { FUN_1412c4220(&DAT_14380ac50); }
}   // namespace f4m_142bf6ac0

// @f4 0x142bf6ad0
namespace f4m_142bf6ad0 {
extern void* DAT_14380ac78;
extern void* DAT_142d8da48[];
extern void* DAT_142c4df38[];
void FUN_140d3e590(void* apThis);

void FUN_142bf6ad0()
{
	DAT_14380ac78 = DAT_142d8da48;
	FUN_140d3e590(&DAT_14380ac78);
	DAT_14380ac78 = DAT_142c4df38;
}
}   // namespace f4m_142bf6ad0

// @f4 0x142bf6b10
namespace f4m_142bf6b10 {
struct ReferencedObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long references;
};

struct ReferenceSlot
{
    ReferencedObject* object;
    uint64_t handle;
};

const int32_t slotCount = 0x200000;
extern ReferenceSlot DAT_1438cd038[slotCount];

void FUN_142bf6b10()
{
    int32_t index = slotCount - 1;
    ReferenceSlot* slot = DAT_1438cd038 + slotCount;
    do
    {
        ReferencedObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->references) & 0x3ff) == 0)
            object->DeleteThis();
    } while (--index >= 0);
}
}   // namespace f4m_142bf6b10

// @f4 0x142bf6b70
namespace f4m_142bf6b70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf6b70()
{
}
}   // namespace f4m_142bf6b70

// @f4 0x142bf6b80
namespace f4m_142bf6b80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf6b80()
{
}
}   // namespace f4m_142bf6b80

// @f4 0x142bf6b90
namespace f4m_142bf6b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf6b90()
{
}
}   // namespace f4m_142bf6b90

// @f4 0x142bf6ba0
namespace f4m_142bf6ba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc750;
void FUN_141b41e60(void *object);

void FUN_142bf6ba0() { FUN_141b41e60(&DAT_145adc750); }
}   // namespace f4m_142bf6ba0

// @f4 0x142bf6bb0
namespace f4m_142bf6bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc730;
void FUN_141b41e60(void *object);

void FUN_142bf6bb0() { FUN_141b41e60(&DAT_145adc730); }
}   // namespace f4m_142bf6bb0

// @f4 0x142bf6bc0
namespace f4m_142bf6bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc748;
void FUN_141b41e60(void *object);

void FUN_142bf6bc0() { FUN_141b41e60(&DAT_145adc748); }
}   // namespace f4m_142bf6bc0

// @f4 0x142bf6bd0
namespace f4m_142bf6bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc740;
void FUN_141b41e60(void *object);

void FUN_142bf6bd0() { FUN_141b41e60(&DAT_145adc740); }
}   // namespace f4m_142bf6bd0

// @f4 0x142bf6be0
namespace f4m_142bf6be0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc738;
void FUN_141b41e60(void *object);

void FUN_142bf6be0() { FUN_141b41e60(&DAT_145adc738); }
}   // namespace f4m_142bf6be0

// @f4 0x142bf6bf0
namespace f4m_142bf6bf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf6bf0()
{
}
}   // namespace f4m_142bf6bf0

// @f4 0x142bf6c00
namespace f4m_142bf6c00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf6c00()
{
}
}   // namespace f4m_142bf6c00

// @f4 0x142bf6c10
namespace f4m_142bf6c10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc7b0;
void FUN_141b41e60(void *object);

void FUN_142bf6c10() { FUN_141b41e60(&DAT_145adc7b0); }
}   // namespace f4m_142bf6c10

// @f4 0x142bf6c20
namespace f4m_142bf6c20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc790;
void FUN_141b41e60(void *object);

void FUN_142bf6c20() { FUN_141b41e60(&DAT_145adc790); }
}   // namespace f4m_142bf6c20

// @f4 0x142bf6c30
namespace f4m_142bf6c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc7a8;
void FUN_141b41e60(void *object);

void FUN_142bf6c30() { FUN_141b41e60(&DAT_145adc7a8); }
}   // namespace f4m_142bf6c30

// @f4 0x142bf6c40
namespace f4m_142bf6c40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc7a0;
void FUN_141b41e60(void *object);

void FUN_142bf6c40() { FUN_141b41e60(&DAT_145adc7a0); }
}   // namespace f4m_142bf6c40

// @f4 0x142bf6c50
namespace f4m_142bf6c50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc798;
void FUN_141b41e60(void *object);

void FUN_142bf6c50() { FUN_141b41e60(&DAT_145adc798); }
}   // namespace f4m_142bf6c50

// @f4 0x142bf6c60
namespace f4m_142bf6c60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc800;
void FUN_141b41e60(void *object);

void FUN_142bf6c60() { FUN_141b41e60(&DAT_145adc800); }
}   // namespace f4m_142bf6c60

// @f4 0x142bf6c70
namespace f4m_142bf6c70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc7e0;
void FUN_141b41e60(void *object);

void FUN_142bf6c70() { FUN_141b41e60(&DAT_145adc7e0); }
}   // namespace f4m_142bf6c70

// @f4 0x142bf6c80
namespace f4m_142bf6c80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc7f8;
void FUN_141b41e60(void *object);

void FUN_142bf6c80() { FUN_141b41e60(&DAT_145adc7f8); }
}   // namespace f4m_142bf6c80

// @f4 0x142bf6c90
namespace f4m_142bf6c90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc7f0;
void FUN_141b41e60(void *object);

void FUN_142bf6c90() { FUN_141b41e60(&DAT_145adc7f0); }
}   // namespace f4m_142bf6c90

// @f4 0x142bf6ca0
namespace f4m_142bf6ca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc7e8;
void FUN_141b41e60(void *object);

void FUN_142bf6ca0() { FUN_141b41e60(&DAT_145adc7e8); }
}   // namespace f4m_142bf6ca0

// @f4 0x142bf6cb0
namespace f4m_142bf6cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc828;
void FUN_141b41e60(void *object);

void FUN_142bf6cb0() { FUN_141b41e60(&DAT_145adc828); }
}   // namespace f4m_142bf6cb0

// @f4 0x142bf6cc0
namespace f4m_142bf6cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc808;
void FUN_141b41e60(void *object);

void FUN_142bf6cc0() { FUN_141b41e60(&DAT_145adc808); }
}   // namespace f4m_142bf6cc0

// @f4 0x142bf6cd0
namespace f4m_142bf6cd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc820;
void FUN_141b41e60(void *object);

void FUN_142bf6cd0() { FUN_141b41e60(&DAT_145adc820); }
}   // namespace f4m_142bf6cd0

// @f4 0x142bf6ce0
namespace f4m_142bf6ce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc818;
void FUN_141b41e60(void *object);

void FUN_142bf6ce0() { FUN_141b41e60(&DAT_145adc818); }
}   // namespace f4m_142bf6ce0

// @f4 0x142bf6cf0
namespace f4m_142bf6cf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc810;
void FUN_141b41e60(void *object);

void FUN_142bf6cf0() { FUN_141b41e60(&DAT_145adc810); }
}   // namespace f4m_142bf6cf0

// @f4 0x142bf6d00
namespace f4m_142bf6d00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc850;
void FUN_141b41e60(void *object);

void FUN_142bf6d00() { FUN_141b41e60(&DAT_145adc850); }
}   // namespace f4m_142bf6d00

// @f4 0x142bf6d10
namespace f4m_142bf6d10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc830;
void FUN_141b41e60(void *object);

void FUN_142bf6d10() { FUN_141b41e60(&DAT_145adc830); }
}   // namespace f4m_142bf6d10

// @f4 0x142bf6d20
namespace f4m_142bf6d20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc848;
void FUN_141b41e60(void *object);

void FUN_142bf6d20() { FUN_141b41e60(&DAT_145adc848); }
}   // namespace f4m_142bf6d20

// @f4 0x142bf6d30
namespace f4m_142bf6d30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc840;
void FUN_141b41e60(void *object);

void FUN_142bf6d30() { FUN_141b41e60(&DAT_145adc840); }
}   // namespace f4m_142bf6d30

// @f4 0x142bf6d40
namespace f4m_142bf6d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc838;
void FUN_141b41e60(void *object);

void FUN_142bf6d40() { FUN_141b41e60(&DAT_145adc838); }
}   // namespace f4m_142bf6d40

// @f4 0x142bf6d50
namespace f4m_142bf6d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc878;
void FUN_141b41e60(void *object);

void FUN_142bf6d50() { FUN_141b41e60(&DAT_145adc878); }
}   // namespace f4m_142bf6d50

// @f4 0x142bf6d60
namespace f4m_142bf6d60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc858;
void FUN_141b41e60(void *object);

void FUN_142bf6d60() { FUN_141b41e60(&DAT_145adc858); }
}   // namespace f4m_142bf6d60

// @f4 0x142bf6d70
namespace f4m_142bf6d70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc870;
void FUN_141b41e60(void *object);

void FUN_142bf6d70() { FUN_141b41e60(&DAT_145adc870); }
}   // namespace f4m_142bf6d70

// @f4 0x142bf6d80
namespace f4m_142bf6d80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc868;
void FUN_141b41e60(void *object);

void FUN_142bf6d80() { FUN_141b41e60(&DAT_145adc868); }
}   // namespace f4m_142bf6d80

// @f4 0x142bf6d90
namespace f4m_142bf6d90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc860;
void FUN_141b41e60(void *object);

void FUN_142bf6d90() { FUN_141b41e60(&DAT_145adc860); }
}   // namespace f4m_142bf6d90

// @f4 0x142bf6da0
namespace f4m_142bf6da0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc8a0;
void FUN_141b41e60(void *object);

void FUN_142bf6da0() { FUN_141b41e60(&DAT_145adc8a0); }
}   // namespace f4m_142bf6da0

// @f4 0x142bf6db0
namespace f4m_142bf6db0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc880;
void FUN_141b41e60(void *object);

void FUN_142bf6db0() { FUN_141b41e60(&DAT_145adc880); }
}   // namespace f4m_142bf6db0

// @f4 0x142bf6dc0
namespace f4m_142bf6dc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc898;
void FUN_141b41e60(void *object);

void FUN_142bf6dc0() { FUN_141b41e60(&DAT_145adc898); }
}   // namespace f4m_142bf6dc0

// @f4 0x142bf6dd0
namespace f4m_142bf6dd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc890;
void FUN_141b41e60(void *object);

void FUN_142bf6dd0() { FUN_141b41e60(&DAT_145adc890); }
}   // namespace f4m_142bf6dd0

// @f4 0x142bf6de0
namespace f4m_142bf6de0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc888;
void FUN_141b41e60(void *object);

void FUN_142bf6de0() { FUN_141b41e60(&DAT_145adc888); }
}   // namespace f4m_142bf6de0

// @f4 0x142bf6e10
namespace f4m_142bf6e10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc8c8;
void FUN_141b41e60(void *object);

void FUN_142bf6e10() { FUN_141b41e60(&DAT_145adc8c8); }
}   // namespace f4m_142bf6e10

// @f4 0x142bf6e20
namespace f4m_142bf6e20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc8a8;
void FUN_141b41e60(void *object);

void FUN_142bf6e20() { FUN_141b41e60(&DAT_145adc8a8); }
}   // namespace f4m_142bf6e20

// @f4 0x142bf6e30
namespace f4m_142bf6e30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc8e0;
void FUN_141b41e60(void *object);

void FUN_142bf6e30() { FUN_141b41e60(&DAT_145adc8e0); }
}   // namespace f4m_142bf6e30

// @f4 0x142bf6e40
namespace f4m_142bf6e40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc8e8;
void FUN_141b41e60(void *object);

void FUN_142bf6e40() { FUN_141b41e60(&DAT_145adc8e8); }
}   // namespace f4m_142bf6e40

// @f4 0x142bf6e50
namespace f4m_142bf6e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc8c0;
void FUN_141b41e60(void *object);

void FUN_142bf6e50() { FUN_141b41e60(&DAT_145adc8c0); }
}   // namespace f4m_142bf6e50

// @f4 0x142bf6e60
namespace f4m_142bf6e60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc8b8;
void FUN_141b41e60(void *object);

void FUN_142bf6e60() { FUN_141b41e60(&DAT_145adc8b8); }
}   // namespace f4m_142bf6e60

// @f4 0x142bf6e70
namespace f4m_142bf6e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc8b0;
void FUN_141b41e60(void *object);

void FUN_142bf6e70() { FUN_141b41e60(&DAT_145adc8b0); }
}   // namespace f4m_142bf6e70

// @f4 0x142bf6e80
namespace f4m_142bf6e80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc8d8;
void FUN_141b41e60(void *object);

void FUN_142bf6e80() { FUN_141b41e60(&DAT_145adc8d8); }
}   // namespace f4m_142bf6e80

// @f4 0x142bf6e90
namespace f4m_142bf6e90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adca28;
void FUN_141b41e60(void *object);

void FUN_142bf6e90() { FUN_141b41e60(&DAT_145adca28); }
}   // namespace f4m_142bf6e90

// @f4 0x142bf6ea0
namespace f4m_142bf6ea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adca08;
void FUN_141b41e60(void *object);

void FUN_142bf6ea0() { FUN_141b41e60(&DAT_145adca08); }
}   // namespace f4m_142bf6ea0

// @f4 0x142bf6eb0
namespace f4m_142bf6eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adca20;
void FUN_141b41e60(void *object);

void FUN_142bf6eb0() { FUN_141b41e60(&DAT_145adca20); }
}   // namespace f4m_142bf6eb0

// @f4 0x142bf6ec0
namespace f4m_142bf6ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adca18;
void FUN_141b41e60(void *object);

void FUN_142bf6ec0() { FUN_141b41e60(&DAT_145adca18); }
}   // namespace f4m_142bf6ec0

// @f4 0x142bf6ed0
namespace f4m_142bf6ed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adca10;
void FUN_141b41e60(void *object);

void FUN_142bf6ed0() { FUN_141b41e60(&DAT_145adca10); }
}   // namespace f4m_142bf6ed0

// @f4 0x142bf6ee0
namespace f4m_142bf6ee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adca50;
void FUN_141b41e60(void *object);

void FUN_142bf6ee0() { FUN_141b41e60(&DAT_145adca50); }
}   // namespace f4m_142bf6ee0

// @f4 0x142bf6ef0
namespace f4m_142bf6ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adca30;
void FUN_141b41e60(void *object);

void FUN_142bf6ef0() { FUN_141b41e60(&DAT_145adca30); }
}   // namespace f4m_142bf6ef0

// @f4 0x142bf6f00
namespace f4m_142bf6f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adca48;
void FUN_141b41e60(void *object);

void FUN_142bf6f00() { FUN_141b41e60(&DAT_145adca48); }
}   // namespace f4m_142bf6f00

// @f4 0x142bf6f10
namespace f4m_142bf6f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adca40;
void FUN_141b41e60(void *object);

void FUN_142bf6f10() { FUN_141b41e60(&DAT_145adca40); }
}   // namespace f4m_142bf6f10

// @f4 0x142bf6f20
namespace f4m_142bf6f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adca38;
void FUN_141b41e60(void *object);

void FUN_142bf6f20() { FUN_141b41e60(&DAT_145adca38); }
}   // namespace f4m_142bf6f20

// @f4 0x142bf6f30
namespace f4m_142bf6f30 {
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
void DestroyNiPtrArray_142bf6f30() {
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
}   // namespace f4m_142bf6f30

// @f4 0x142bf6fc0
namespace f4m_142bf6fc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern int DAT_145adcac0;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145adcab0;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);
int FUN_141b22460(void*);

void FUN_142bf6fc0()
{
    Object* value7 = (Object*)DAT_145adcab0;
    if (DAT_145adcab0 != 0)
    {
        Object* value6 = (Object*)DAT_145adcab0;
        if (DAT_145adcac0 != 0)
        {
            void* value = DAT_145adcab0;
            int value2 = DAT_145adcac0;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value5;
            do
            {
                value5 = cur->m0;
                if (cur->m0 != 0 && FUN_141b22460(cur->m0) == 0)
                {
                    if (DAT_1438cce00 != 2)
                    {
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(DAT_1438cc980, value5, 0);
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        FUN_141b111f0(&DAT_145adcab0);
        DAT_145adcac0 = 0;
        value7 = value6;
    }
    FUN_141b10fc0(&DAT_145adcac0);
    FUN_141b11250(&DAT_145adcab0);
}
}   // namespace f4m_142bf6fc0
