// src/f4staging/f4blk_142bd0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x142bd6050
namespace f4m_142bd6050 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6050()
{
}
}   // namespace f4m_142bd6050

// @f4 0x142bd6060
namespace f4m_142bd6060 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6060()
{
}
}   // namespace f4m_142bd6060

// @f4 0x142bd6070
namespace f4m_142bd6070 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6070()
{
}
}   // namespace f4m_142bd6070

// @f4 0x142bd6080
namespace f4m_142bd6080 {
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
void DestroyNiPtrArray_142bd6080() {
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
}   // namespace f4m_142bd6080

// @f4 0x142bd60e0
namespace f4m_142bd60e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd60e0()
{
}
}   // namespace f4m_142bd60e0

// @f4 0x142bd60f0
namespace f4m_142bd60f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd60f0()
{
}
}   // namespace f4m_142bd60f0

// @f4 0x142bd6100
namespace f4m_142bd6100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6100()
{
}
}   // namespace f4m_142bd6100

// @f4 0x142bd6110
namespace f4m_142bd6110 {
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
void FUN_142bd6110()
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
}   // namespace f4m_142bd6110

// @f4 0x142bd6170
namespace f4m_142bd6170 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6170()
{
}
}   // namespace f4m_142bd6170

// @f4 0x142bd6180
namespace f4m_142bd6180 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6180()
{
}
}   // namespace f4m_142bd6180

// @f4 0x142bd6190
namespace f4m_142bd6190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6190()
{
}
}   // namespace f4m_142bd6190

// @f4 0x142bd61a0
namespace f4m_142bd61a0 {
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
void DestroyNiPtrArray_142bd61a0() {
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
}   // namespace f4m_142bd61a0

// @f4 0x142bd6200
namespace f4m_142bd6200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6200()
{
}
}   // namespace f4m_142bd6200

// @f4 0x142bd6210
namespace f4m_142bd6210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6210()
{
}
}   // namespace f4m_142bd6210

// @f4 0x142bd6220
namespace f4m_142bd6220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6220()
{
}
}   // namespace f4m_142bd6220

// @f4 0x142bd6230
namespace f4m_142bd6230 {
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
void DestroyNiPtrArray_142bd6230() {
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
}   // namespace f4m_142bd6230

// @f4 0x142bd6290
namespace f4m_142bd6290 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6290()
{
}
}   // namespace f4m_142bd6290

// @f4 0x142bd62a0
namespace f4m_142bd62a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd62a0()
{
}
}   // namespace f4m_142bd62a0

// @f4 0x142bd62b0
namespace f4m_142bd62b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd62b0()
{
}
}   // namespace f4m_142bd62b0

// @f4 0x142bd62c0
namespace f4m_142bd62c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd62c0()
{
}
}   // namespace f4m_142bd62c0

// @f4 0x142bd62d0
namespace f4m_142bd62d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd62d0()
{
}
}   // namespace f4m_142bd62d0

// @f4 0x142bd62e0
namespace f4m_142bd62e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd62e0()
{
}
}   // namespace f4m_142bd62e0

// @f4 0x142bd62f0
namespace f4m_142bd62f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a6af38;
void FUN_141b41e60(void *object);

void FUN_142bd62f0() { FUN_141b41e60(&DAT_145a6af38); }
}   // namespace f4m_142bd62f0

// @f4 0x142bd6300
namespace f4m_142bd6300 {
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142d32f68[];
extern void* DAT_1437878f8;
void FUN_14072e4d0(unsigned char);

void* FUN_142bd6300()
{
    DAT_1437878f8 = DAT_142d32f68;
    FUN_14072e4d0(0xb);
    DAT_1437878f8 = DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142bd6300

// @f4 0x142bd6330
namespace f4m_142bd6330 {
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
void DestroyNiPtrArray_142bd6330() {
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
}   // namespace f4m_142bd6330

// @f4 0x142bd6390
namespace f4m_142bd6390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6390()
{
}
}   // namespace f4m_142bd6390

// @f4 0x142bd63a0
namespace f4m_142bd63a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd63a0()
{
}
}   // namespace f4m_142bd63a0

// @f4 0x142bd63b0
namespace f4m_142bd63b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd63b0()
{
}
}   // namespace f4m_142bd63b0

// @f4 0x142bd63c0
namespace f4m_142bd63c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd63c0()
{
}
}   // namespace f4m_142bd63c0

// @f4 0x142bd63d0
namespace f4m_142bd63d0 {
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
void FUN_142bd63d0()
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
}   // namespace f4m_142bd63d0

// @f4 0x142bd6430
namespace f4m_142bd6430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6430()
{
}
}   // namespace f4m_142bd6430

// @f4 0x142bd6440
namespace f4m_142bd6440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6440()
{
}
}   // namespace f4m_142bd6440

// @f4 0x142bd6450
namespace f4m_142bd6450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6450()
{
}
}   // namespace f4m_142bd6450

// @f4 0x142bd6460
namespace f4m_142bd6460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6460()
{
}
}   // namespace f4m_142bd6460

// @f4 0x142bd6470
namespace f4m_142bd6470 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6470()
{
}
}   // namespace f4m_142bd6470

// @f4 0x142bd6480
namespace f4m_142bd6480 {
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
void DestroyNiPtrArray_142bd6480() {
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
}   // namespace f4m_142bd6480

// @f4 0x142bd64e0
namespace f4m_142bd64e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd64e0()
{
}
}   // namespace f4m_142bd64e0

// @f4 0x142bd64f0
namespace f4m_142bd64f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd64f0()
{
}
}   // namespace f4m_142bd64f0

// @f4 0x142bd6500
namespace f4m_142bd6500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6500()
{
}
}   // namespace f4m_142bd6500

// @f4 0x142bd6510
namespace f4m_142bd6510 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6510()
{
}
}   // namespace f4m_142bd6510

// @f4 0x142bd6520
namespace f4m_142bd6520 {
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
void DestroyNiPtrArray_142bd6520() {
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
}   // namespace f4m_142bd6520

// @f4 0x142bd6580
namespace f4m_142bd6580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143788168;
void FUN_140c98450(void *object);

void FUN_142bd6580() { FUN_140c98450(&DAT_143788168); }
}   // namespace f4m_142bd6580

// @f4 0x142bd6590
namespace f4m_142bd6590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd6590()
{
}
}   // namespace f4m_142bd6590

// @f4 0x142bd65a0
namespace f4m_142bd65a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd65a0()
{
}
}   // namespace f4m_142bd65a0

// @f4 0x142bd65b0
namespace f4m_142bd65b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd65b0()
{
}
}   // namespace f4m_142bd65b0

// @f4 0x142bd65c0
namespace f4m_142bd65c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd65c0()
{
}
}   // namespace f4m_142bd65c0

// @f4 0x142bd65d0
namespace f4m_142bd65d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd65d0()
{
}
}   // namespace f4m_142bd65d0

// @f4 0x142bd65e0
namespace f4m_142bd65e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd65e0()
{
}
}   // namespace f4m_142bd65e0

// @f4 0x142bd65f0
namespace f4m_142bd65f0 {
extern unsigned char DAT_143787fb8[];
void FUN_140c94d90(void*, void (*)(), unsigned char);
void FUN_140c988d0(void*);
void FUN_140c9c950();

void FUN_142bd65f0()
{
    FUN_140c94d90(DAT_143787fb8, FUN_140c9c950, 1);
    FUN_140c988d0(DAT_143787fb8);
}
}   // namespace f4m_142bd65f0

// @f4 0x142bd6620
namespace f4m_142bd6620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143788198;
void FUN_140c98530(void *object);

void FUN_142bd6620() { FUN_140c98530(&DAT_143788198); }
}   // namespace f4m_142bd6620

// @f4 0x142bd6630
namespace f4m_142bd6630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143787f18;
void FUN_14054a210(void *object);

void FUN_142bd6630() { FUN_14054a210(&DAT_143787f18); }
}   // namespace f4m_142bd6630

// @f4 0x142bd6640
namespace f4m_142bd6640 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142c55698[];
extern unsigned char DAT_142c556f0[];
extern INIPrefSettingCollection* DAT_145b5be58;
extern unsigned char DAT_145a6b3b0[];

extern "C" void FUN_141b0f450(void*, void*);
extern "C" void* FUN_141b0efd0(void*, int, int, int);
extern "C" void FUN_141c91ef0(void*);

struct VTable
{
    void* entry0;
    void* entry8;
    void (*Remove)(void*, void*);
};

struct SettingObj
{
    VTable** vtbl;
};

static inline INIPrefSettingCollection* ConstructCollection(void* mem, void* collectionVtbl)
{
    (*(void**)((uint8_t*)mem + 0x110)) = nullptr;
    (*(uint8_t*)((uint8_t*)mem + 8)) = 0;
    (*(void**)((uint8_t*)mem + 0x118)) = nullptr;
    (*(void**)((uint8_t*)mem + 0x120)) = nullptr;
    (&((SettingObj*)mem)->vtbl)[0] = (VTable**)collectionVtbl;
    return (INIPrefSettingCollection*)mem;
}

static inline void InitCollection(void* collectionVtbl)
{
    if (!DAT_145b5be58)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        void* mem = FUN_141b0efd0(DAT_1438cc980, 0x128, 0, 0);
        DAT_145b5be58 = mem ? ConstructCollection(mem, collectionVtbl) : nullptr;
    }
}

void FUN_142bd6640()
{
    SettingObj* setting = (SettingObj*)DAT_145a6b3b0;
    int i = 7;
    void* settingVtbl = DAT_142c556f0;
    void* collectionVtbl = DAT_142c55698;

    do
    {
        setting = (SettingObj*)((uint8_t*)setting - 0x50);
        (&((SettingObj*)((uint8_t*)setting + 0x18))->vtbl)[0] = (VTable**)settingVtbl;
        std::atomic_signal_fence(std::memory_order_seq_cst);

        InitCollection(collectionVtbl);
        VTable* vtbl = *(VTable**)DAT_145b5be58;
        vtbl->Remove(DAT_145b5be58, (uint8_t*)setting + 0x18);
        FUN_141c91ef0((uint8_t*)setting + 0x18);

        (&setting->vtbl)[0] = (VTable**)settingVtbl;
        std::atomic_signal_fence(std::memory_order_seq_cst);

        InitCollection(collectionVtbl);
        VTable* vtbl2 = *(VTable**)DAT_145b5be58;
        vtbl2->Remove(DAT_145b5be58, setting);
        FUN_141c91ef0(setting);
    } while (--i >= 0);
}
}   // namespace f4m_142bd6640

// @f4 0x142bd67c0
namespace f4m_142bd67c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d34288;
extern void* DAT_143787f88;

void FUN_142bd67c0()
{
    DAT_143787f88 = &DAT_142d34288;
}
}   // namespace f4m_142bd67c0

// @f4 0x142bd67d0
namespace f4m_142bd67d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d2a2a8;
extern void* DAT_143787f78;

void FUN_142bd67d0()
{
    DAT_143787f78 = &DAT_142d2a2a8;
}
}   // namespace f4m_142bd67d0

// @f4 0x142bd67e0
namespace f4m_142bd67e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143787c98;
void FUN_140c98170(void *object);

void FUN_142bd67e0() { FUN_140c98170(&DAT_143787c98); }
}   // namespace f4m_142bd67e0

// @f4 0x142bd67f0
namespace f4m_142bd67f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a6b420;
void FUN_140c98c80(void *object);

void FUN_142bd67f0() { FUN_140c98c80(&DAT_145a6b420); }
}   // namespace f4m_142bd67f0

// @f4 0x142bd6800
namespace f4m_142bd6800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a6b760;
void FUN_140c98c80(void *object);

void FUN_142bd6800() { FUN_140c98c80(&DAT_145a6b760); }
}   // namespace f4m_142bd6800

// @f4 0x142bd6810
namespace f4m_142bd6810 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c91d28;
extern void* DAT_143787e60;

void FUN_142bd6810()
{
    DAT_143787e60 = &DAT_142c91d28;
}
}   // namespace f4m_142bd6810

// @f4 0x142bd6820
namespace f4m_142bd6820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a6b900;
void FUN_140c98c80(void *object);

void FUN_142bd6820() { FUN_140c98c80(&DAT_145a6b900); }
}   // namespace f4m_142bd6820

// @f4 0x142bd6830
namespace f4m_142bd6830 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4df38;
extern void* DAT_143787f90;

void FUN_142bd6830()
{
    DAT_143787f90 = &DAT_142c4df38;
}
}   // namespace f4m_142bd6830

// @f4 0x142bd6840
namespace f4m_142bd6840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a6b5c0;
void FUN_140c98c80(void *object);

void FUN_142bd6840() { FUN_140c98c80(&DAT_145a6b5c0); }
}   // namespace f4m_142bd6840

// @f4 0x142bd6850
namespace f4m_142bd6850 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d34240;
extern void* DAT_143787ea8;

void FUN_142bd6850()
{
    DAT_143787ea8 = &DAT_142d34240;
}
}   // namespace f4m_142bd6850

// @f4 0x142bd6860
namespace f4m_142bd6860 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c91d28;
extern void* DAT_143787e80;

void FUN_142bd6860()
{
    DAT_143787e80 = &DAT_142c91d28;
}
}   // namespace f4m_142bd6860

// @f4 0x142bd6870
namespace f4m_142bd6870 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a6b118;
void FUN_140c9af50(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bd6870()
{
    if (DAT_145a6b118.heap.data) {
        FUN_140c9af50(&DAT_145a6b118, 0, DAT_145a6b118.base.size);
        DAT_145a6b118.heap.Deallocate();
        DAT_145a6b118.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a6b118.base);
    FUN_141b11250(&DAT_145a6b118.heap);
}
}   // namespace f4m_142bd6870

// @f4 0x142bd68d0
namespace f4m_142bd68d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143787f48;
void FUN_140c98230(void *object);

void FUN_142bd68d0() { FUN_140c98230(&DAT_143787f48); }
}   // namespace f4m_142bd68d0

// @f4 0x142bd68e0
namespace f4m_142bd68e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143787eb8;
void FUN_14054a210(void *object);

void FUN_142bd68e0() { FUN_14054a210(&DAT_143787eb8); }
}   // namespace f4m_142bd68e0

// @f4 0x142bd68f0
namespace f4m_142bd68f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143787ee8;
void FUN_14054a210(void *object);

void FUN_142bd68f0() { FUN_14054a210(&DAT_143787ee8); }
}   // namespace f4m_142bd68f0

// @f4 0x142bd6900
namespace f4m_142bd6900 {
extern unsigned char DAT_1437881c8[];
void FUN_140c94ea0(void*, void (*)(), unsigned char);
void FUN_140c988e0(void*);
void FUN_140c9c960();

void FUN_142bd6900()
{
    FUN_140c94ea0(DAT_1437881c8, FUN_140c9c960, 1);
    FUN_140c988e0(DAT_1437881c8);
}
}   // namespace f4m_142bd6900

// @f4 0x142bd6930
namespace f4m_142bd6930 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a6b3c8;
void FUN_140c9af60(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bd6930()
{
    if (DAT_145a6b3c8.heap.data) {
        FUN_140c9af60(&DAT_145a6b3c8, 0, DAT_145a6b3c8.base.size);
        DAT_145a6b3c8.heap.Deallocate();
        DAT_145a6b3c8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a6b3c8.base);
    FUN_141b11250(&DAT_145a6b3c8.heap);
}
}   // namespace f4m_142bd6930

// @f4 0x142bd6990
namespace f4m_142bd6990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143788018;
void FUN_140c982f0(void *object);

void FUN_142bd6990() { FUN_140c982f0(&DAT_143788018); }
}   // namespace f4m_142bd6990

// @f4 0x142bd69a0
namespace f4m_142bd69a0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Shared state with an intrusive count in its first field; torn down by FUN_140c98e30.
struct SharedState
{
    volatile long refCount;
};

void FUN_140c98e30(SharedState* state);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Counted pointer to a shared state.
struct SharedStatePointer
{
    SharedState* state;

    ~SharedStatePointer()
    {
        SharedState* held = state;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
        {
            FUN_140c98e30(held);
            GameHeapFree(held);
        }
    }
};

// BSTArray<SharedStatePointer>.
struct SharedStateArray : BSTArrayHeapAllocator, BSTArrayBase
{
    SharedStatePointer* items() const { return static_cast<SharedStatePointer*>(data); }
};

extern SharedStateArray DAT_145a6b3e8;

// Exit-time destructor of the global array: releases every element, frees the block, then runs the base destructors.
void FUN_142bd69a0()
{
    if (DAT_145a6b3e8.data)
    {
        SharedStatePointer* elements = DAT_145a6b3e8.items();
        uint32_t count = DAT_145a6b3e8.size;
        for (uint32_t index = 0; index < count; ++index)
            elements[index].~SharedStatePointer();
        DAT_145a6b3e8.Deallocate();
        DAT_145a6b3e8.size = 0;
    }
    FUN_141b10fc0(&DAT_145a6b3e8);
    FUN_141b11250(&DAT_145a6b3e8);
}
}   // namespace f4m_142bd69a0

// @f4 0x142bd6a60
namespace f4m_142bd6a60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d33f18;
extern void* DAT_143787f70;

void FUN_142bd6a60()
{
    DAT_143787f70 = &DAT_142d33f18;
}
}   // namespace f4m_142bd6a60

// @f4 0x142bd6a70
namespace f4m_142bd6a70 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "bRegionSoundsEnabled:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787cc0;

void SettingDestructor_bRegionSoundsEnabled_Audio()
{
    DAT_143787cc0 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143787cc0);

    FUN_141c91ef0(&DAT_143787cc0);
}
}   // namespace f4m_142bd6a70

// @f4 0x142bd6ab0
namespace f4m_142bd6ab0 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fASFadeInTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787d38;

void SettingDestructor_fASFadeInTime_Audio()
{
    DAT_143787d38 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143787d38);

    FUN_141c91ef0(&DAT_143787d38);
}
}   // namespace f4m_142bd6ab0

// @f4 0x142bd6af0
namespace f4m_142bd6af0 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fASFadeOutTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787d50;

void SettingDestructor_fASFadeOutTime_Audio()
{
    DAT_143787d50 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143787d50);

    FUN_141c91ef0(&DAT_143787d50);
}
}   // namespace f4m_142bd6af0

// @f4 0x142bd6b30
namespace f4m_142bd6b30 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fASWeatherFadeInSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787d80;

void SettingDestructor_fASWeatherFadeInSecs_Audio()
{
    DAT_143787d80 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143787d80);

    FUN_141c91ef0(&DAT_143787d80);
}
}   // namespace f4m_142bd6b30

// @f4 0x142bd6b70
namespace f4m_142bd6b70 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fASWeatherFadeOutSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787d68;

void SettingDestructor_fASWeatherFadeOutSecs_Audio()
{
    DAT_143787d68 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143787d68);

    FUN_141c91ef0(&DAT_143787d68);
}
}   // namespace f4m_142bd6b70

// @f4 0x142bd6bb0
namespace f4m_142bd6bb0 {
extern "C" void FUN_14010a0a0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145b5be58;

// src: STRING "fAudioMasterVolume:AudioMenu" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787f98;

void SettingDestructor_fAudioMasterVolume_AudioMenu()
{
    DAT_143787f98 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_143787f98);

    FUN_141c91ef0(&DAT_143787f98);
}
}   // namespace f4m_142bd6bb0

// @f4 0x142bd6bf0
namespace f4m_142bd6bf0 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fDialogueDuckingCooldownSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143788088;

void SettingDestructor_fDialogueDuckingCooldownSecs_Audio()
{
    DAT_143788088 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143788088);

    FUN_141c91ef0(&DAT_143788088);
}
}   // namespace f4m_142bd6bf0

// @f4 0x142bd6c30
namespace f4m_142bd6c30 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fInterestingDuckingCooldownSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437880a0;

void SettingDestructor_fInterestingDuckingCooldownSecs_Audio()
{
    DAT_1437880a0 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_1437880a0);

    FUN_141c91ef0(&DAT_1437880a0);
}
}   // namespace f4m_142bd6c30

// @f4 0x142bd6c70
namespace f4m_142bd6c70 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fInterestingHighlightRadius:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143788040;

void SettingDestructor_fInterestingHighlightRadius_Audio()
{
    DAT_143788040 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143788040);

    FUN_141c91ef0(&DAT_143788040);
}
}   // namespace f4m_142bd6c70

// @f4 0x142bd6cb0
namespace f4m_142bd6cb0 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fMenuModeFadeInTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787e10;

void SettingDestructor_fMenuModeFadeInTime_Audio()
{
    DAT_143787e10 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143787e10);

    FUN_141c91ef0(&DAT_143787e10);
}
}   // namespace f4m_142bd6cb0

// @f4 0x142bd6cf0
namespace f4m_142bd6cf0 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fMenuModeFadeOutTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787df8;

void SettingDestructor_fMenuModeFadeOutTime_Audio()
{
    DAT_143787df8 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143787df8);

    FUN_141c91ef0(&DAT_143787df8);
}
}   // namespace f4m_142bd6cf0

// @f4 0x142bd6d30
namespace f4m_142bd6d30 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fNearbyDuckingCooldownSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437880b8;

void SettingDestructor_fNearbyDuckingCooldownSecs_Audio()
{
    DAT_1437880b8 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_1437880b8);

    FUN_141c91ef0(&DAT_1437880b8);
}
}   // namespace f4m_142bd6d30

// @f4 0x142bd6d70
namespace f4m_142bd6d70 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fNearbyHighlightRadius:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143788058;

void SettingDestructor_fNearbyHighlightRadius_Audio()
{
    DAT_143788058 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143788058);

    FUN_141c91ef0(&DAT_143788058);
}
}   // namespace f4m_142bd6d70

// @f4 0x142bd6db0
namespace f4m_142bd6db0 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fNonDialogVoiceDuckingFadeIn:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143788148;

void SettingDestructor_fNonDialogVoiceDuckingFadeIn_Audio()
{
    DAT_143788148 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143788148);

    FUN_141c91ef0(&DAT_143788148);
}
}   // namespace f4m_142bd6db0

// @f4 0x142bd6df0
namespace f4m_142bd6df0 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fNonDialogVoiceDuckingFadeOut:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143788130;

void SettingDestructor_fNonDialogVoiceDuckingFadeOut_Audio()
{
    DAT_143788130 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143788130);

    FUN_141c91ef0(&DAT_143788130);
}
}   // namespace f4m_142bd6df0

// @f4 0x142bd6e30
namespace f4m_142bd6e30 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fRegionLoopFadeInTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787d98;

void SettingDestructor_fRegionLoopFadeInTime_Audio()
{
    DAT_143787d98 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143787d98);

    FUN_141c91ef0(&DAT_143787d98);
}
}   // namespace f4m_142bd6e30

// @f4 0x142bd6e70
namespace f4m_142bd6e70 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fRegionLoopFadeOutTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787db0;

void SettingDestructor_fRegionLoopFadeOutTime_Audio()
{
    DAT_143787db0 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143787db0);

    FUN_141c91ef0(&DAT_143787db0);
}
}   // namespace f4m_142bd6e70

// @f4 0x142bd6eb0
namespace f4m_142bd6eb0 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fRegionRandomSoundPlacementBase:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787cd8;

void SettingDestructor_fRegionRandomSoundPlacementBase_Audio()
{
    DAT_143787cd8 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143787cd8);

    FUN_141c91ef0(&DAT_143787cd8);
}
}   // namespace f4m_142bd6eb0

// @f4 0x142bd6ef0
namespace f4m_142bd6ef0 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fRegionSoundPlacementRandomOffset:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787cf0;

void SettingDestructor_fRegionSoundPlacementRandomOffset_Audio()
{
    DAT_143787cf0 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143787cf0);

    FUN_141c91ef0(&DAT_143787cf0);
}
}   // namespace f4m_142bd6ef0

// @f4 0x142bd6f30
namespace f4m_142bd6f30 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fRegionSoundPlacementZOffset:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787d08;

void SettingDestructor_fRegionSoundPlacementZOffset_Audio()
{
    DAT_143787d08 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143787d08);

    FUN_141c91ef0(&DAT_143787d08);
}
}   // namespace f4m_142bd6f30

// @f4 0x142bd6f70
namespace f4m_142bd6f70 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fReverbTransitionTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787de0;

void SettingDestructor_fReverbTransitionTime_Audio()
{
    DAT_143787de0 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143787de0);

    FUN_141c91ef0(&DAT_143787de0);
}
}   // namespace f4m_142bd6f70

// @f4 0x142bd6fb0
namespace f4m_142bd6fb0 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fSnapshotTransitionSecsDefault:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787fe0;

void SettingDestructor_fSnapshotTransitionSecsDefault_Audio()
{
    DAT_143787fe0 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143787fe0);

    FUN_141c91ef0(&DAT_143787fe0);
}
}   // namespace f4m_142bd6fb0

// @f4 0x142bd6ff0
namespace f4m_142bd6ff0 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fSnapshotTransitionSecsQuick:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787ff8;

void SettingDestructor_fSnapshotTransitionSecsQuick_Audio()
{
    DAT_143787ff8 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143787ff8);

    FUN_141c91ef0(&DAT_143787ff8);
}
}   // namespace f4m_142bd6ff0
