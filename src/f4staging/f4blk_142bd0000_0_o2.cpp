// src/f4staging/f4blk_142bd0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bd0030
namespace f4m_142bd0030 {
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

// The INI setting "sSalesmanActorID:Interface".
extern SettingT<INISettingCollection> DAT_1437822c8;

// Exit-time destructor of the INI setting "sSalesmanActorID:Interface".  src: STRING "sSalesmanActorID:Interface" (the setting's key)
void DestroyINISetting_sSalesmanActorID_Interface()
{
    DAT_1437822c8.~SettingT();
}
}   // namespace f4m_142bd0030

// @f4 0x142bd0070
namespace f4m_142bd0070 {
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

// The INI setting "sValidNameCharsFile:General".
extern SettingT<INISettingCollection> DAT_1437822e0;

// Exit-time destructor of the INI setting "sValidNameCharsFile:General".  src: STRING "sValidNameCharsFile:General" (the setting's key)
void DestroyINISetting_sValidNameCharsFile_General()
{
    DAT_1437822e0.~SettingT();
}
}   // namespace f4m_142bd0070

// @f4 0x142bd00b0
namespace f4m_142bd00b0 {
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
void DestroyNiPtrArray_142bd00b0() {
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
}   // namespace f4m_142bd00b0

// @f4 0x142bd0110
namespace f4m_142bd0110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd0110()
{
}
}   // namespace f4m_142bd0110

// @f4 0x142bd0120
namespace f4m_142bd0120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd0120()
{
}
}   // namespace f4m_142bd0120

// @f4 0x142bd0130
namespace f4m_142bd0130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd0130()
{
}
}   // namespace f4m_142bd0130

// @f4 0x142bd02c0
namespace f4m_142bd02c0 {
struct HandleObject {
    virtual void Destroy();
    virtual void DeleteThis();

    long referenceState;

    void Release() {
        const uint32_t remaining = _InterlockedExchangeAdd(&referenceState, -1) - 1;
        if (!(remaining & 0x3ff)) {
            DeleteThis();
        }
    }
};

struct ObjectHandleSlot {
    HandleObject* object;
    uint32_t generation;
    uint32_t nextFreeSlot;
};

const int32_t HandleSlotCount = 1 << 21;
extern ObjectHandleSlot DAT_1438cd038[HandleSlotCount];

void FUN_142bd02c0() {
    int32_t index = HandleSlotCount - 1;
    ObjectHandleSlot* slot = DAT_1438cd038 + HandleSlotCount;
    do {
        HandleObject* object = (--slot)->object;
        if (object) {
            object->Release();
        }
    } while (--index >= 0);
}
}   // namespace f4m_142bd02c0

// @f4 0x142bd0320
namespace f4m_142bd0320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd0320()
{
}
}   // namespace f4m_142bd0320

// @f4 0x142bd0330
namespace f4m_142bd0330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd0330()
{
}
}   // namespace f4m_142bd0330

// @f4 0x142bd0340
namespace f4m_142bd0340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143782460;
void FUN_14054a210(void *object);

void FUN_142bd0340() { FUN_14054a210(&DAT_143782460); }
}   // namespace f4m_142bd0340

// @f4 0x142bd0350
namespace f4m_142bd0350 {
extern uint32_t DAT_1437824b8;
extern uint32_t DAT_1437824d8;
extern void* DAT_1437824a0;
extern void* DAT_1437824b0;
extern void* DAT_1437824c0;
extern void* DAT_1437824d0;
extern void* DAT_1437824e0;

void FUN_1420b9c80(void* item, void** holder, void* context);
void FUN_142107210(void* item);

void FUN_142bd0350()
{
    if (((uint8_t)(DAT_1437824d8 >> 6) & 1) != 0)
    {
        FUN_1420b9c80(DAT_1437824d0, &DAT_1437824d0, DAT_1437824e0);
        DAT_1437824d0 = 0;
    }

    uint32_t flags = DAT_1437824b8;
    DAT_1437824d8 = 0;

    if (((uint8_t)(flags >> 6) & 1) != 0)
    {
        FUN_1420b9c80(DAT_1437824b0, &DAT_1437824b0, DAT_1437824c0);
        DAT_1437824b0 = 0;
    }

    void* remaining = DAT_1437824a0;
    DAT_1437824b8 = 0;

    if (remaining != 0)
        FUN_142107210(remaining);
}
}   // namespace f4m_142bd0350

// @f4 0x142bd03e0
namespace f4m_142bd03e0 {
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
void FUN_142bd03e0()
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
}   // namespace f4m_142bd03e0

// @f4 0x142bd0440
namespace f4m_142bd0440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd0440()
{
}
}   // namespace f4m_142bd0440

// @f4 0x142bd0450
namespace f4m_142bd0450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd0450()
{
}
}   // namespace f4m_142bd0450

// @f4 0x142bd0460
namespace f4m_142bd0460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd0460()
{
}
}   // namespace f4m_142bd0460

// @f4 0x142bd0470
namespace f4m_142bd0470 {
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

// src: STRING "bCrosshairEnabled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143782758;

void SettingDestructor_bCrosshairEnabled()
{
    DAT_143782758 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_143782758);

    FUN_141c91ef0(&DAT_143782758);
}
}   // namespace f4m_142bd0470

// @f4 0x142bd0770
namespace f4m_142bd0770 {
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

// src: STRING "fHUDOpacity" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143782620;

void SettingDestructor_fHUDOpacity()
{
    DAT_143782620 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_143782620);

    FUN_141c91ef0(&DAT_143782620);
}
}   // namespace f4m_142bd0770

// @f4 0x142bd0ab0
namespace f4m_142bd0ab0 {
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
void DestroyNiPtrArray_142bd0ab0() {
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
}   // namespace f4m_142bd0ab0

// @f4 0x142bd0b10
namespace f4m_142bd0b10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd0b10()
{
}
}   // namespace f4m_142bd0b10

// @f4 0x142bd0b20
namespace f4m_142bd0b20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd0b20()
{
}
}   // namespace f4m_142bd0b20

// @f4 0x142bd0b30
namespace f4m_142bd0b30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd0b30()
{
}
}   // namespace f4m_142bd0b30

// @f4 0x142bd0b40
namespace f4m_142bd0b40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd0b40()
{
}
}   // namespace f4m_142bd0b40

// @f4 0x142bd0b50
namespace f4m_142bd0b50 {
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
void DestroyNiPtrArray_142bd0b50() {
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
}   // namespace f4m_142bd0b50

// @f4 0x142bd0bb0
namespace f4m_142bd0bb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd0bb0()
{
}
}   // namespace f4m_142bd0bb0

// @f4 0x142bd0bc0
namespace f4m_142bd0bc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd0bc0()
{
}
}   // namespace f4m_142bd0bc0

// @f4 0x142bd0bd0
namespace f4m_142bd0bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68c28;
void FUN_141b41e60(void *object);

void FUN_142bd0bd0() { FUN_141b41e60(&DAT_145a68c28); }
}   // namespace f4m_142bd0bd0

// @f4 0x142bd0be0
namespace f4m_142bd0be0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a68c08;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bd0be0()
{
    void* rbx = DAT_145a68c08;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145a68c08 = 0;
    }
}
}   // namespace f4m_142bd0be0

// @f4 0x142bd0c40
namespace f4m_142bd0c40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a68c18;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bd0c40()
{
    void* rbx = DAT_145a68c18;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145a68c18 = 0;
    }
}
}   // namespace f4m_142bd0c40

// @f4 0x142bd0d60
namespace f4m_142bd0d60 {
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
void DestroyNiPtrArray_142bd0d60() {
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
}   // namespace f4m_142bd0d60

// @f4 0x142bd0e20
namespace f4m_142bd0e20 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_145a68df0;

void FUN_142bd0e20()
{
    DeleteCriticalSection(&DAT_145a68df0);
}
}   // namespace f4m_142bd0e20

// @f4 0x142bd0e30
namespace f4m_142bd0e30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68d88;
void FUN_141b41e60(void *object);

void FUN_142bd0e30() { FUN_141b41e60(&DAT_145a68d88); }
}   // namespace f4m_142bd0e30

// @f4 0x142bd0e40
namespace f4m_142bd0e40 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern Object* DAT_145a68e80;
extern int DAT_145a68e90;
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);
void FUN_141b427e0(void*);

void FUN_142bd0e40()
{
    Object2* value11 = (Object2*)DAT_145a68e80;
    if (DAT_145a68e80 != 0)
    {
        Object2* value10 = (Object2*)DAT_145a68e80;
        if (DAT_145a68e90 != 0)
        {
            int value = DAT_145a68e90;
            unsigned __int64 cur = (unsigned int)value;
            Object2* cur2 = (Object2*)&DAT_145a68e80->m8;
            void* value9;
            do
            {
                value9 = cur2->m0;
                if (cur2->m0 != 0)
                {
                    void* value8 = cur2->m0;
                    if (cur2->m10 != 0)
                    {
                        void* value4 = cur2->m0;
                        int value5 = cur2->m10;
                        void* cur3 = value4;
                        unsigned __int64 cur4 = (unsigned int)value5;
                        do
                        {
                            FUN_141b427e0(cur3);
                            cur3 = (uint8_t*)cur3 + 0x8;
                            cur4 = cur4 - 1;
                        } while ((cur4) != 0);
                        value8 = cur3;
                    }
                    FUN_141b111f0(cur2);
                    cur2->m10 = 0;
                    value9 = value8;
                }
                FUN_141b10fc0((uint8_t*)cur2 + 0x10);
                FUN_141b11250(cur2);
                cur = cur - 1;
                cur2 = (Object2*)((uint8_t*)cur2 + 0x20);
            } while ((cur) != 0);
            value10 = cur2;
        }
        FUN_141b111f0(&DAT_145a68e80);
        DAT_145a68e90 = 0;
        value11 = value10;
    }
    FUN_141b10fc0(&DAT_145a68e90);
    FUN_141b11250(&DAT_145a68e80);
}
}   // namespace f4m_142bd0e40

// @f4 0x142bd0f10
namespace f4m_142bd0f10 {
extern BSTArrayHeapAllocator DAT_145a68e98;
extern BSTArrayBase DAT_145a68ea8;
void FUN_141b427e0(void* item);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145a68e98: its items (FUN_141b427e0), its block, then the base and allocator.
void FUN_142bd0f10()
{
    char* item = static_cast<char*>(DAT_145a68e98.data);
    if (item) {
        uint32_t count = DAT_145a68ea8.size;
        if (count) {
            size_t n = count;
            do {
                FUN_141b427e0(item);
                item += 0x10;
            } while (--n);
        }
        DAT_145a68e98.Deallocate();
        DAT_145a68ea8.size = 0;
    }
    FUN_141b10fc0(&DAT_145a68ea8);
    FUN_141b11250(&DAT_145a68e98);
}
}   // namespace f4m_142bd0f10

// @f4 0x142bd0f80
namespace f4m_142bd0f80 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a68eb0;
void FUN_140035cb0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bd0f80()
{
    if (DAT_145a68eb0.heap.data) {
        FUN_140035cb0(&DAT_145a68eb0, 0, DAT_145a68eb0.base.size);
        DAT_145a68eb0.heap.Deallocate();
        DAT_145a68eb0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a68eb0.base);
    FUN_141b11250(&DAT_145a68eb0.heap);
}
}   // namespace f4m_142bd0f80

// @f4 0x142bd0fe0
namespace f4m_142bd0fe0 {
extern void* DAT_145a68e60;
extern uint32_t DAT_145a68e68;
extern void* DAT_145a68e70;

void FUN_1420b9c80(void*, void*, void*);

void FUN_142bd0fe0()
{
    const bool isSet = (DAT_145a68e68 >> 6 & 1) != 0;
    if (isSet) {
        FUN_1420b9c80(DAT_145a68e60, &DAT_145a68e60, DAT_145a68e70);
        DAT_145a68e60 = 0;
    }
    DAT_145a68e68 = 0;
}
}   // namespace f4m_142bd0fe0
