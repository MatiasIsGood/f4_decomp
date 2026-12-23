// src/f4staging/f4blk_142be0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142beb000
namespace f4m_142beb000 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad8770;

void FUN_142beb000()
{
    DAT_145ad8770 = &DAT_142d096b8;
}
}   // namespace f4m_142beb000

// @f4 0x142beb010
namespace f4m_142beb010 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad8778;

void FUN_142beb010()
{
    DAT_145ad8778 = &DAT_142d096b8;
}
}   // namespace f4m_142beb010

// @f4 0x142beb020
namespace f4m_142beb020 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad8768;

void FUN_142beb020()
{
    DAT_145ad8768 = &DAT_142d096b8;
}
}   // namespace f4m_142beb020

// @f4 0x142beb030
namespace f4m_142beb030 {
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
void DestroyNiPtrArray_142beb030() {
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
}   // namespace f4m_142beb030

// @f4 0x142beb090
namespace f4m_142beb090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb090()
{
}
}   // namespace f4m_142beb090

// @f4 0x142beb0a0
namespace f4m_142beb0a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb0a0()
{
}
}   // namespace f4m_142beb0a0

// @f4 0x142beb0b0
namespace f4m_142beb0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb0b0()
{
}
}   // namespace f4m_142beb0b0

// @f4 0x142beb0c0
namespace f4m_142beb0c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb0c0()
{
}
}   // namespace f4m_142beb0c0

// @f4 0x142beb0d0
namespace f4m_142beb0d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb0d0()
{
}
}   // namespace f4m_142beb0d0

// @f4 0x142beb0e0
namespace f4m_142beb0e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb0e0()
{
}
}   // namespace f4m_142beb0e0

// @f4 0x142beb2b0
namespace f4m_142beb2b0 {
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
void FUN_142beb2b0()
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
}   // namespace f4m_142beb2b0

// @f4 0x142beb310
namespace f4m_142beb310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb310()
{
}
}   // namespace f4m_142beb310

// @f4 0x142beb320
namespace f4m_142beb320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb320()
{
}
}   // namespace f4m_142beb320

// @f4 0x142beb330
namespace f4m_142beb330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb330()
{
}
}   // namespace f4m_142beb330

// @f4 0x142beb340
namespace f4m_142beb340 {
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
void DestroyNiPtrArray_142beb340() {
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
}   // namespace f4m_142beb340

// @f4 0x142beb3a0
namespace f4m_142beb3a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb3a0()
{
}
}   // namespace f4m_142beb3a0

// @f4 0x142beb3b0
namespace f4m_142beb3b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb3b0()
{
}
}   // namespace f4m_142beb3b0

// @f4 0x142beb3c0
namespace f4m_142beb3c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb3c0()
{
}
}   // namespace f4m_142beb3c0

// @f4 0x142beb3d0
namespace f4m_142beb3d0 {
// dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'  // src: PDB 1.10.155

// One past the end of the 2^21-entry handle table cleared here.  // src: PDB 1.10.155
extern unsigned char DAT_1458cd038[];

// Handle table object with the reference count and the release slot.  // src: PDB 1.10.155
struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: F4SE
    volatile long m_uiRefCount;  // src: PDB 1.10.155
};

struct HandleEntry  // src: PDB 1.10.155
{
    BSHandleRefObject* pObject;  // src: PDB 1.10.155
    unsigned __int64 uiUnused;
};

// Drops the table's reference to every live handle, newest entry first.
void FUN_142beb3d0()
{
    int index = 0x1FFFFF;
    HandleEntry* pEntry = reinterpret_cast<HandleEntry*>(DAT_1458cd038);
    do
    {
        --pEntry;
        BSHandleRefObject* pObject = pEntry->pObject;
        if (pObject != nullptr && (_InterlockedDecrement(&pObject->m_uiRefCount) & 0x3FF) == 0)
            pObject->DeleteThis();
    } while (--index >= 0);
}
}   // namespace f4m_142beb3d0

// @f4 0x142beb430
namespace f4m_142beb430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb430()
{
}
}   // namespace f4m_142beb430

// @f4 0x142beb440
namespace f4m_142beb440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb440()
{
}
}   // namespace f4m_142beb440

// @f4 0x142beb450
namespace f4m_142beb450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb450()
{
}
}   // namespace f4m_142beb450

// @f4 0x142beb480
namespace f4m_142beb480 {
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
void DestroyNiPtrArray_142beb480() {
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
}   // namespace f4m_142beb480

// @f4 0x142beb4e0
namespace f4m_142beb4e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb4e0()
{
}
}   // namespace f4m_142beb4e0

// @f4 0x142beb4f0
namespace f4m_142beb4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb4f0()
{
}
}   // namespace f4m_142beb4f0

// @f4 0x142beb500
namespace f4m_142beb500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb500()
{
}
}   // namespace f4m_142beb500

// @f4 0x142beb510
namespace f4m_142beb510 {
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
void FUN_142beb510()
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
}   // namespace f4m_142beb510

// @f4 0x142beb570
namespace f4m_142beb570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb570()
{
}
}   // namespace f4m_142beb570

// @f4 0x142beb580
namespace f4m_142beb580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb580()
{
}
}   // namespace f4m_142beb580

// @f4 0x142beb590
namespace f4m_142beb590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb590()
{
}
}   // namespace f4m_142beb590

// @f4 0x142beb5a0
namespace f4m_142beb5a0 {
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
void DestroyNiPtrArray_142beb5a0() {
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
}   // namespace f4m_142beb5a0

// @f4 0x142beb600
namespace f4m_142beb600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb600()
{
}
}   // namespace f4m_142beb600

// @f4 0x142beb610
namespace f4m_142beb610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb610()
{
}
}   // namespace f4m_142beb610

// @f4 0x142beb620
namespace f4m_142beb620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb620()
{
}
}   // namespace f4m_142beb620

// @f4 0x142beb630
namespace f4m_142beb630 {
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
void DestroyNiPtrArray_142beb630() {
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
}   // namespace f4m_142beb630

// @f4 0x142beb690
namespace f4m_142beb690 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb690()
{
}
}   // namespace f4m_142beb690

// @f4 0x142beb6a0
namespace f4m_142beb6a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb6a0()
{
}
}   // namespace f4m_142beb6a0

// @f4 0x142beb6b0
namespace f4m_142beb6b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb6b0()
{
}
}   // namespace f4m_142beb6b0

// @f4 0x142beb6c0
namespace f4m_142beb6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8a40;
void FUN_1410c9550(void *object);

void FUN_142beb6c0() { FUN_1410c9550(&DAT_145ad8a40); }
}   // namespace f4m_142beb6c0

// @f4 0x142beb6d0
namespace f4m_142beb6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8a80;
void FUN_141b41e60(void *object);

void FUN_142beb6d0() { FUN_141b41e60(&DAT_145ad8a80); }
}   // namespace f4m_142beb6d0

// @f4 0x142beb6e0
namespace f4m_142beb6e0 {
// Handle-referenced object: the low 10 bits of the count are the reference count; slot 1 deletes it.
class HandleObject
{
public:
    virtual ~HandleObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 0x08
};

// One slot of the global handle table: the object and its handle bookkeeping.
struct HandleEntry
{
    HandleObject* object;
    uint64_t bits;  // 0x08

    ~HandleEntry()
    {
        HandleObject* held = object;
        if (held && (_InterlockedDecrement(&held->handleRefCount) & 0x3ff) == 0)
            held->DeleteThis();
    }
};

extern HandleEntry DAT_1438cd038[0x200000];

// Exit-time destructor of the global handle table, last entry first.
void FUN_142beb6e0()
{
    int remaining = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; remaining >= 0; --remaining)
    {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace f4m_142beb6e0

// @f4 0x142beb740
namespace f4m_142beb740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb740()
{
}
}   // namespace f4m_142beb740

// @f4 0x142beb750
namespace f4m_142beb750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb750()
{
}
}   // namespace f4m_142beb750

// @f4 0x142beb760
namespace f4m_142beb760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb760()
{
}
}   // namespace f4m_142beb760

// @f4 0x142beb770
namespace f4m_142beb770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8ae0;
void FUN_141b41e60(void *object);

void FUN_142beb770() { FUN_141b41e60(&DAT_145ad8ae0); }
}   // namespace f4m_142beb770

// @f4 0x142beb780
namespace f4m_142beb780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8ad0;
void FUN_141b41e60(void *object);

void FUN_142beb780() { FUN_141b41e60(&DAT_145ad8ad0); }
}   // namespace f4m_142beb780

// @f4 0x142beb790
namespace f4m_142beb790 {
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
void DestroyNiPtrArray_142beb790() {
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
}   // namespace f4m_142beb790

// @f4 0x142beb7f0
namespace f4m_142beb7f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb7f0()
{
}
}   // namespace f4m_142beb7f0

// @f4 0x142beb800
namespace f4m_142beb800 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb800()
{
}
}   // namespace f4m_142beb800

// @f4 0x142beb810
namespace f4m_142beb810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb810()
{
}
}   // namespace f4m_142beb810

// @f4 0x142beb820
namespace f4m_142beb820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb820()
{
}
}   // namespace f4m_142beb820

// @f4 0x142beb830
namespace f4m_142beb830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8b18;
void FUN_141001390(void *object);

void FUN_142beb830() { FUN_141001390(&DAT_145ad8b18); }
}   // namespace f4m_142beb830

// @f4 0x142beb840
namespace f4m_142beb840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8b28;
void FUN_1410c9550(void *object);

void FUN_142beb840() { FUN_1410c9550(&DAT_145ad8b28); }
}   // namespace f4m_142beb840

// @f4 0x142beb850
namespace f4m_142beb850 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ad8bc8;
void FUN_14086eb80(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142beb850()
{
    if (DAT_145ad8bc8.heap.data) {
        FUN_14086eb80(&DAT_145ad8bc8, 0, DAT_145ad8bc8.base.size);
        DAT_145ad8bc8.heap.Deallocate();
        DAT_145ad8bc8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145ad8bc8.base);
    FUN_141b11250(&DAT_145ad8bc8.heap);
}
}   // namespace f4m_142beb850

// @f4 0x142beb8b0
namespace f4m_142beb8b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad8b40;

void FUN_142beb8b0()
{
    DAT_145ad8b40 = &DAT_142d096b8;
}
}   // namespace f4m_142beb8b0

// @f4 0x142beb8c0
namespace f4m_142beb8c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8c00;
void FUN_141b41e60(void *object);

void FUN_142beb8c0() { FUN_141b41e60(&DAT_145ad8c00); }
}   // namespace f4m_142beb8c0

// @f4 0x142beb8d0
namespace f4m_142beb8d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8bf0;
void FUN_141b41e60(void *object);

void FUN_142beb8d0() { FUN_141b41e60(&DAT_145ad8bf0); }
}   // namespace f4m_142beb8d0

// @f4 0x142beb8e0
namespace f4m_142beb8e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8ba8;
void FUN_141b41e60(void *object);

void FUN_142beb8e0() { FUN_141b41e60(&DAT_145ad8ba8); }
}   // namespace f4m_142beb8e0

// @f4 0x142beb8f0
namespace f4m_142beb8f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8b98;
void FUN_141b41e60(void *object);

void FUN_142beb8f0() { FUN_141b41e60(&DAT_145ad8b98); }
}   // namespace f4m_142beb8f0

// @f4 0x142beb900
namespace f4m_142beb900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8b78;
void FUN_141b41e60(void *object);

void FUN_142beb900() { FUN_141b41e60(&DAT_145ad8b78); }
}   // namespace f4m_142beb900

// @f4 0x142beb910
namespace f4m_142beb910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8b88;
void FUN_141b41e60(void *object);

void FUN_142beb910() { FUN_141b41e60(&DAT_145ad8b88); }
}   // namespace f4m_142beb910

// @f4 0x142beb920
namespace f4m_142beb920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8bb8;
void FUN_141b41e60(void *object);

void FUN_142beb920() { FUN_141b41e60(&DAT_145ad8bb8); }
}   // namespace f4m_142beb920

// @f4 0x142beb940
namespace f4m_142beb940 {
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
void DestroyNiPtrArray_142beb940() {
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
}   // namespace f4m_142beb940

// @f4 0x142beb9a0
namespace f4m_142beb9a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb9a0()
{
}
}   // namespace f4m_142beb9a0

// @f4 0x142beb9b0
namespace f4m_142beb9b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb9b0()
{
}
}   // namespace f4m_142beb9b0

// @f4 0x142beb9c0
namespace f4m_142beb9c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beb9c0()
{
}
}   // namespace f4m_142beb9c0

// @f4 0x142beb9d0
namespace f4m_142beb9d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8c50;
void FUN_1410c9550(void *object);

void FUN_142beb9d0() { FUN_1410c9550(&DAT_145ad8c50); }
}   // namespace f4m_142beb9d0

// @f4 0x142beb9e0
namespace f4m_142beb9e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8c38;
void FUN_1410c9550(void *object);

void FUN_142beb9e0() { FUN_1410c9550(&DAT_145ad8c38); }
}   // namespace f4m_142beb9e0

// @f4 0x142beb9f0
namespace f4m_142beb9f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8c30;
void FUN_141b41e60(void *object);

void FUN_142beb9f0() { FUN_141b41e60(&DAT_145ad8c30); }
}   // namespace f4m_142beb9f0

// @f4 0x142beba00
namespace f4m_142beba00 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ad8c98;
void FUN_14086eb80(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142beba00()
{
    if (DAT_145ad8c98.heap.data) {
        FUN_14086eb80(&DAT_145ad8c98, 0, DAT_145ad8c98.base.size);
        DAT_145ad8c98.heap.Deallocate();
        DAT_145ad8c98.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145ad8c98.base);
    FUN_141b11250(&DAT_145ad8c98.heap);
}
}   // namespace f4m_142beba00

// @f4 0x142beba60
namespace f4m_142beba60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8d40;
void FUN_141b41e60(void *object);

void FUN_142beba60() { FUN_141b41e60(&DAT_145ad8d40); }
}   // namespace f4m_142beba60

// @f4 0x142beba70
namespace f4m_142beba70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8d20;
void FUN_141b41e60(void *object);

void FUN_142beba70() { FUN_141b41e60(&DAT_145ad8d20); }
}   // namespace f4m_142beba70

// @f4 0x142beba80
namespace f4m_142beba80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8ce0;
void FUN_141b41e60(void *object);

void FUN_142beba80() { FUN_141b41e60(&DAT_145ad8ce0); }
}   // namespace f4m_142beba80

// @f4 0x142beba90
namespace f4m_142beba90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8cd0;
void FUN_141b41e60(void *object);

void FUN_142beba90() { FUN_141b41e60(&DAT_145ad8cd0); }
}   // namespace f4m_142beba90

// @f4 0x142bebaa0
namespace f4m_142bebaa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8cf0;
void FUN_141b41e60(void *object);

void FUN_142bebaa0() { FUN_141b41e60(&DAT_145ad8cf0); }
}   // namespace f4m_142bebaa0

// @f4 0x142bebab0
namespace f4m_142bebab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8d00;
void FUN_141b41e60(void *object);

void FUN_142bebab0() { FUN_141b41e60(&DAT_145ad8d00); }
}   // namespace f4m_142bebab0

// @f4 0x142bebac0
namespace f4m_142bebac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8d10;
void FUN_141b41e60(void *object);

void FUN_142bebac0() { FUN_141b41e60(&DAT_145ad8d10); }
}   // namespace f4m_142bebac0

// @f4 0x142bebad0
namespace f4m_142bebad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8d30;
void FUN_141b41e60(void *object);

void FUN_142bebad0() { FUN_141b41e60(&DAT_145ad8d30); }
}   // namespace f4m_142bebad0

// @f4 0x142bebae0
namespace f4m_142bebae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8cc0;
void FUN_141b41e60(void *object);

void FUN_142bebae0() { FUN_141b41e60(&DAT_145ad8cc0); }
}   // namespace f4m_142bebae0

// @f4 0x142bebb00
namespace f4m_142bebb00 {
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
void DestroyNiPtrArray_142bebb00() {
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
}   // namespace f4m_142bebb00

// @f4 0x142bebb60
namespace f4m_142bebb60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bebb60()
{
}
}   // namespace f4m_142bebb60

// @f4 0x142bebb70
namespace f4m_142bebb70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bebb70()
{
}
}   // namespace f4m_142bebb70

// @f4 0x142bebb80
namespace f4m_142bebb80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bebb80()
{
}
}   // namespace f4m_142bebb80

// @f4 0x142bebb90
namespace f4m_142bebb90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8d70;
void FUN_1410c9550(void *object);

void FUN_142bebb90() { FUN_1410c9550(&DAT_145ad8d70); }
}   // namespace f4m_142bebb90

// @f4 0x142bebba0
namespace f4m_142bebba0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142c69d00[];
extern unsigned char DAT_142c69d18[];
extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad8d88;
extern void* DAT_145ad8d90;
extern void* DAT_145ad8d98;
extern void* DAT_145ad8da0;
extern void* DAT_145ad8da8;
extern void* DAT_145ad8db0;

void* FUN_142bebba0()
{
    DAT_145ad8db0 = DAT_142d096b8;
    DAT_145ad8da8 = DAT_142d096b8;
    DAT_145ad8da0 = DAT_142d096b8;
    DAT_145ad8d98 = DAT_142d096b8;
    DAT_145ad8d90 = DAT_142c69d00;
    DAT_145ad8d88 = DAT_142c69d18;
    return DAT_142c69d18;
}
}   // namespace f4m_142bebba0

// @f4 0x142bebbe0
namespace f4m_142bebbe0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ad8e98;
void FUN_14086eb80(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bebbe0()
{
    if (DAT_145ad8e98.heap.data) {
        FUN_14086eb80(&DAT_145ad8e98, 0, DAT_145ad8e98.base.size);
        DAT_145ad8e98.heap.Deallocate();
        DAT_145ad8e98.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145ad8e98.base);
    FUN_141b11250(&DAT_145ad8e98.heap);
}
}   // namespace f4m_142bebbe0

// @f4 0x142bebc40
namespace f4m_142bebc40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8ec0;
void FUN_141b41e60(void *object);

void FUN_142bebc40() { FUN_141b41e60(&DAT_145ad8ec0); }
}   // namespace f4m_142bebc40

// @f4 0x142bebc50
namespace f4m_142bebc50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8e38;
void FUN_141b41e60(void *object);

void FUN_142bebc50() { FUN_141b41e60(&DAT_145ad8e38); }
}   // namespace f4m_142bebc50

// @f4 0x142bebc60
namespace f4m_142bebc60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8e28;
void FUN_141b41e60(void *object);

void FUN_142bebc60() { FUN_141b41e60(&DAT_145ad8e28); }
}   // namespace f4m_142bebc60

// @f4 0x142bebc70
namespace f4m_142bebc70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8e18;
void FUN_141b41e60(void *object);

void FUN_142bebc70() { FUN_141b41e60(&DAT_145ad8e18); }
}   // namespace f4m_142bebc70

// @f4 0x142bebc80
namespace f4m_142bebc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8e78;
void FUN_141b41e60(void *object);

void FUN_142bebc80() { FUN_141b41e60(&DAT_145ad8e78); }
}   // namespace f4m_142bebc80

// @f4 0x142bebc90
namespace f4m_142bebc90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8e68;
void FUN_141b41e60(void *object);

void FUN_142bebc90() { FUN_141b41e60(&DAT_145ad8e68); }
}   // namespace f4m_142bebc90

// @f4 0x142bebca0
namespace f4m_142bebca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8e58;
void FUN_141b41e60(void *object);

void FUN_142bebca0() { FUN_141b41e60(&DAT_145ad8e58); }
}   // namespace f4m_142bebca0

// @f4 0x142bebcb0
namespace f4m_142bebcb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8e48;
void FUN_141b41e60(void *object);

void FUN_142bebcb0() { FUN_141b41e60(&DAT_145ad8e48); }
}   // namespace f4m_142bebcb0

// @f4 0x142bebcc0
namespace f4m_142bebcc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8e88;
void FUN_141b41e60(void *object);

void FUN_142bebcc0() { FUN_141b41e60(&DAT_145ad8e88); }
}   // namespace f4m_142bebcc0

// @f4 0x142bebce0
namespace f4m_142bebce0 {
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
void FUN_142bebce0()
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
}   // namespace f4m_142bebce0

// @f4 0x142bebd40
namespace f4m_142bebd40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bebd40()
{
}
}   // namespace f4m_142bebd40

// @f4 0x142bebd50
namespace f4m_142bebd50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bebd50()
{
}
}   // namespace f4m_142bebd50

// @f4 0x142bebd60
namespace f4m_142bebd60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bebd60()
{
}
}   // namespace f4m_142bebd60

// @f4 0x142bebd70
namespace f4m_142bebd70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8ef0;
void FUN_1410c9550(void *object);

void FUN_142bebd70() { FUN_1410c9550(&DAT_145ad8ef0); }
}   // namespace f4m_142bebd70

// @f4 0x142bebd80
namespace f4m_142bebd80 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ad8f90;
void FUN_14086eb80(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bebd80()
{
    if (DAT_145ad8f90.heap.data) {
        FUN_14086eb80(&DAT_145ad8f90, 0, DAT_145ad8f90.base.size);
        DAT_145ad8f90.heap.Deallocate();
        DAT_145ad8f90.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145ad8f90.base);
    FUN_141b11250(&DAT_145ad8f90.heap);
}
}   // namespace f4m_142bebd80

// @f4 0x142bebde0
namespace f4m_142bebde0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f80;
void FUN_141b41e60(void *object);

void FUN_142bebde0() { FUN_141b41e60(&DAT_145ad8f80); }
}   // namespace f4m_142bebde0

// @f4 0x142bebdf0
namespace f4m_142bebdf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f40;
void FUN_141b41e60(void *object);

void FUN_142bebdf0() { FUN_141b41e60(&DAT_145ad8f40); }
}   // namespace f4m_142bebdf0

// @f4 0x142bebe00
namespace f4m_142bebe00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f50;
void FUN_141b41e60(void *object);

void FUN_142bebe00() { FUN_141b41e60(&DAT_145ad8f50); }
}   // namespace f4m_142bebe00

// @f4 0x142bebe10
namespace f4m_142bebe10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f30;
void FUN_141b41e60(void *object);

void FUN_142bebe10() { FUN_141b41e60(&DAT_145ad8f30); }
}   // namespace f4m_142bebe10

// @f4 0x142bebe20
namespace f4m_142bebe20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f60;
void FUN_141b41e60(void *object);

void FUN_142bebe20() { FUN_141b41e60(&DAT_145ad8f60); }
}   // namespace f4m_142bebe20

// @f4 0x142bebe30
namespace f4m_142bebe30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f70;
void FUN_141b41e60(void *object);

void FUN_142bebe30() { FUN_141b41e60(&DAT_145ad8f70); }
}   // namespace f4m_142bebe30

// @f4 0x142bebe50
namespace f4m_142bebe50 {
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
void DestroyNiPtrArray_142bebe50() {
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
}   // namespace f4m_142bebe50

// @f4 0x142bebeb0
namespace f4m_142bebeb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bebeb0()
{
}
}   // namespace f4m_142bebeb0

// @f4 0x142bebec0
namespace f4m_142bebec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bebec0()
{
}
}   // namespace f4m_142bebec0

// @f4 0x142bebed0
namespace f4m_142bebed0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bebed0()
{
}
}   // namespace f4m_142bebed0

// @f4 0x142bebee0
namespace f4m_142bebee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8fe8;
void FUN_1410c9550(void *object);

void FUN_142bebee0() { FUN_1410c9550(&DAT_145ad8fe8); }
}   // namespace f4m_142bebee0

// @f4 0x142bebef0
namespace f4m_142bebef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9070;
void FUN_141b41e60(void *object);

void FUN_142bebef0() { FUN_141b41e60(&DAT_145ad9070); }
}   // namespace f4m_142bebef0

// @f4 0x142bebf00
namespace f4m_142bebf00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9030;
void FUN_141b41e60(void *object);

void FUN_142bebf00() { FUN_141b41e60(&DAT_145ad9030); }
}   // namespace f4m_142bebf00

// @f4 0x142bebf10
namespace f4m_142bebf10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9050;
void FUN_141b41e60(void *object);

void FUN_142bebf10() { FUN_141b41e60(&DAT_145ad9050); }
}   // namespace f4m_142bebf10

// @f4 0x142bebf20
namespace f4m_142bebf20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9040;
void FUN_141b41e60(void *object);

void FUN_142bebf20() { FUN_141b41e60(&DAT_145ad9040); }
}   // namespace f4m_142bebf20

// @f4 0x142bebf30
namespace f4m_142bebf30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9060;
void FUN_141b41e60(void *object);

void FUN_142bebf30() { FUN_141b41e60(&DAT_145ad9060); }
}   // namespace f4m_142bebf30

// @f4 0x142bebf60
namespace f4m_142bebf60 {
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
void FUN_142bebf60()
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
}   // namespace f4m_142bebf60

// @f4 0x142bebfc0
namespace f4m_142bebfc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bebfc0()
{
}
}   // namespace f4m_142bebfc0

// @f4 0x142bebfd0
namespace f4m_142bebfd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bebfd0()
{
}
}   // namespace f4m_142bebfd0

// @f4 0x142bebfe0
namespace f4m_142bebfe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bebfe0()
{
}
}   // namespace f4m_142bebfe0

// @f4 0x142bebff0
namespace f4m_142bebff0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bebff0()
{
}
}   // namespace f4m_142bebff0
