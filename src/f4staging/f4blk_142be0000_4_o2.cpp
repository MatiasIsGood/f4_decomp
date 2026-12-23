// src/f4staging/f4blk_142be0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142be4400
namespace f4m_142be4400 {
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
void DestroyNiPtrArray_142be4400() {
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
}   // namespace f4m_142be4400

// @f4 0x142be4460
namespace f4m_142be4460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4460()
{
}
}   // namespace f4m_142be4460

// @f4 0x142be4470
namespace f4m_142be4470 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4470()
{
}
}   // namespace f4m_142be4470

// @f4 0x142be4480
namespace f4m_142be4480 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4480()
{
}
}   // namespace f4m_142be4480

// @f4 0x142be4490
namespace f4m_142be4490 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4490()
{
}
}   // namespace f4m_142be4490

// @f4 0x142be44a0
namespace f4m_142be44a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be44a0()
{
}
}   // namespace f4m_142be44a0

// @f4 0x142be44b0
namespace f4m_142be44b0 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* object);
extern void* DAT_145ac9320;

// Exit-time destructor of a global event object: closes its handle.
void FUN_142be44b0()
{
    CloseHandle(DAT_145ac9320);
}
}   // namespace f4m_142be44b0

// @f4 0x142be44c0
namespace f4m_142be44c0 {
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
void DestroyNiPtrArray_142be44c0() {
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
}   // namespace f4m_142be44c0

// @f4 0x142be4580
namespace f4m_142be4580 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void* DAT_145ac9318;

void FUN_142be4580()
{
    CloseHandle(DAT_145ac9318);
}
}   // namespace f4m_142be4580

// @f4 0x142be4590
namespace f4m_142be4590 {
struct ProcessHandleRef
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long refCount;
};

struct ProcessHandleOwner
{
    unsigned char precedingBases[0x20];
    ProcessHandleRef handleRef;
};

struct ActorProcessEntry
{
    ProcessHandleOwner* actor;
    uint64_t processData;
};

extern BSTArrayHeapAllocator DAT_145ad2780;
extern uint32_t DAT_145ad2790;

void FUN_141b10fc0(uint32_t* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 0x142be4590
void DestroyActorProcessDataA()
{
    ActorProcessEntry* entry = static_cast<ActorProcessEntry*>(DAT_145ad2780.data);
    if (entry != nullptr)
    {
        const uint32_t count = DAT_145ad2790;
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                ProcessHandleOwner* actor = entry->actor;
                if (actor != nullptr)
                {
                    ProcessHandleRef* handle = &actor->handleRef;
                    if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0)
                        handle->DeleteThis();
                }
                ++entry;
            } while (--remaining != 0);
        }
        DAT_145ad2780.Deallocate();
        DAT_145ad2790 = 0;
    }
    FUN_141b10fc0(&DAT_145ad2790);
    FUN_141b11250(&DAT_145ad2780);
}
}   // namespace f4m_142be4590

// @f4 0x142be4620
namespace f4m_142be4620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143797988;
void FUN_140173ae0(void *object);

void FUN_142be4620() { FUN_140173ae0(&DAT_143797988); }
}   // namespace f4m_142be4620

// @f4 0x142be4630
namespace f4m_142be4630 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ad2798;
void FUN_140f1aa00(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142be4630()
{
    if (DAT_145ad2798.heap.data) {
        FUN_140f1aa00(&DAT_145ad2798, 0, DAT_145ad2798.base.size);
        DAT_145ad2798.heap.Deallocate();
        DAT_145ad2798.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145ad2798.base);
    FUN_141b11250(&DAT_145ad2798.heap);
}
}   // namespace f4m_142be4630

// @f4 0x142be4690
namespace f4m_142be4690 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ac8ed8;
void FUN_140f1aa10(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142be4690()
{
    if (DAT_145ac8ed8.heap.data) {
        FUN_140f1aa10(&DAT_145ac8ed8, 0, DAT_145ac8ed8.base.size);
        DAT_145ac8ed8.heap.Deallocate();
        DAT_145ac8ed8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145ac8ed8.base);
    FUN_141b11250(&DAT_145ac8ed8.heap);
}
}   // namespace f4m_142be4690

// @f4 0x142be46f0
namespace f4m_142be46f0 {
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


extern int DAT_145ad27c0;
extern void* DAT_145ad27b0;
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

void FUN_142be46f0()
{
    Object* value7 = (Object*)DAT_145ad27b0;
    if (DAT_145ad27b0 != 0)
    {
        Object* value6 = (Object*)DAT_145ad27b0;
        if (DAT_145ad27c0 != 0)
        {
            void* value = DAT_145ad27b0;
            int value2 = DAT_145ad27c0;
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
        FUN_141b111f0(&DAT_145ad27b0);
        DAT_145ad27c0 = 0;
        value7 = value6;
    }
    FUN_141b10fc0(&DAT_145ad27c0);
    FUN_141b11250(&DAT_145ad27b0);
}
}   // namespace f4m_142be46f0

// @f4 0x142be4970
namespace f4m_142be4970 {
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

// The INI setting "bTaskletActorSceneGraphUpdates:General".
extern SettingT<INISettingCollection> DAT_143797ad8;

// Exit-time destructor of the INI setting "bTaskletActorSceneGraphUpdates:General".  src: STRING "bTaskletActorSceneGraphUpdates:General" (the setting's key)
void DestroyINISetting_bTaskletActorSceneGraphUpdates_General()
{
    DAT_143797ad8.~SettingT();
}
}   // namespace f4m_142be4970

// @f4 0x142be49b0
namespace f4m_142be49b0 {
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

// The INI setting "fClothLODDistanceSqr:Cloth".
extern SettingT<INISettingCollection> DAT_143797b08;

// Exit-time destructor of the INI setting "fClothLODDistanceSqr:Cloth".  src: STRING "fClothLODDistanceSqr:Cloth" (the setting's key)
void DestroyINISetting_fClothLODDistanceSqr_Cloth()
{
    DAT_143797b08.~SettingT();
}
}   // namespace f4m_142be49b0

// @f4 0x142be49f0
namespace f4m_142be49f0 {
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

// The INI setting "fClothTimingBudget:Cloth".
extern SettingT<INISettingCollection> DAT_143797b20;

// Exit-time destructor of the INI setting "fClothTimingBudget:Cloth".  src: STRING "fClothTimingBudget:Cloth" (the setting's key)
void DestroyINISetting_fClothTimingBudget_Cloth()
{
    DAT_143797b20.~SettingT();
}
}   // namespace f4m_142be49f0

// @f4 0x142be4b70
namespace f4m_142be4b70 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d46848[];
extern void* DAT_143797b68;
extern void* DAT_145ad27f8;

void* FUN_142be4b70()
{
    DAT_145ad27f8 = 0;
    DAT_143797b68 = DAT_142d46848;
    return DAT_142d46848;
}
}   // namespace f4m_142be4b70

// @f4 0x142be4b90
namespace f4m_142be4b90 {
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
extern void* DAT_143797b50;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

void FUN_142be4b90()
{
	DAT_143797b50 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143797b50));
	FUN_141c91ef0(&DAT_143797b50);
}
}   // namespace f4m_142be4b90

// @f4 0x142be4bd0
namespace f4m_142be4bd0 {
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
extern void* DAT_143797b38;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

void FUN_142be4bd0()
{
	DAT_143797b38 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143797b38));
	FUN_141c91ef0(&DAT_143797b38);
}
}   // namespace f4m_142be4bd0

// @f4 0x142be4c10
namespace f4m_142be4c10 {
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
void DestroyNiPtrArray_142be4c10() {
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
}   // namespace f4m_142be4c10

// @f4 0x142be4c70
namespace f4m_142be4c70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4c70()
{
}
}   // namespace f4m_142be4c70

// @f4 0x142be4c80
namespace f4m_142be4c80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4c80()
{
}
}   // namespace f4m_142be4c80

// @f4 0x142be4c90
namespace f4m_142be4c90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4c90()
{
}
}   // namespace f4m_142be4c90

// @f4 0x142be4ca0
namespace f4m_142be4ca0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4ca0()
{
}
}   // namespace f4m_142be4ca0

// @f4 0x142be4cb0
namespace f4m_142be4cb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4cb0()
{
}
}   // namespace f4m_142be4cb0

// @f4 0x142be4cc0
namespace f4m_142be4cc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4cc0()
{
}
}   // namespace f4m_142be4cc0

// @f4 0x142be4cd0
namespace f4m_142be4cd0 {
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
void FUN_142be4cd0()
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
}   // namespace f4m_142be4cd0

// @f4 0x142be4d30
namespace f4m_142be4d30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4d30()
{
}
}   // namespace f4m_142be4d30

// @f4 0x142be4d40
namespace f4m_142be4d40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4d40()
{
}
}   // namespace f4m_142be4d40

// @f4 0x142be4d50
namespace f4m_142be4d50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4d50()
{
}
}   // namespace f4m_142be4d50

// @f4 0x142be4d60
namespace f4m_142be4d60 {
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
void DestroyNiPtrArray_142be4d60() {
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
}   // namespace f4m_142be4d60

// @f4 0x142be4dc0
namespace f4m_142be4dc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4dc0()
{
}
}   // namespace f4m_142be4dc0

// @f4 0x142be4dd0
namespace f4m_142be4dd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4dd0()
{
}
}   // namespace f4m_142be4dd0

// @f4 0x142be4de0
namespace f4m_142be4de0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4de0()
{
}
}   // namespace f4m_142be4de0

// @f4 0x142be4df0
namespace f4m_142be4df0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4df0()
{
}
}   // namespace f4m_142be4df0

// @f4 0x142be4e00
namespace f4m_142be4e00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d47050;
extern void* DAT_145ad28b8;

void FUN_142be4e00()
{
    DAT_145ad28b8 = &DAT_142d47050;
}
}   // namespace f4m_142be4e00

// @f4 0x142be4e10
namespace f4m_142be4e10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d47050;
extern void* DAT_145ad28c0;

void FUN_142be4e10()
{
    DAT_145ad28c0 = &DAT_142d47050;
}
}   // namespace f4m_142be4e10

// @f4 0x142be4f20
namespace f4m_142be4f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad2908;
void FUN_140f23850(void *object);

void FUN_142be4f20() { FUN_140f23850(&DAT_145ad2908); }
}   // namespace f4m_142be4f20

// @f4 0x142be4f30
namespace f4m_142be4f30 {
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
void FUN_142be4f30()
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
}   // namespace f4m_142be4f30

// @f4 0x142be4f90
namespace f4m_142be4f90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4f90()
{
}
}   // namespace f4m_142be4f90

// @f4 0x142be4fa0
namespace f4m_142be4fa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4fa0()
{
}
}   // namespace f4m_142be4fa0

// @f4 0x142be4fb0
namespace f4m_142be4fb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be4fb0()
{
}
}   // namespace f4m_142be4fb0

// @f4 0x142be4fc0
namespace f4m_142be4fc0 {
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
void DestroyNiPtrArray_142be4fc0() {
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
}   // namespace f4m_142be4fc0
