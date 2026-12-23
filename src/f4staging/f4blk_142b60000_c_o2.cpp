// src/f4staging/f4blk_142b60000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142b6c080
namespace f4m_142b6c080 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c6c318;
extern void* DAT_1459d9c58;

void FUN_142b6c080()
{
    DAT_1459d9c58 = &DAT_142c6c318;
}
}   // namespace f4m_142b6c080

// @f4 0x142b6c090
namespace f4m_142b6c090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c090()
{
}
}   // namespace f4m_142b6c090

// @f4 0x142b6c0a0
namespace f4m_142b6c0a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c0a0()
{
}
}   // namespace f4m_142b6c0a0

// @f4 0x142b6c0b0
namespace f4m_142b6c0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c0b0()
{
}
}   // namespace f4m_142b6c0b0

// @f4 0x142b6c0f0
namespace f4m_142b6c0f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c0f0()
{
}
}   // namespace f4m_142b6c0f0

// @f4 0x142b6c100
namespace f4m_142b6c100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c100()
{
}
}   // namespace f4m_142b6c100

// @f4 0x142b6c110
namespace f4m_142b6c110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c110()
{
}
}   // namespace f4m_142b6c110

// @f4 0x142b6c120
namespace f4m_142b6c120 {
// A reference-counted object: vtable pointer at offset 0, count at offset 8.
struct RefCounted {
    virtual void addRef();
    virtual void releaseRef();
    long refCount;
};

// One entry in the global table: object pointer followed by its spin lock.
struct Slot {
    RefCounted* object;
    BSSpinLock lock;
};

// One-past-the-end marker of the 0x200000-entry table.
extern Slot DAT_1458cd038[];

// Releases every table reference by decrementing object counts and invoking the zero-count hook.
// src: reasoned name
void ReleaseAllTableRefs()
{
    int i = 0x1fffff;
    Slot* slot = DAT_1458cd038;
    do {
        RefCounted* obj = (--slot)->object;
        if (obj) {
            if ((_InterlockedDecrement(&obj->refCount) & 0x3ff) == 0)
                obj->releaseRef();
        }
    } while (--i >= 0);
}
}   // namespace f4m_142b6c120

// @f4 0x142b6c180
namespace f4m_142b6c180 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c180()
{
}
}   // namespace f4m_142b6c180

// @f4 0x142b6c190
namespace f4m_142b6c190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c190()
{
}
}   // namespace f4m_142b6c190

// @f4 0x142b6c1a0
namespace f4m_142b6c1a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c1a0()
{
}
}   // namespace f4m_142b6c1a0

// @f4 0x142b6c1b0
namespace f4m_142b6c1b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436f06c8;
void FUN_140173ae0(void *object);

void FUN_142b6c1b0() { FUN_140173ae0(&DAT_1436f06c8); }
}   // namespace f4m_142b6c1b0

// @f4 0x142b6c1c0
namespace f4m_142b6c1c0 {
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
void FUN_142b6c1c0()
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
}   // namespace f4m_142b6c1c0

// @f4 0x142b6c220
namespace f4m_142b6c220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c220()
{
}
}   // namespace f4m_142b6c220

// @f4 0x142b6c230
namespace f4m_142b6c230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c230()
{
}
}   // namespace f4m_142b6c230

// @f4 0x142b6c240
namespace f4m_142b6c240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c240()
{
}
}   // namespace f4m_142b6c240

// @f4 0x142b6c250
namespace f4m_142b6c250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c250()
{
}
}   // namespace f4m_142b6c250

// @f4 0x142b6c260
namespace f4m_142b6c260 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c260()
{
}
}   // namespace f4m_142b6c260

// @f4 0x142b6c270
namespace f4m_142b6c270 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c270()
{
}
}   // namespace f4m_142b6c270

// @f4 0x142b6c280
namespace f4m_142b6c280 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c280()
{
}
}   // namespace f4m_142b6c280

// @f4 0x142b6c290
namespace f4m_142b6c290 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c290()
{
}
}   // namespace f4m_142b6c290

// @f4 0x142b6c2a0
namespace f4m_142b6c2a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436f0758;
void FUN_140173ae0(void *object);

void FUN_142b6c2a0() { FUN_140173ae0(&DAT_1436f0758); }
}   // namespace f4m_142b6c2a0

// @f4 0x142b6c2f0
namespace f4m_142b6c2f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9d68;
void FUN_141b41e60(void *object);

void FUN_142b6c2f0() { FUN_141b41e60(&DAT_1459d9d68); }
}   // namespace f4m_142b6c2f0

// @f4 0x142b6c300
namespace f4m_142b6c300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9d48;
void FUN_141b41e60(void *object);

void FUN_142b6c300() { FUN_141b41e60(&DAT_1459d9d48); }
}   // namespace f4m_142b6c300

// @f4 0x142b6c310
namespace f4m_142b6c310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9db0;
void FUN_141b41e60(void *object);

void FUN_142b6c310() { FUN_141b41e60(&DAT_1459d9db0); }
}   // namespace f4m_142b6c310

// @f4 0x142b6c320
namespace f4m_142b6c320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9dc0;
void FUN_141b41e60(void *object);

void FUN_142b6c320() { FUN_141b41e60(&DAT_1459d9dc0); }
}   // namespace f4m_142b6c320

// @f4 0x142b6c330
namespace f4m_142b6c330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9d60;
void FUN_141b41e60(void *object);

void FUN_142b6c330() { FUN_141b41e60(&DAT_1459d9d60); }
}   // namespace f4m_142b6c330

// @f4 0x142b6c340
namespace f4m_142b6c340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9d58;
void FUN_141b41e60(void *object);

void FUN_142b6c340() { FUN_141b41e60(&DAT_1459d9d58); }
}   // namespace f4m_142b6c340

// @f4 0x142b6c350
namespace f4m_142b6c350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9d50;
void FUN_141b41e60(void *object);

void FUN_142b6c350() { FUN_141b41e60(&DAT_1459d9d50); }
}   // namespace f4m_142b6c350

// @f4 0x142b6c360
namespace f4m_142b6c360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9d70;
void FUN_141b41e60(void *object);

void FUN_142b6c360() { FUN_141b41e60(&DAT_1459d9d70); }
}   // namespace f4m_142b6c360

// @f4 0x142b6c370
namespace f4m_142b6c370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9de0;
void FUN_141b41e60(void *object);

void FUN_142b6c370() { FUN_141b41e60(&DAT_1459d9de0); }
}   // namespace f4m_142b6c370

// @f4 0x142b6c380
namespace f4m_142b6c380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9dd8;
void FUN_141b41e60(void *object);

void FUN_142b6c380() { FUN_141b41e60(&DAT_1459d9dd8); }
}   // namespace f4m_142b6c380

// @f4 0x142b6c3c0
namespace f4m_142b6c3c0 {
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
void DestroyNiPtrArray_142b6c3c0() {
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
}   // namespace f4m_142b6c3c0

// @f4 0x142b6c480
namespace f4m_142b6c480 {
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
void DestroyNiPtrArray_142b6c480() {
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
}   // namespace f4m_142b6c480

// @f4 0x142b6c4e0
namespace f4m_142b6c4e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c4e0()
{
}
}   // namespace f4m_142b6c4e0

// @f4 0x142b6c4f0
namespace f4m_142b6c4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c4f0()
{
}
}   // namespace f4m_142b6c4f0

// @f4 0x142b6c500
namespace f4m_142b6c500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c500()
{
}
}   // namespace f4m_142b6c500

// @f4 0x142b6c510
namespace f4m_142b6c510 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c510()
{
}
}   // namespace f4m_142b6c510

// @f4 0x142b6c520
namespace f4m_142b6c520 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c520()
{
}
}   // namespace f4m_142b6c520

// @f4 0x142b6c530
namespace f4m_142b6c530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9fb0;
void FUN_1400aa8e0(void *object);

void FUN_142b6c530() { FUN_1400aa8e0(&DAT_1459d9fb0); }
}   // namespace f4m_142b6c530

// @f4 0x142b6c540
namespace f4m_142b6c540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9f90;
void FUN_1400aa8e0(void *object);

void FUN_142b6c540() { FUN_1400aa8e0(&DAT_1459d9f90); }
}   // namespace f4m_142b6c540

// @f4 0x142b6c550
namespace f4m_142b6c550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9fa0;
void FUN_1400aa8e0(void *object);

void FUN_142b6c550() { FUN_1400aa8e0(&DAT_1459d9fa0); }
}   // namespace f4m_142b6c550

// @f4 0x142b6c560
namespace f4m_142b6c560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9fc0;
void FUN_1400aa8e0(void *object);

void FUN_142b6c560() { FUN_1400aa8e0(&DAT_1459d9fc0); }
}   // namespace f4m_142b6c560

// @f4 0x142b6c570
namespace f4m_142b6c570 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_1459d9f68;

void FUN_142b6c570()
{
    DeleteCriticalSection(&DAT_1459d9f68);
}
}   // namespace f4m_142b6c570

// @f4 0x142b6c5f0
namespace f4m_142b6c5f0 {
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
void FUN_142b6c5f0()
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
}   // namespace f4m_142b6c5f0

// @f4 0x142b6c650
namespace f4m_142b6c650 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c650()
{
}
}   // namespace f4m_142b6c650

// @f4 0x142b6c660
namespace f4m_142b6c660 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c660()
{
}
}   // namespace f4m_142b6c660

// @f4 0x142b6c670
namespace f4m_142b6c670 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c670()
{
}
}   // namespace f4m_142b6c670

// @f4 0x142b6c680
namespace f4m_142b6c680 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c680()
{
}
}   // namespace f4m_142b6c680

// @f4 0x142b6c690
namespace f4m_142b6c690 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c690()
{
}
}   // namespace f4m_142b6c690

// @f4 0x142b6c6a0
namespace f4m_142b6c6a0 {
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
void FUN_142b6c6a0()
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
}   // namespace f4m_142b6c6a0

// @f4 0x142b6c700
namespace f4m_142b6c700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c700()
{
}
}   // namespace f4m_142b6c700

// @f4 0x142b6c710
namespace f4m_142b6c710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c710()
{
}
}   // namespace f4m_142b6c710

// @f4 0x142b6c720
namespace f4m_142b6c720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c720()
{
}
}   // namespace f4m_142b6c720

// @f4 0x142b6c730
namespace f4m_142b6c730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c730()
{
}
}   // namespace f4m_142b6c730

// @f4 0x142b6c740
namespace f4m_142b6c740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c740()
{
}
}   // namespace f4m_142b6c740

// @f4 0x142b6c750
namespace f4m_142b6c750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c750()
{
}
}   // namespace f4m_142b6c750

// @f4 0x142b6c760
namespace f4m_142b6c760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c760()
{
}
}   // namespace f4m_142b6c760

// @f4 0x142b6c770
namespace f4m_142b6c770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c770()
{
}
}   // namespace f4m_142b6c770

// @f4 0x142b6c780
namespace f4m_142b6c780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436f0e58;
void FUN_140173ae0(void *object);

void FUN_142b6c780() { FUN_140173ae0(&DAT_1436f0e58); }
}   // namespace f4m_142b6c780

// @f4 0x142b6c790
namespace f4m_142b6c790 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_1459da0c0;
void FUN_140029990(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142b6c790()
{
    if (DAT_1459da0c0.heap.data) {
        FUN_140029990(&DAT_1459da0c0, 0, DAT_1459da0c0.base.size);
        DAT_1459da0c0.heap.Deallocate();
        DAT_1459da0c0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_1459da0c0.base);
    FUN_141b11250(&DAT_1459da0c0.heap);
}
}   // namespace f4m_142b6c790

// @f4 0x142b6c7f0
namespace f4m_142b6c7f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_1459da0d8;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
uint32_t FUN_141b22460(void*);

void FUN_142b6c7f0()
{
    void* value = DAT_1459da0d8;
    if (value != 0) {
        if (FUN_141b22460(value) == 0) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
    }
}
}   // namespace f4m_142b6c7f0

// @f4 0x142b6c850
namespace f4m_142b6c850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da0b8;
void FUN_141b41e60(void *object);

void FUN_142b6c850() { FUN_141b41e60(&DAT_1459da0b8); }
}   // namespace f4m_142b6c850

// @f4 0x142b6c860
namespace f4m_142b6c860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da098;
void FUN_141b41e60(void *object);

void FUN_142b6c860() { FUN_141b41e60(&DAT_1459da098); }
}   // namespace f4m_142b6c860

// @f4 0x142b6c870
namespace f4m_142b6c870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da0b0;
void FUN_141b41e60(void *object);

void FUN_142b6c870() { FUN_141b41e60(&DAT_1459da0b0); }
}   // namespace f4m_142b6c870

// @f4 0x142b6c880
namespace f4m_142b6c880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da0a8;
void FUN_141b41e60(void *object);

void FUN_142b6c880() { FUN_141b41e60(&DAT_1459da0a8); }
}   // namespace f4m_142b6c880

// @f4 0x142b6c890
namespace f4m_142b6c890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da0a0;
void FUN_141b41e60(void *object);

void FUN_142b6c890() { FUN_141b41e60(&DAT_1459da0a0); }
}   // namespace f4m_142b6c890

// @f4 0x142b6c8a0
namespace f4m_142b6c8a0 {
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
void FUN_142b6c8a0()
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
}   // namespace f4m_142b6c8a0

// @f4 0x142b6c900
namespace f4m_142b6c900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c900()
{
}
}   // namespace f4m_142b6c900

// @f4 0x142b6c910
namespace f4m_142b6c910 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c910()
{
}
}   // namespace f4m_142b6c910

// @f4 0x142b6c920
namespace f4m_142b6c920 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c920()
{
}
}   // namespace f4m_142b6c920

// @f4 0x142b6c930
namespace f4m_142b6c930 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c930()
{
}
}   // namespace f4m_142b6c930

// @f4 0x142b6c940
namespace f4m_142b6c940 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c940()
{
}
}   // namespace f4m_142b6c940

// @f4 0x142b6c950
namespace f4m_142b6c950 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c950()
{
}
}   // namespace f4m_142b6c950

// @f4 0x142b6c960
namespace f4m_142b6c960 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c960()
{
}
}   // namespace f4m_142b6c960

// @f4 0x142b6c970
namespace f4m_142b6c970 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c970()
{
}
}   // namespace f4m_142b6c970

// @f4 0x142b6c980
namespace f4m_142b6c980 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c980()
{
}
}   // namespace f4m_142b6c980

// @f4 0x142b6c990
namespace f4m_142b6c990 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c990()
{
}
}   // namespace f4m_142b6c990

// @f4 0x142b6c9a0
namespace f4m_142b6c9a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c9a0()
{
}
}   // namespace f4m_142b6c9a0

// @f4 0x142b6c9b0
namespace f4m_142b6c9b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c9b0()
{
}
}   // namespace f4m_142b6c9b0

// @f4 0x142b6c9c0
namespace f4m_142b6c9c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c9c0()
{
}
}   // namespace f4m_142b6c9c0

// @f4 0x142b6c9d0
namespace f4m_142b6c9d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c9d0()
{
}
}   // namespace f4m_142b6c9d0

// @f4 0x142b6c9e0
namespace f4m_142b6c9e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6c9e0()
{
}
}   // namespace f4m_142b6c9e0

// @f4 0x142b6c9f0
namespace f4m_142b6c9f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142b6c9f0() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142b6c9f0

// @f4 0x142b6ca00
namespace f4m_142b6ca00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da1c0;
void FUN_141b41e60(void *object);

void FUN_142b6ca00() { FUN_141b41e60(&DAT_1459da1c0); }
}   // namespace f4m_142b6ca00

// @f4 0x142b6ca10
namespace f4m_142b6ca10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438cd008;
void FUN_141b41e60(void *object);

void FUN_142b6ca10() { FUN_141b41e60(&DAT_1438cd008); }
}   // namespace f4m_142b6ca10

// @f4 0x142b6ca20
namespace f4m_142b6ca20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142b6ca20() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142b6ca20

// @f4 0x142b6ca30
namespace f4m_142b6ca30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142b6ca30() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142b6ca30

// @f4 0x142b6ca40
namespace f4m_142b6ca40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da1c8;
void FUN_141b41e60(void *object);

void FUN_142b6ca40() { FUN_141b41e60(&DAT_1459da1c8); }
}   // namespace f4m_142b6ca40

// @f4 0x142b6ca50
namespace f4m_142b6ca50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142b6ca50() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142b6ca50

// @f4 0x142b6ca60
namespace f4m_142b6ca60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142b6ca60() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142b6ca60

// @f4 0x142b6ca70
namespace f4m_142b6ca70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142b6ca70() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142b6ca70

// @f4 0x142b6ca80
namespace f4m_142b6ca80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142b6ca80() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142b6ca80

// @f4 0x142b6ca90
namespace f4m_142b6ca90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142b6ca90() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142b6ca90

// @f4 0x142b6caa0
namespace f4m_142b6caa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142b6caa0() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142b6caa0

// @f4 0x142b6cab0
namespace f4m_142b6cab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142b6cab0() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142b6cab0

// @f4 0x142b6cac0
namespace f4m_142b6cac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142b6cac0() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142b6cac0

// @f4 0x142b6cad0
namespace f4m_142b6cad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142b6cad0() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142b6cad0

// @f4 0x142b6caf0
namespace f4m_142b6caf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da1d8;
void FUN_141b41e60(void *object);

void FUN_142b6caf0() { FUN_141b41e60(&DAT_1459da1d8); }
}   // namespace f4m_142b6caf0

// @f4 0x142b6cb00
namespace f4m_142b6cb00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da188;
void FUN_141b41e60(void *object);

void FUN_142b6cb00() { FUN_141b41e60(&DAT_1459da188); }
}   // namespace f4m_142b6cb00

// @f4 0x142b6cb10
namespace f4m_142b6cb10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da168;
void FUN_141b41e60(void *object);

void FUN_142b6cb10() { FUN_141b41e60(&DAT_1459da168); }
}   // namespace f4m_142b6cb10

// @f4 0x142b6cb20
namespace f4m_142b6cb20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da268;
void FUN_141b41e60(void *object);

void FUN_142b6cb20() { FUN_141b41e60(&DAT_1459da268); }
}   // namespace f4m_142b6cb20

// @f4 0x142b6cb30
namespace f4m_142b6cb30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da180;
void FUN_141b41e60(void *object);

void FUN_142b6cb30() { FUN_141b41e60(&DAT_1459da180); }
}   // namespace f4m_142b6cb30

// @f4 0x142b6cb40
namespace f4m_142b6cb40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da178;
void FUN_141b41e60(void *object);

void FUN_142b6cb40() { FUN_141b41e60(&DAT_1459da178); }
}   // namespace f4m_142b6cb40

// @f4 0x142b6cb50
namespace f4m_142b6cb50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da170;
void FUN_141b41e60(void *object);

void FUN_142b6cb50() { FUN_141b41e60(&DAT_1459da170); }
}   // namespace f4m_142b6cb50

// @f4 0x142b6cb60
namespace f4m_142b6cb60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da190;
void FUN_141b41e60(void *object);

void FUN_142b6cb60() { FUN_141b41e60(&DAT_1459da190); }
}   // namespace f4m_142b6cb60

// @f4 0x142b6cb70
namespace f4m_142b6cb70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6cb70()
{
}
}   // namespace f4m_142b6cb70

// @f4 0x142b6cb80
namespace f4m_142b6cb80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6cb80()
{
}
}   // namespace f4m_142b6cb80

// @f4 0x142b6cb90
namespace f4m_142b6cb90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6cb90()
{
}
}   // namespace f4m_142b6cb90

// @f4 0x142b6cba0
namespace f4m_142b6cba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6cba0()
{
}
}   // namespace f4m_142b6cba0

// @f4 0x142b6cbb0
namespace f4m_142b6cbb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_1459da288;
extern void* DAT_1459da290;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142b6cbb0()
{
    void* value = DAT_1459da288;
    if (value != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
        DAT_1459da288 = 0;
    }
    DAT_1459da290 = 0;
}
}   // namespace f4m_142b6cbb0

// @f4 0x142b6cc20
namespace f4m_142b6cc20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6cc20()
{
}
}   // namespace f4m_142b6cc20

// @f4 0x142b6cc30
namespace f4m_142b6cc30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6cc30()
{
}
}   // namespace f4m_142b6cc30

// @f4 0x142b6cc40
namespace f4m_142b6cc40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6cc40()
{
}
}   // namespace f4m_142b6cc40

// @f4 0x142b6cc50
namespace f4m_142b6cc50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6cc50()
{
}
}   // namespace f4m_142b6cc50
