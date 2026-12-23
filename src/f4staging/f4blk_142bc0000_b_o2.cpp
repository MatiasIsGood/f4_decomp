// src/f4staging/f4blk_142bc0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bcb000
namespace f4m_142bcb000 {
class BSHandleRefObject
{
public:
    virtual void Unknown00();
    virtual void DeleteThis();

    volatile long refCount;
};

struct HandleTableEntry
{
    BSHandleRefObject* object;
    uint64_t handleData;
};

extern HandleTableEntry DAT_1438cd038[0x200000];

// src: reasoned name (exit-time destructor: releases every object reference in the handle table, back to front)
void ReleaseHandleTableReferences()
{
    int i = 0x1fffff;
    HandleTableEntry* entry = &DAT_1438cd038[0x200000];
    for (; i >= 0; --i) {
        --entry;
        BSHandleRefObject* object = entry->object;
        if (object) {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bcb000

// @f4 0x142bcb060
namespace f4m_142bcb060 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb060()
{
}
}   // namespace f4m_142bcb060

// @f4 0x142bcb070
namespace f4m_142bcb070 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb070()
{
}
}   // namespace f4m_142bcb070

// @f4 0x142bcb080
namespace f4m_142bcb080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb080()
{
}
}   // namespace f4m_142bcb080

// @f4 0x142bcb090
namespace f4m_142bcb090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb090()
{
}
}   // namespace f4m_142bcb090

// @f4 0x142bcb0a0
namespace f4m_142bcb0a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb0a0()
{
}
}   // namespace f4m_142bcb0a0

// @f4 0x142bcb0b0
namespace f4m_142bcb0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb0b0()
{
}
}   // namespace f4m_142bcb0b0

// @f4 0x142bcb0c0
namespace f4m_142bcb0c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a66320;
void FUN_141b41e60(void *object);

void FUN_142bcb0c0() { FUN_141b41e60(&DAT_145a66320); }
}   // namespace f4m_142bcb0c0

// @f4 0x142bcb0d0
namespace f4m_142bcb0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a66330;
void FUN_141b41e60(void *object);

void FUN_142bcb0d0() { FUN_141b41e60(&DAT_145a66330); }
}   // namespace f4m_142bcb0d0

// @f4 0x142bcb0e0
namespace f4m_142bcb0e0 {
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
void DestroyNiPtrArray_142bcb0e0() {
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
}   // namespace f4m_142bcb0e0

// @f4 0x142bcb140
namespace f4m_142bcb140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb140()
{
}
}   // namespace f4m_142bcb140

// @f4 0x142bcb150
namespace f4m_142bcb150 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb150()
{
}
}   // namespace f4m_142bcb150

// @f4 0x142bcb320
namespace f4m_142bcb320 {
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
void DestroyNiPtrArray_142bcb320() {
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
}   // namespace f4m_142bcb320

// @f4 0x142bcb440
namespace f4m_142bcb440 {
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
void DestroyNiPtrArray_142bcb440() {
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
}   // namespace f4m_142bcb440

// @f4 0x142bcb4a0
namespace f4m_142bcb4a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb4a0()
{
}
}   // namespace f4m_142bcb4a0

// @f4 0x142bcb4b0
namespace f4m_142bcb4b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb4b0()
{
}
}   // namespace f4m_142bcb4b0

// @f4 0x142bcb4c0
namespace f4m_142bcb4c0 {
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
void DestroyNiPtrArray_142bcb4c0() {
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
}   // namespace f4m_142bcb4c0

// @f4 0x142bcb520
namespace f4m_142bcb520 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb520()
{
}
}   // namespace f4m_142bcb520

// @f4 0x142bcb530
namespace f4m_142bcb530 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb530()
{
}
}   // namespace f4m_142bcb530

// @f4 0x142bcb540
namespace f4m_142bcb540 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb540()
{
}
}   // namespace f4m_142bcb540

// @f4 0x142bcb550
namespace f4m_142bcb550 {
struct ArrayEntry;

struct ArrayStorage
{
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
};

extern ArrayStorage DAT_145a66b58;
extern uint32_t DAT_145a66b68;

void FUN_140aec090(ArrayStorage* storage, uint32_t first, uint32_t count);
void FUN_141b111f0(ArrayStorage* storage);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(ArrayStorage* storage);

void FUN_142bcb550()
{
    if (DAT_145a66b58.entries) {
        FUN_140aec090(&DAT_145a66b58, 0, DAT_145a66b68);
        FUN_141b111f0(&DAT_145a66b58);
        DAT_145a66b68 = 0;
    }
    FUN_141b10fc0(&DAT_145a66b68);
    FUN_141b11250(&DAT_145a66b58);
}
}   // namespace f4m_142bcb550

// @f4 0x142bcb6b0
namespace f4m_142bcb6b0 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "fUIMaskRectEdgeSharpness:Interface".
extern SettingT<INISettingCollection> DAT_14377c760;

// Exit-time destructor of the INI setting "fUIMaskRectEdgeSharpness:Interface".  src: STRING "fUIMaskRectEdgeSharpness:Interface" (the setting's key)
void DestroyINISetting_fUIMaskRectEdgeSharpness_Interface()
{
    DAT_14377c760.~SettingT();
}
}   // namespace f4m_142bcb6b0

// @f4 0x142bcb6f0
namespace f4m_142bcb6f0 {
struct RefObject_142bcb6f0
{
    virtual ~RefObject_142bcb6f0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bcb6f0* DAT_145a66b48;

void FUN_142bcb6f0()
{
    RefObject_142bcb6f0* object = DAT_145a66b48;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bcb6f0

// @f4 0x142bcb710
namespace f4m_142bcb710 {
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
void DestroyNiPtrArray_142bcb710() {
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
}   // namespace f4m_142bcb710

// @f4 0x142bcb770
namespace f4m_142bcb770 {
extern int DAT_145a66bb8;
extern int DAT_145a66bc8;
extern unsigned char DAT_145a66bb0[];
extern void* DAT_145a66bc0;
void FUN_1401a3530(void*);
void FUN_140aa1a90(void*, int, int);
void FUN_141b10fc0(void*);
void FUN_141b11be0(void*);

void FUN_142bcb770()
{
    if ((DAT_145a66bb8 & 0x80000000) != 0 || DAT_145a66bc0 != 0)
    {
        FUN_140aa1a90(&DAT_145a66bb8, 0, DAT_145a66bc8);
        FUN_141b11be0(&DAT_145a66bb8);
        DAT_145a66bc8 = 0;
    }
    FUN_141b10fc0(&DAT_145a66bc8);
    FUN_1401a3530(DAT_145a66bb0);
}
}   // namespace f4m_142bcb770

// @f4 0x142bcb820
namespace f4m_142bcb820 {
extern void* DAT_14377c7c8;
extern void* DAT_142d1a368[];
extern void* DAT_142c4df38[];
void FUN_140d3e590(void* apThis);

void FUN_142bcb820()
{
	DAT_14377c7c8 = DAT_142d1a368;
	FUN_140d3e590(&DAT_14377c7c8);
	DAT_14377c7c8 = DAT_142c4df38;
}
}   // namespace f4m_142bcb820

// @f4 0x142bcb860
namespace f4m_142bcb860 {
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
void DestroyNiPtrArray_142bcb860() {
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
}   // namespace f4m_142bcb860

// @f4 0x142bcb8c0
namespace f4m_142bcb8c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb8c0()
{
}
}   // namespace f4m_142bcb8c0

// @f4 0x142bcb8d0
namespace f4m_142bcb8d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb8d0()
{
}
}   // namespace f4m_142bcb8d0

// @f4 0x142bcb8e0
namespace f4m_142bcb8e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb8e0()
{
}
}   // namespace f4m_142bcb8e0

// @f4 0x142bcb8f0
namespace f4m_142bcb8f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb8f0()
{
}
}   // namespace f4m_142bcb8f0

// @f4 0x142bcb900
namespace f4m_142bcb900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb900()
{
}
}   // namespace f4m_142bcb900

// @f4 0x142bcb910
namespace f4m_142bcb910 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb910()
{
}
}   // namespace f4m_142bcb910

// @f4 0x142bcb920
namespace f4m_142bcb920 {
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
void DestroyNiPtrArray_142bcb920() {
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
}   // namespace f4m_142bcb920

// @f4 0x142bcb980
namespace f4m_142bcb980 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb980()
{
}
}   // namespace f4m_142bcb980

// @f4 0x142bcb990
namespace f4m_142bcb990 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb990()
{
}
}   // namespace f4m_142bcb990

// @f4 0x142bcb9a0
namespace f4m_142bcb9a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb9a0()
{
}
}   // namespace f4m_142bcb9a0

// @f4 0x142bcb9b0
namespace f4m_142bcb9b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb9b0()
{
}
}   // namespace f4m_142bcb9b0

// @f4 0x142bcb9c0
namespace f4m_142bcb9c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb9c0()
{
}
}   // namespace f4m_142bcb9c0

// @f4 0x142bcb9d0
namespace f4m_142bcb9d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcb9d0()
{
}
}   // namespace f4m_142bcb9d0

// @f4 0x142bcb9e0
namespace f4m_142bcb9e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a66d70;
void FUN_141b41e60(void *object);

void FUN_142bcb9e0() { FUN_141b41e60(&DAT_145a66d70); }
}   // namespace f4m_142bcb9e0

// @f4 0x142bcb9f0
namespace f4m_142bcb9f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a66d80;
void FUN_141b41e60(void *object);

void FUN_142bcb9f0() { FUN_141b41e60(&DAT_145a66d80); }
}   // namespace f4m_142bcb9f0

// @f4 0x142bcba00
namespace f4m_142bcba00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a66da0;
void FUN_141b41e60(void *object);

void FUN_142bcba00() { FUN_141b41e60(&DAT_145a66da0); }
}   // namespace f4m_142bcba00

// @f4 0x142bcba10
namespace f4m_142bcba10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a66d90;
void FUN_141b41e60(void *object);

void FUN_142bcba10() { FUN_141b41e60(&DAT_145a66d90); }
}   // namespace f4m_142bcba10

// @f4 0x142bcba20
namespace f4m_142bcba20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a66db0;
void FUN_141b41e60(void *object);

void FUN_142bcba20() { FUN_141b41e60(&DAT_145a66db0); }
}   // namespace f4m_142bcba20

// @f4 0x142bcba30
namespace f4m_142bcba30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a66dc0;
void FUN_141b41e60(void *object);

void FUN_142bcba30() { FUN_141b41e60(&DAT_145a66dc0); }
}   // namespace f4m_142bcba30

// @f4 0x142bcba40
namespace f4m_142bcba40 {
extern unsigned char DAT_1458cd038[];

struct AtomicRefCountEntry {
    void* data;
    volatile long refCount;
    long pad;
};

// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'' // src: PDB 1.10.155
void FUN_142bcba40()
{
    int i = 0x1FFFFF;
    unsigned char* entryPtr = DAT_1458cd038;
    const int kEntryStride = 0x10;

    for (; i >= 0; --i) {
        entryPtr -= kEntryStride;

        // Load the entry pointer (8 bytes at entryPtr)
        AtomicRefCountEntry* entry = *reinterpret_cast<AtomicRefCountEntry**>(entryPtr);

        if (entry != nullptr) {
            // Atomic decrement of the reference count at offset +8
            int newRefCount = _InterlockedDecrement(&entry->refCount);

            // If low 10 bits are zero (multiple of 1024), call cleanup
            if ((newRefCount & 0x3FF) == 0) {
                // Get vtable pointer and call the function at offset +8
                void** vtable = *reinterpret_cast<void***>(entry);
                void (*cleanupFunc)(void*) = reinterpret_cast<void (*)(void*)>(vtable[1]);
                cleanupFunc(entry);
            }
        }
    }
}
}   // namespace f4m_142bcba40

// @f4 0x142bcbaa0
namespace f4m_142bcbaa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcbaa0()
{
}
}   // namespace f4m_142bcbaa0

// @f4 0x142bcbab0
namespace f4m_142bcbab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcbab0()
{
}
}   // namespace f4m_142bcbab0

// @f4 0x142bcbac0
namespace f4m_142bcbac0 {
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
void DestroyNiPtrArray_142bcbac0() {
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
}   // namespace f4m_142bcbac0

// @f4 0x142bcbb80
namespace f4m_142bcbb80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67120;
void FUN_141b41e60(void *object);

void FUN_142bcbb80() { FUN_141b41e60(&DAT_145a67120); }
}   // namespace f4m_142bcbb80

// @f4 0x142bcbe50
namespace f4m_142bcbe50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a670e0;
void FUN_141b41e60(void *object);

void FUN_142bcbe50() { FUN_141b41e60(&DAT_145a670e0); }
}   // namespace f4m_142bcbe50

// @f4 0x142bcbe60
namespace f4m_142bcbe60 {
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
void DestroyNiPtrArray_142bcbe60() {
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
}   // namespace f4m_142bcbe60

// @f4 0x142bcbec0
namespace f4m_142bcbec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcbec0()
{
}
}   // namespace f4m_142bcbec0

// @f4 0x142bcbed0
namespace f4m_142bcbed0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcbed0()
{
}
}   // namespace f4m_142bcbed0

// @f4 0x142bcbee0
namespace f4m_142bcbee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcbee0()
{
}
}   // namespace f4m_142bcbee0

// @f4 0x142bcbef0
namespace f4m_142bcbef0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcbef0()
{
}
}   // namespace f4m_142bcbef0

// @f4 0x142bcbf00
namespace f4m_142bcbf00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcbf00()
{
}
}   // namespace f4m_142bcbf00

// @f4 0x142bcbf10
namespace f4m_142bcbf10 {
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
void FUN_142bcbf10()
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
}   // namespace f4m_142bcbf10

// @f4 0x142bcbf70
namespace f4m_142bcbf70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcbf70()
{
}
}   // namespace f4m_142bcbf70

// @f4 0x142bcbf80
namespace f4m_142bcbf80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcbf80()
{
}
}   // namespace f4m_142bcbf80

// @f4 0x142bcbf90
namespace f4m_142bcbf90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67198;
void FUN_141b41e60(void *object);

void FUN_142bcbf90() { FUN_141b41e60(&DAT_145a67198); }
}   // namespace f4m_142bcbf90

// @f4 0x142bcbfa0
namespace f4m_142bcbfa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a671a8;
void FUN_141b41e60(void *object);

void FUN_142bcbfa0() { FUN_141b41e60(&DAT_145a671a8); }
}   // namespace f4m_142bcbfa0

// @f4 0x142bcbfb0
namespace f4m_142bcbfb0 {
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
void DestroyNiPtrArray_142bcbfb0() {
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
}   // namespace f4m_142bcbfb0
