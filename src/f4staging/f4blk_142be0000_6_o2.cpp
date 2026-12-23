// src/f4staging/f4blk_142be0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x142be6150
namespace f4m_142be6150 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* DAT_145b5be58;
extern void* DAT_14379a6e8;
extern unsigned char DAT_142c556f0[];
void FUN_14010a0a0();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMouseHeadingSensitivity:Controls" (the key of the setting at DAT_14379a6e8)
void DestroyINIPrefSetting_fMouseHeadingSensitivity_Controls()
{
	DAT_14379a6e8 = DAT_142c556f0;
	FUN_14010a0a0();
	DAT_145b5be58->Remove(reinterpret_cast<Setting*>(&DAT_14379a6e8));
	FUN_141c91ef0(&DAT_14379a6e8);
}
}   // namespace f4m_142be6150

// @f4 0x142be64d0
namespace f4m_142be64d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad45c8;
void FUN_141b41e60(void *object);

void FUN_142be64d0() { FUN_141b41e60(&DAT_145ad45c8); }
}   // namespace f4m_142be64d0

// @f4 0x142be64e0
namespace f4m_142be64e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad43b0;
void FUN_141b41e60(void *object);

void FUN_142be64e0() { FUN_141b41e60(&DAT_145ad43b0); }
}   // namespace f4m_142be64e0

// @f4 0x142be6530
namespace f4m_142be6530 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6530()
{
}
}   // namespace f4m_142be6530

// @f4 0x142be6540
namespace f4m_142be6540 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6540()
{
}
}   // namespace f4m_142be6540

// @f4 0x142be6550
namespace f4m_142be6550 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_14379ae68;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fNodeDistanceThreshold:Pathfinding" (the key of the setting at DAT_14379ae68)
void DestroyINISetting_fNodeDistanceThreshold_Pathfinding()
{
	DAT_14379ae68 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14379ae68));
	FUN_141c91ef0(&DAT_14379ae68);
}
}   // namespace f4m_142be6550

// @f4 0x142be6590
namespace f4m_142be6590 {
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
void FUN_142be6590()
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
}   // namespace f4m_142be6590

// @f4 0x142be6630
namespace f4m_142be6630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6630()
{
}
}   // namespace f4m_142be6630

// @f4 0x142be6640
namespace f4m_142be6640 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6640()
{
}
}   // namespace f4m_142be6640

// @f4 0x142be6650
namespace f4m_142be6650 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6650()
{
}
}   // namespace f4m_142be6650

// @f4 0x142be6660
namespace f4m_142be6660 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6660()
{
}
}   // namespace f4m_142be6660

// @f4 0x142be6670
namespace f4m_142be6670 {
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
void DestroyNiPtrArray_142be6670() {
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
}   // namespace f4m_142be6670

// @f4 0x142be66d0
namespace f4m_142be66d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be66d0()
{
}
}   // namespace f4m_142be66d0

// @f4 0x142be66e0
namespace f4m_142be66e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be66e0()
{
}
}   // namespace f4m_142be66e0

// @f4 0x142be66f0
namespace f4m_142be66f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be66f0()
{
}
}   // namespace f4m_142be66f0

// @f4 0x142be6700
namespace f4m_142be6700 {
// FUN_142be6700: exit-time teardown of the global handle table. Walks the 0x200000 entries from
// last to first and drops each entry's reference.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

struct HandleEntry
{
    ~HandleEntry()
    {
        HandleRefCounted* counted = object;
        if (counted && (_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
            counted->DeleteThis();
        }
    }

    HandleRefCounted* object;
    unsigned __int64 unk08;
};

extern HandleEntry DAT_1438cd038[0x200000];

void FUN_142be6700()
{
    int remaining = 0x1fffff;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; remaining >= 0; --remaining) {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace f4m_142be6700

// @f4 0x142be6760
namespace f4m_142be6760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6760()
{
}
}   // namespace f4m_142be6760

// @f4 0x142be6770
namespace f4m_142be6770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6770()
{
}
}   // namespace f4m_142be6770

// @f4 0x142be6780
namespace f4m_142be6780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6780()
{
}
}   // namespace f4m_142be6780

// @f4 0x142be6790
namespace f4m_142be6790 {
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
void DestroyNiPtrArray_142be6790() {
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
}   // namespace f4m_142be6790

// @f4 0x142be67f0
namespace f4m_142be67f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be67f0()
{
}
}   // namespace f4m_142be67f0

// @f4 0x142be6800
namespace f4m_142be6800 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6800()
{
}
}   // namespace f4m_142be6800

// @f4 0x142be6810
namespace f4m_142be6810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6810()
{
}
}   // namespace f4m_142be6810

// @f4 0x142be6820
namespace f4m_142be6820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6820()
{
}
}   // namespace f4m_142be6820

// @f4 0x142be6830
namespace f4m_142be6830 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> DAT_145ad4708;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void FUN_142be6830()
{
    DAT_145ad4708.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142be6830

// @f4 0x142be6860
namespace f4m_142be6860 {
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
void DestroyNiPtrArray_142be6860() {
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
}   // namespace f4m_142be6860

// @f4 0x142be68c0
namespace f4m_142be68c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be68c0()
{
}
}   // namespace f4m_142be68c0

// @f4 0x142be68d0
namespace f4m_142be68d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be68d0()
{
}
}   // namespace f4m_142be68d0

// @f4 0x142be68e0
namespace f4m_142be68e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be68e0()
{
}
}   // namespace f4m_142be68e0

// @f4 0x142be68f0
namespace f4m_142be68f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be68f0()
{
}
}   // namespace f4m_142be68f0

// @f4 0x142be6900
namespace f4m_142be6900 {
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
void FUN_142be6900()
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
}   // namespace f4m_142be6900

// @f4 0x142be6960
namespace f4m_142be6960 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6960()
{
}
}   // namespace f4m_142be6960

// @f4 0x142be6970
namespace f4m_142be6970 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6970()
{
}
}   // namespace f4m_142be6970

// @f4 0x142be6980
namespace f4m_142be6980 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6980()
{
}
}   // namespace f4m_142be6980

// @f4 0x142be6990
namespace f4m_142be6990 {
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
void FUN_142be6990()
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
}   // namespace f4m_142be6990

// @f4 0x142be69f0
namespace f4m_142be69f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be69f0()
{
}
}   // namespace f4m_142be69f0

// @f4 0x142be6a00
namespace f4m_142be6a00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6a00()
{
}
}   // namespace f4m_142be6a00

// @f4 0x142be6a10
namespace f4m_142be6a10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6a10()
{
}
}   // namespace f4m_142be6a10

// @f4 0x142be6a20
namespace f4m_142be6a20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6a20()
{
}
}   // namespace f4m_142be6a20

// @f4 0x142be6a30
namespace f4m_142be6a30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6a30()
{
}
}   // namespace f4m_142be6a30

// @f4 0x142be6a40
namespace f4m_142be6a40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6a40()
{
}
}   // namespace f4m_142be6a40

// @f4 0x142be6a90
namespace f4m_142be6a90 {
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
void DestroyNiPtrArray_142be6a90() {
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
}   // namespace f4m_142be6a90

// @f4 0x142be6af0
namespace f4m_142be6af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6af0()
{
}
}   // namespace f4m_142be6af0

// @f4 0x142be6b00
namespace f4m_142be6b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6b00()
{
}
}   // namespace f4m_142be6b00

// @f4 0x142be6b10
namespace f4m_142be6b10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6b10()
{
}
}   // namespace f4m_142be6b10

// @f4 0x142be6b20
namespace f4m_142be6b20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6b20()
{
}
}   // namespace f4m_142be6b20

// @f4 0x142be6b30
namespace f4m_142be6b30 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140f5c960(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ad4898;
extern ElementArray DAT_145ad4880;
extern ElementArray DAT_145ad4868;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140f5c960(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be6b30() {
    DestroyArray(&DAT_145ad4898);
    DestroyArray(&DAT_145ad4880);
    DestroyArray(&DAT_145ad4868);
}
}   // namespace f4m_142be6b30

// @f4 0x142be6c20
namespace f4m_142be6c20 {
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
void FUN_142be6c20()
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
}   // namespace f4m_142be6c20

// @f4 0x142be6c80
namespace f4m_142be6c80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6c80()
{
}
}   // namespace f4m_142be6c80

// @f4 0x142be6c90
namespace f4m_142be6c90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6c90()
{
}
}   // namespace f4m_142be6c90

// @f4 0x142be6ca0
namespace f4m_142be6ca0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6ca0()
{
}
}   // namespace f4m_142be6ca0

// @f4 0x142be6cb0
namespace f4m_142be6cb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6cb0()
{
}
}   // namespace f4m_142be6cb0

// @f4 0x142be6cc0
namespace f4m_142be6cc0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_145ad4900;
extern void* DAT_145ad48f0;
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

void FUN_142be6cc0()
{
    Object* value7 = (Object*)DAT_145ad48f0;
    if (DAT_145ad48f0 != 0)
    {
        Object* value6 = (Object*)DAT_145ad48f0;
        if (DAT_145ad4900 != 0)
        {
            void* value = DAT_145ad48f0;
            int value2 = DAT_145ad4900;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        FUN_141b111f0(&DAT_145ad48f0);
        DAT_145ad4900 = 0;
        value7 = value6;
    }
    FUN_141b10fc0(&DAT_145ad4900);
    FUN_141b11250(&DAT_145ad48f0);
}
}   // namespace f4m_142be6cc0

// @f4 0x142be6d40
namespace f4m_142be6d40 {
extern "C" long _InterlockedDecrement(long volatile * Addend);

// BSHandleRefObject // src: PDB 1.10.155
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

extern unsigned char DAT_1458cd038[];

// dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries' // src: PDB 1.10.155
void FUN_142be6d40()
{
    int count = 0x1FFFFF;
    unsigned char* entry = DAT_1458cd038;
    do
    {
        entry -= 0x10;
        BSHandleRefObject* obj = *(BSHandleRefObject**)entry;
        if (obj != nullptr)
        {
            if ((_InterlockedDecrement(&obj->refCount) & 0x3FF) == 0)
            {
                obj->DeleteThis();
            }
        }
    } while (--count >= 0);
}
}   // namespace f4m_142be6d40

// @f4 0x142be6da0
namespace f4m_142be6da0 {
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
void DestroyNiPtrArray_142be6da0() {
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
}   // namespace f4m_142be6da0

// @f4 0x142be6e00
namespace f4m_142be6e00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6e00()
{
}
}   // namespace f4m_142be6e00

// @f4 0x142be6e10
namespace f4m_142be6e10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6e10()
{
}
}   // namespace f4m_142be6e10

// @f4 0x142be6e20
namespace f4m_142be6e20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6e20()
{
}
}   // namespace f4m_142be6e20

// @f4 0x142be6e30
namespace f4m_142be6e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6e30()
{
}
}   // namespace f4m_142be6e30

// @f4 0x142be6e40
namespace f4m_142be6e40 {
struct HandleObject
{
    virtual ~HandleObject();
    virtual void DeleteThis();

    long countAndFlags;
};

struct HandleSlot
{
    HandleObject* object;
    uint32_t generation;

    void Release()
    {
        HandleObject* reference = object;
        if (reference && (_InterlockedDecrement(&reference->countAndFlags) & 0x3ff) == 0)
        {
            reference->DeleteThis();
        }
    }
};

const int32_t handleSlotCount = 1 << 21;
extern HandleSlot DAT_1438cd038[handleSlotCount];

void FUN_142be6e40()
{
    int32_t index = handleSlotCount - 1;
    HandleSlot* slot = DAT_1438cd038 + handleSlotCount;
    for (; index >= 0; --index)
    {
        --slot;
        slot->Release();
    }
}
}   // namespace f4m_142be6e40

// @f4 0x142be6ea0
namespace f4m_142be6ea0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6ea0()
{
}
}   // namespace f4m_142be6ea0

// @f4 0x142be6eb0
namespace f4m_142be6eb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6eb0()
{
}
}   // namespace f4m_142be6eb0

// @f4 0x142be6ec0
namespace f4m_142be6ec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6ec0()
{
}
}   // namespace f4m_142be6ec0

// @f4 0x142be6ed0
namespace f4m_142be6ed0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be6ed0()
{
}
}   // namespace f4m_142be6ed0

// @f4 0x142be6ee0
namespace f4m_142be6ee0 {
struct INISetting
{
    const void* vtable;
};

struct INISettingCollection
{
    virtual void Destroy();
    virtual void Register(INISetting* setting);
    virtual void Unregister(INISetting* setting);
};

extern const void* DAT_142c4a930[];
extern INISetting DAT_14379b6e0;
extern INISettingCollection* DAT_145edb528;

void FUN_140024120();
void FUN_141c91ef0(INISetting* setting);

void FUN_142be6ee0()
{
    DAT_14379b6e0.vtable = DAT_142c4a930;
    FUN_140024120();
    DAT_145edb528->Unregister(&DAT_14379b6e0);
    FUN_141c91ef0(&DAT_14379b6e0);
}
}   // namespace f4m_142be6ee0

// @f4 0x142be6f20
namespace f4m_142be6f20 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_14379b680;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fControllerXMax:Animation" (the key of the setting at DAT_14379b680)
void DestroyINISetting_fControllerXMax_Animation()
{
	DAT_14379b680 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14379b680));
	FUN_141c91ef0(&DAT_14379b680);
}
}   // namespace f4m_142be6f20

// @f4 0x142be6f60
namespace f4m_142be6f60 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_14379b6f8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fControllerXOffset:Animation" (the key of the setting at DAT_14379b6f8)
void DestroyINISetting_fControllerXOffset_Animation()
{
	DAT_14379b6f8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14379b6f8));
	FUN_141c91ef0(&DAT_14379b6f8);
}
}   // namespace f4m_142be6f60

// @f4 0x142be6fa0
namespace f4m_142be6fa0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_14379b6b0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fControllerXSpeed:Animation" (the key of the setting at DAT_14379b6b0)
void DestroyINISetting_fControllerXSpeed_Animation()
{
	DAT_14379b6b0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14379b6b0));
	FUN_141c91ef0(&DAT_14379b6b0);
}
}   // namespace f4m_142be6fa0

// @f4 0x142be6fe0
namespace f4m_142be6fe0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_14379b698;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fControllerYMax:Animation" (the key of the setting at DAT_14379b698)
void DestroyINISetting_fControllerYMax_Animation()
{
	DAT_14379b698 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14379b698));
	FUN_141c91ef0(&DAT_14379b698);
}
}   // namespace f4m_142be6fe0
