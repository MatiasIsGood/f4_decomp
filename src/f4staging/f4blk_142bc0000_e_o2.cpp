// src/f4staging/f4blk_142bc0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bce0f0
namespace f4m_142bce0f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a67b40;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bce0f0()
{
    void* rbx = DAT_145a67b40;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145a67b40 = 0;
    }
}
}   // namespace f4m_142bce0f0

// @f4 0x142bce150
namespace f4m_142bce150 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a67b70;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bce150()
{
    void* rbx = DAT_145a67b70;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145a67b70 = 0;
    }
}
}   // namespace f4m_142bce150

// @f4 0x142bce1b0
namespace f4m_142bce1b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a67b30;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bce1b0()
{
    void* rbx = DAT_145a67b30;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145a67b30 = 0;
    }
}
}   // namespace f4m_142bce1b0

// @f4 0x142bce210
namespace f4m_142bce210 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a67b60;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bce210()
{
    void* rbx = DAT_145a67b60;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145a67b60 = 0;
    }
}
}   // namespace f4m_142bce210

// @f4 0x142bce270
namespace f4m_142bce270 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a67b50;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bce270()
{
    void* rbx = DAT_145a67b50;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145a67b50 = 0;
    }
}
}   // namespace f4m_142bce270

// @f4 0x142bce350
namespace f4m_142bce350 {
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
void FUN_142bce350()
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
}   // namespace f4m_142bce350

// @f4 0x142bce3e0
namespace f4m_142bce3e0 {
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
void FUN_142bce3e0()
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
}   // namespace f4m_142bce3e0

// @f4 0x142bce440
namespace f4m_142bce440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce440()
{
}
}   // namespace f4m_142bce440

// @f4 0x142bce450
namespace f4m_142bce450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce450()
{
}
}   // namespace f4m_142bce450

// @f4 0x142bce460
namespace f4m_142bce460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce460()
{
}
}   // namespace f4m_142bce460

// @f4 0x142bce470
namespace f4m_142bce470 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce470()
{
}
}   // namespace f4m_142bce470

// @f4 0x142bce480
namespace f4m_142bce480 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce480()
{
}
}   // namespace f4m_142bce480

// @f4 0x142bce490
namespace f4m_142bce490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67df0;
void FUN_141b41e60(void *object);

void FUN_142bce490() { FUN_141b41e60(&DAT_145a67df0); }
}   // namespace f4m_142bce490

// @f4 0x142bce4a0
namespace f4m_142bce4a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67dc8;
void FUN_141b41e60(void *object);

void FUN_142bce4a0() { FUN_141b41e60(&DAT_145a67dc8); }
}   // namespace f4m_142bce4a0

// @f4 0x142bce530
namespace f4m_142bce530 {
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
void DestroyNiPtrArray_142bce530() {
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
}   // namespace f4m_142bce530

// @f4 0x142bce590
namespace f4m_142bce590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce590()
{
}
}   // namespace f4m_142bce590

// @f4 0x142bce5a0
namespace f4m_142bce5a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce5a0()
{
}
}   // namespace f4m_142bce5a0

// @f4 0x142bce5b0
namespace f4m_142bce5b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce5b0()
{
}
}   // namespace f4m_142bce5b0

// @f4 0x142bce5c0
namespace f4m_142bce5c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce5c0()
{
}
}   // namespace f4m_142bce5c0

// @f4 0x142bce5d0
namespace f4m_142bce5d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce5d0()
{
}
}   // namespace f4m_142bce5d0

// @f4 0x142bce5e0
namespace f4m_142bce5e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce5e0()
{
}
}   // namespace f4m_142bce5e0

// @f4 0x142bce5f0
namespace f4m_142bce5f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67e28;
void FUN_141b427e0(void *object);

void FUN_142bce5f0() { FUN_141b427e0(&DAT_145a67e28); }
}   // namespace f4m_142bce5f0

// @f4 0x142bce600
namespace f4m_142bce600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67e20;
void FUN_141b41e60(void *object);

void FUN_142bce600() { FUN_141b41e60(&DAT_145a67e20); }
}   // namespace f4m_142bce600

// @f4 0x142bce610
namespace f4m_142bce610 {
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
void DestroyNiPtrArray_142bce610() {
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
}   // namespace f4m_142bce610

// @f4 0x142bce670
namespace f4m_142bce670 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce670()
{
}
}   // namespace f4m_142bce670

// @f4 0x142bce680
namespace f4m_142bce680 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce680()
{
}
}   // namespace f4m_142bce680

// @f4 0x142bce690
namespace f4m_142bce690 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce690()
{
}
}   // namespace f4m_142bce690

// @f4 0x142bce6a0
namespace f4m_142bce6a0 {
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
void FUN_142bce6a0()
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
}   // namespace f4m_142bce6a0

// @f4 0x142bce700
namespace f4m_142bce700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce700()
{
}
}   // namespace f4m_142bce700

// @f4 0x142bce710
namespace f4m_142bce710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce710()
{
}
}   // namespace f4m_142bce710

// @f4 0x142bce720
namespace f4m_142bce720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce720()
{
}
}   // namespace f4m_142bce720

// @f4 0x142bce730
namespace f4m_142bce730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce730()
{
}
}   // namespace f4m_142bce730

// @f4 0x142bce740
namespace f4m_142bce740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce740()
{
}
}   // namespace f4m_142bce740

// @f4 0x142bce750
namespace f4m_142bce750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bce750()
{
}
}   // namespace f4m_142bce750

// @f4 0x142bce760
namespace f4m_142bce760 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140b8bd30(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145a67f78;
extern ElementArray DAT_145a67f60;
extern ElementArray DAT_145a67f48;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140b8bd30(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142bce760() {
    DestroyArray(&DAT_145a67f78);
    DestroyArray(&DAT_145a67f60);
    DestroyArray(&DAT_145a67f48);
}
}   // namespace f4m_142bce760

// @f4 0x142bce850
namespace f4m_142bce850 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140b8bd40(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145a68038;
extern ElementArray DAT_145a68020;
extern ElementArray DAT_145a68008;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140b8bd40(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142bce850() {
    DestroyArray(&DAT_145a68038);
    DestroyArray(&DAT_145a68020);
    DestroyArray(&DAT_145a68008);
}
}   // namespace f4m_142bce850

// @f4 0x142bce940
namespace f4m_142bce940 {
struct EntryBuffer
{
    void* entries;
    uint32_t capacity;
};

extern EntryBuffer DAT_145a67fd8;
extern EntryBuffer DAT_145a67fc0;
extern EntryBuffer DAT_145a67fa8;
extern uint32_t DAT_145a67fe8;
extern uint32_t DAT_145a67fd0;
extern uint32_t DAT_145a67fb8;

void FUN_140b8bd50(EntryBuffer* buffer, uint32_t first, uint32_t count);
void FUN_141b111f0(EntryBuffer* buffer);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(EntryBuffer* buffer);

__forceinline void DestroyEntryBuffer(EntryBuffer& buffer, uint32_t& count)
{
    if (buffer.entries)
    {
        FUN_140b8bd50(&buffer, 0, count);
        FUN_141b111f0(&buffer);
        count = 0;
    }
    FUN_141b10fc0(&count);
    return FUN_141b11250(&buffer);
}

void FUN_142bce940()
{
    DestroyEntryBuffer(DAT_145a67fd8, DAT_145a67fe8);
    DestroyEntryBuffer(DAT_145a67fc0, DAT_145a67fd0);
    return DestroyEntryBuffer(DAT_145a67fa8, DAT_145a67fb8);
}
}   // namespace f4m_142bce940

// @f4 0x142bcecb0
namespace f4m_142bcecb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68060;
void FUN_141b41e60(void *object);

void FUN_142bcecb0() { FUN_141b41e60(&DAT_145a68060); }
}   // namespace f4m_142bcecb0

// @f4 0x142bced00
namespace f4m_142bced00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68070;
void FUN_141b41e60(void *object);

void FUN_142bced00() { FUN_141b41e60(&DAT_145a68070); }
}   // namespace f4m_142bced00

// @f4 0x142bced10
namespace f4m_142bced10 {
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

void FUN_142bced10()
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
}   // namespace f4m_142bced10

// @f4 0x142bced70
namespace f4m_142bced70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bced70()
{
}
}   // namespace f4m_142bced70

// @f4 0x142bced80
namespace f4m_142bced80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bced80()
{
}
}   // namespace f4m_142bced80

// @f4 0x142bced90
namespace f4m_142bced90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bced90()
{
}
}   // namespace f4m_142bced90

// @f4 0x142bceda0
namespace f4m_142bceda0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bceda0()
{
}
}   // namespace f4m_142bceda0

// @f4 0x142bcedb0
namespace f4m_142bcedb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcedb0()
{
}
}   // namespace f4m_142bcedb0

// @f4 0x142bcedc0
namespace f4m_142bcedc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcedc0()
{
}
}   // namespace f4m_142bcedc0

// @f4 0x142bcedd0
namespace f4m_142bcedd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68230;
void FUN_141b427e0(void *object);

void FUN_142bcedd0() { FUN_141b427e0(&DAT_145a68230); }
}   // namespace f4m_142bcedd0

// @f4 0x142bcede0
namespace f4m_142bcede0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68228;
void FUN_141b427e0(void *object);

void FUN_142bcede0() { FUN_141b427e0(&DAT_145a68228); }
}   // namespace f4m_142bcede0

// @f4 0x142bcedf0
namespace f4m_142bcedf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68210;
void FUN_141b427e0(void *object);

void FUN_142bcedf0() { FUN_141b427e0(&DAT_145a68210); }
}   // namespace f4m_142bcedf0

// @f4 0x142bcee00
namespace f4m_142bcee00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a681d8;
void FUN_141b427e0(void *object);

void FUN_142bcee00() { FUN_141b427e0(&DAT_145a681d8); }
}   // namespace f4m_142bcee00

// @f4 0x142bcee10
namespace f4m_142bcee10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a681d0;
void FUN_141b427e0(void *object);

void FUN_142bcee10() { FUN_141b427e0(&DAT_145a681d0); }
}   // namespace f4m_142bcee10

// @f4 0x142bcee20
namespace f4m_142bcee20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68158;
void FUN_141b427e0(void *object);

void FUN_142bcee20() { FUN_141b427e0(&DAT_145a68158); }
}   // namespace f4m_142bcee20

// @f4 0x142bcee30
namespace f4m_142bcee30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68100;
void FUN_141b427e0(void *object);

void FUN_142bcee30() { FUN_141b427e0(&DAT_145a68100); }
}   // namespace f4m_142bcee30

// @f4 0x142bcee40
namespace f4m_142bcee40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68148;
void FUN_141b427e0(void *object);

void FUN_142bcee40() { FUN_141b427e0(&DAT_145a68148); }
}   // namespace f4m_142bcee40

// @f4 0x142bcee50
namespace f4m_142bcee50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68128;
void FUN_141b427e0(void *object);

void FUN_142bcee50() { FUN_141b427e0(&DAT_145a68128); }
}   // namespace f4m_142bcee50

// @f4 0x142bcee60
namespace f4m_142bcee60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68120;
void FUN_141b427e0(void *object);

void FUN_142bcee60() { FUN_141b427e0(&DAT_145a68120); }
}   // namespace f4m_142bcee60

// @f4 0x142bcee70
namespace f4m_142bcee70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68130;
void FUN_141b427e0(void *object);

void FUN_142bcee70() { FUN_141b427e0(&DAT_145a68130); }
}   // namespace f4m_142bcee70

// @f4 0x142bcee80
namespace f4m_142bcee80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68108;
void FUN_141b427e0(void *object);

void FUN_142bcee80() { FUN_141b427e0(&DAT_145a68108); }
}   // namespace f4m_142bcee80

// @f4 0x142bcee90
namespace f4m_142bcee90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68208;
void FUN_141b427e0(void *object);

void FUN_142bcee90() { FUN_141b427e0(&DAT_145a68208); }
}   // namespace f4m_142bcee90

// @f4 0x142bceea0
namespace f4m_142bceea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68200;
void FUN_141b427e0(void *object);

void FUN_142bceea0() { FUN_141b427e0(&DAT_145a68200); }
}   // namespace f4m_142bceea0

// @f4 0x142bceeb0
namespace f4m_142bceeb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68110;
void FUN_141b427e0(void *object);

void FUN_142bceeb0() { FUN_141b427e0(&DAT_145a68110); }
}   // namespace f4m_142bceeb0

// @f4 0x142bceec0
namespace f4m_142bceec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68150;
void FUN_141b427e0(void *object);

void FUN_142bceec0() { FUN_141b427e0(&DAT_145a68150); }
}   // namespace f4m_142bceec0

// @f4 0x142bceed0
namespace f4m_142bceed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a680f0;
void FUN_141b427e0(void *object);

void FUN_142bceed0() { FUN_141b427e0(&DAT_145a680f0); }
}   // namespace f4m_142bceed0

// @f4 0x142bceee0
namespace f4m_142bceee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a681e8;
void FUN_141b427e0(void *object);

void FUN_142bceee0() { FUN_141b427e0(&DAT_145a681e8); }
}   // namespace f4m_142bceee0

// @f4 0x142bceef0
namespace f4m_142bceef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a681e0;
void FUN_141b427e0(void *object);

void FUN_142bceef0() { FUN_141b427e0(&DAT_145a681e0); }
}   // namespace f4m_142bceef0

// @f4 0x142bcef00
namespace f4m_142bcef00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a681c8;
void FUN_141b427e0(void *object);

void FUN_142bcef00() { FUN_141b427e0(&DAT_145a681c8); }
}   // namespace f4m_142bcef00

// @f4 0x142bcef10
namespace f4m_142bcef10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a680d0;
void FUN_141b427e0(void *object);

void FUN_142bcef10() { FUN_141b427e0(&DAT_145a680d0); }
}   // namespace f4m_142bcef10

// @f4 0x142bcef20
namespace f4m_142bcef20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a680d8;
void FUN_141b427e0(void *object);

void FUN_142bcef20() { FUN_141b427e0(&DAT_145a680d8); }
}   // namespace f4m_142bcef20

// @f4 0x142bcef30
namespace f4m_142bcef30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a680c8;
void FUN_141b427e0(void *object);

void FUN_142bcef30() { FUN_141b427e0(&DAT_145a680c8); }
}   // namespace f4m_142bcef30

// @f4 0x142bcef40
namespace f4m_142bcef40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68218;
void FUN_141b427e0(void *object);

void FUN_142bcef40() { FUN_141b427e0(&DAT_145a68218); }
}   // namespace f4m_142bcef40

// @f4 0x142bcef50
namespace f4m_142bcef50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68170;
void FUN_141b427e0(void *object);

void FUN_142bcef50() { FUN_141b427e0(&DAT_145a68170); }
}   // namespace f4m_142bcef50

// @f4 0x142bcef60
namespace f4m_142bcef60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a681b0;
void FUN_141b427e0(void *object);

void FUN_142bcef60() { FUN_141b427e0(&DAT_145a681b0); }
}   // namespace f4m_142bcef60

// @f4 0x142bcef70
namespace f4m_142bcef70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68188;
void FUN_141b427e0(void *object);

void FUN_142bcef70() { FUN_141b427e0(&DAT_145a68188); }
}   // namespace f4m_142bcef70

// @f4 0x142bcef80
namespace f4m_142bcef80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a681a8;
void FUN_141b427e0(void *object);

void FUN_142bcef80() { FUN_141b427e0(&DAT_145a681a8); }
}   // namespace f4m_142bcef80

// @f4 0x142bcef90
namespace f4m_142bcef90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a681a0;
void FUN_141b427e0(void *object);

void FUN_142bcef90() { FUN_141b427e0(&DAT_145a681a0); }
}   // namespace f4m_142bcef90

// @f4 0x142bcefa0
namespace f4m_142bcefa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68198;
void FUN_141b427e0(void *object);

void FUN_142bcefa0() { FUN_141b427e0(&DAT_145a68198); }
}   // namespace f4m_142bcefa0

// @f4 0x142bcefb0
namespace f4m_142bcefb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68178;
void FUN_141b427e0(void *object);

void FUN_142bcefb0() { FUN_141b427e0(&DAT_145a68178); }
}   // namespace f4m_142bcefb0

// @f4 0x142bcefc0
namespace f4m_142bcefc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68190;
void FUN_141b427e0(void *object);

void FUN_142bcefc0() { FUN_141b427e0(&DAT_145a68190); }
}   // namespace f4m_142bcefc0

// @f4 0x142bcefd0
namespace f4m_142bcefd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68180;
void FUN_141b427e0(void *object);

void FUN_142bcefd0() { FUN_141b427e0(&DAT_145a68180); }
}   // namespace f4m_142bcefd0

// @f4 0x142bcefe0
namespace f4m_142bcefe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68168;
void FUN_141b427e0(void *object);

void FUN_142bcefe0() { FUN_141b427e0(&DAT_145a68168); }
}   // namespace f4m_142bcefe0

// @f4 0x142bceff0
namespace f4m_142bceff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68160;
void FUN_141b427e0(void *object);

void FUN_142bceff0() { FUN_141b427e0(&DAT_145a68160); }
}   // namespace f4m_142bceff0
