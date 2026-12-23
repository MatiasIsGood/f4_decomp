// src/f4staging/f4blk_142bd0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bde290
namespace f4m_142bde290 {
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

// The INI setting "fNotVisibleNavmeshMoveDist:Actor".
extern SettingT<INISettingCollection> DAT_143792bd8;

// Exit-time destructor of the INI setting "fNotVisibleNavmeshMoveDist:Actor".  src: STRING "fNotVisibleNavmeshMoveDist:Actor" (the setting's key)
void DestroyINISetting_fNotVisibleNavmeshMoveDist_Actor()
{
    DAT_143792bd8.~SettingT();
}
}   // namespace f4m_142bde290

// @f4 0x142bde490
namespace f4m_142bde490 {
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

// The INI setting "fUpdateDelaySecondsMin:HeadTracking".
extern SettingT<INISettingCollection> DAT_143792998;

// Exit-time destructor of the INI setting "fUpdateDelaySecondsMin:HeadTracking".  src: STRING "fUpdateDelaySecondsMin:HeadTracking" (the setting's key)
void DestroyINISetting_fUpdateDelaySecondsMin_HeadTracking()
{
    DAT_143792998.~SettingT();
}
}   // namespace f4m_142bde490

// @f4 0x142bde4d0
namespace f4m_142bde4d0 {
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

// The INI setting "fVisibleNavmeshMoveDist:Actor".
extern SettingT<INISettingCollection> DAT_143792bf0;

// Exit-time destructor of the INI setting "fVisibleNavmeshMoveDist:Actor".  src: STRING "fVisibleNavmeshMoveDist:Actor" (the setting's key)
void DestroyINISetting_fVisibleNavmeshMoveDist_Actor()
{
    DAT_143792bf0.~SettingT();
}
}   // namespace f4m_142bde4d0

// @f4 0x142bde510
namespace f4m_142bde510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac6b30;
void FUN_141b41e60(void *object);

void FUN_142bde510() { FUN_141b41e60(&DAT_145ac6b30); }
}   // namespace f4m_142bde510

// @f4 0x142bde520
namespace f4m_142bde520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac6b58;
void FUN_141b41e60(void *object);

void FUN_142bde520() { FUN_141b41e60(&DAT_145ac6b58); }
}   // namespace f4m_142bde520

// @f4 0x142bde5b0
namespace f4m_142bde5b0 {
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

// The INI setting "iMaxHiPerfCombatCount:Combat".
extern SettingT<INISettingCollection> DAT_143792800;

// Exit-time destructor of the INI setting "iMaxHiPerfCombatCount:Combat".  src: STRING "iMaxHiPerfCombatCount:Combat" (the setting's key)
void DestroyINISetting_iMaxHiPerfCombatCount_Combat()
{
    DAT_143792800.~SettingT();
}
}   // namespace f4m_142bde5b0

// @f4 0x142bde5f0
namespace f4m_142bde5f0 {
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

// The INI setting "iMinBonesForForceMinimalBoneUpdate:Animation".
extern SettingT<INISettingCollection> DAT_143792b30;

// Exit-time destructor of the INI setting "iMinBonesForForceMinimalBoneUpdate:Animation".  src: STRING "iMinBonesForForceMinimalBoneUpdate:Animation" (the setting's key)
void DestroyINISetting_iMinBonesForForceMinimalBoneUpdate_Animation()
{
    DAT_143792b30.~SettingT();
}
}   // namespace f4m_142bde5f0

// @f4 0x142bde630
namespace f4m_142bde630 {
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

// The INI setting "iMinBonesToGenerateWhileSitting:Animation".
extern SettingT<INISettingCollection> DAT_143792b18;

// Exit-time destructor of the INI setting "iMinBonesToGenerateWhileSitting:Animation".  src: STRING "iMinBonesToGenerateWhileSitting:Animation" (the setting's key)
void DestroyINISetting_iMinBonesToGenerateWhileSitting_Animation()
{
    DAT_143792b18.~SettingT();
}
}   // namespace f4m_142bde630

// @f4 0x142bde6f0
namespace f4m_142bde6f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac6ad0;
void FUN_141b41e60(void *object);

void FUN_142bde6f0() { FUN_141b41e60(&DAT_145ac6ad0); }
}   // namespace f4m_142bde6f0

// @f4 0x142bde700
namespace f4m_142bde700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac6ae0;
void FUN_141b41e60(void *object);

void FUN_142bde700() { FUN_141b41e60(&DAT_145ac6ae0); }
}   // namespace f4m_142bde700

// @f4 0x142bde710
namespace f4m_142bde710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac6ae8;
void FUN_141b41e60(void *object);

void FUN_142bde710() { FUN_141b41e60(&DAT_145ac6ae8); }
}   // namespace f4m_142bde710

// @f4 0x142bde720
namespace f4m_142bde720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac6b50;
void FUN_141b41e60(void *object);

void FUN_142bde720() { FUN_141b41e60(&DAT_145ac6b50); }
}   // namespace f4m_142bde720

// @f4 0x142bde730
namespace f4m_142bde730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac6b48;
void FUN_141b41e60(void *object);

void FUN_142bde730() { FUN_141b41e60(&DAT_145ac6b48); }
}   // namespace f4m_142bde730

// @f4 0x142bde7c0
namespace f4m_142bde7c0 {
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
void DestroyNiPtrArray_142bde7c0() {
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
}   // namespace f4m_142bde7c0

// @f4 0x142bde820
namespace f4m_142bde820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bde820()
{
}
}   // namespace f4m_142bde820

// @f4 0x142bde830
namespace f4m_142bde830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bde830()
{
}
}   // namespace f4m_142bde830

// @f4 0x142bde840
namespace f4m_142bde840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bde840()
{
}
}   // namespace f4m_142bde840

// @f4 0x142bde850
namespace f4m_142bde850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bde850()
{
}
}   // namespace f4m_142bde850

// @f4 0x142bde860
namespace f4m_142bde860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143794518;
void FUN_140173ae0(void *object);

void FUN_142bde860() { FUN_140173ae0(&DAT_143794518); }
}   // namespace f4m_142bde860

// @f4 0x142bde8b0
namespace f4m_142bde8b0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140dfbf10(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac6fd8;
extern ElementArray DAT_145ac6fc0;
extern ElementArray DAT_145ac6fa8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140dfbf10(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142bde8b0() {
    DestroyArray(&DAT_145ac6fd8);
    DestroyArray(&DAT_145ac6fc0);
    DestroyArray(&DAT_145ac6fa8);
}
}   // namespace f4m_142bde8b0

// @f4 0x142bde9a0
namespace f4m_142bde9a0 {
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
void FUN_142bde9a0()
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
}   // namespace f4m_142bde9a0

// @f4 0x142bdea00
namespace f4m_142bdea00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdea00()
{
}
}   // namespace f4m_142bdea00

// @f4 0x142bdea10
namespace f4m_142bdea10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdea10()
{
}
}   // namespace f4m_142bdea10

// @f4 0x142bdea20
namespace f4m_142bdea20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdea20()
{
}
}   // namespace f4m_142bdea20

// @f4 0x142bdea30
namespace f4m_142bdea30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdea30()
{
}
}   // namespace f4m_142bdea30

// @f4 0x142bdea40
namespace f4m_142bdea40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdea40()
{
}
}   // namespace f4m_142bdea40

// @f4 0x142bdea50
namespace f4m_142bdea50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdea50()
{
}
}   // namespace f4m_142bdea50

// @f4 0x142bdeae0
namespace f4m_142bdeae0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140e0d6a0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac7088;
extern ElementArray DAT_145ac7070;
extern ElementArray DAT_145ac7058;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140e0d6a0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142bdeae0() {
    DestroyArray(&DAT_145ac7088);
    DestroyArray(&DAT_145ac7070);
    DestroyArray(&DAT_145ac7058);
}
}   // namespace f4m_142bdeae0

// @f4 0x142bdebd0
namespace f4m_142bdebd0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140e0d6b0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac70e8;
extern ElementArray DAT_145ac70d0;
extern ElementArray DAT_145ac70b8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140e0d6b0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142bdebd0() {
    DestroyArray(&DAT_145ac70e8);
    DestroyArray(&DAT_145ac70d0);
    DestroyArray(&DAT_145ac70b8);
}
}   // namespace f4m_142bdebd0

// @f4 0x142bdecc0
namespace f4m_142bdecc0 {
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
void FUN_142bdecc0()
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
}   // namespace f4m_142bdecc0

// @f4 0x142bded20
namespace f4m_142bded20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bded20()
{
}
}   // namespace f4m_142bded20

// @f4 0x142bded30
namespace f4m_142bded30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bded30()
{
}
}   // namespace f4m_142bded30

// @f4 0x142bded40
namespace f4m_142bded40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bded40()
{
}
}   // namespace f4m_142bded40

// @f4 0x142bded50
namespace f4m_142bded50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bded50()
{
}
}   // namespace f4m_142bded50

// @f4 0x142bded60
namespace f4m_142bded60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bded60()
{
}
}   // namespace f4m_142bded60

// @f4 0x142bded70
namespace f4m_142bded70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bded70()
{
}
}   // namespace f4m_142bded70

// @f4 0x142bded80
namespace f4m_142bded80 {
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
void DestroyNiPtrArray_142bded80() {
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
}   // namespace f4m_142bded80

// @f4 0x142bdede0
namespace f4m_142bdede0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdede0()
{
}
}   // namespace f4m_142bdede0

// @f4 0x142bdedf0
namespace f4m_142bdedf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdedf0()
{
}
}   // namespace f4m_142bdedf0

// @f4 0x142bdee00
namespace f4m_142bdee00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdee00()
{
}
}   // namespace f4m_142bdee00

// @f4 0x142bdee10
namespace f4m_142bdee10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdee10()
{
}
}   // namespace f4m_142bdee10

// @f4 0x142bdee20
namespace f4m_142bdee20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437946f8;
void FUN_140173ae0(void *object);

void FUN_142bdee20() { FUN_140173ae0(&DAT_1437946f8); }
}   // namespace f4m_142bdee20

// @f4 0x142bdee30
namespace f4m_142bdee30 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140e1a370(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac7208;
extern ElementArray DAT_145ac71f0;
extern ElementArray DAT_145ac71d8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140e1a370(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142bdee30() {
    DestroyArray(&DAT_145ac7208);
    DestroyArray(&DAT_145ac71f0);
    DestroyArray(&DAT_145ac71d8);
}
}   // namespace f4m_142bdee30

// @f4 0x142bdef20
namespace f4m_142bdef20 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

extern ArrayStorage DAT_145ac7268;
extern uint32_t DAT_145ac7278;
extern ArrayStorage DAT_145ac7250;
extern uint32_t DAT_145ac7260;
extern ArrayStorage DAT_145ac7238;
extern uint32_t DAT_145ac7248;

void FUN_140e1a380(ArrayStorage* storage, uint32_t first, uint32_t count);
void FUN_141b111f0(ArrayStorage* storage);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(ArrayStorage* storage);

inline void DestroyArray(ArrayStorage& storage, uint32_t& count)
{
    if (storage.entries)
    {
        FUN_140e1a380(&storage, 0, count);
        FUN_141b111f0(&storage);
        count = 0;
    }
    FUN_141b10fc0(&count);
    FUN_141b11250(&storage);
}

void FUN_142bdef20()
{
    DestroyArray(DAT_145ac7268, DAT_145ac7278);
    DestroyArray(DAT_145ac7250, DAT_145ac7260);
    DestroyArray(DAT_145ac7238, DAT_145ac7248);
}
}   // namespace f4m_142bdef20
