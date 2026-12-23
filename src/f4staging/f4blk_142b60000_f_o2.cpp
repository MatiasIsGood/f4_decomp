// src/f4staging/f4blk_142b60000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142b6f0e0
namespace f4m_142b6f0e0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_1405f3690(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1459db138;
extern ElementArray DAT_1459db120;
extern ElementArray DAT_1459db108;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_1405f3690(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142b6f0e0() {
    DestroyArray(&DAT_1459db138);
    DestroyArray(&DAT_1459db120);
    DestroyArray(&DAT_1459db108);
}
}   // namespace f4m_142b6f0e0

// @f4 0x142b6f240
namespace f4m_142b6f240 {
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
void DestroyNiPtrArray_142b6f240() {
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
}   // namespace f4m_142b6f240

// @f4 0x142b6f2a0
namespace f4m_142b6f2a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f2a0()
{
}
}   // namespace f4m_142b6f2a0

// @f4 0x142b6f2b0
namespace f4m_142b6f2b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f2b0()
{
}
}   // namespace f4m_142b6f2b0

// @f4 0x142b6f2c0
namespace f4m_142b6f2c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f2c0()
{
}
}   // namespace f4m_142b6f2c0

// @f4 0x142b6f2d0
namespace f4m_142b6f2d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459db198;
void FUN_141b41e60(void *object);

void FUN_142b6f2d0() { FUN_141b41e60(&DAT_1459db198); }
}   // namespace f4m_142b6f2d0

// @f4 0x142b6f2e0
namespace f4m_142b6f2e0 {
struct MemoryPool;

void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);

extern MemoryPool DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_1459db188;

void FUN_142b6f2e0()
{
    void* object = DAT_1459db188;
    if (object != NULL)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        DAT_1459db188 = NULL;
    }
}
}   // namespace f4m_142b6f2e0

// @f4 0x142b6f340
namespace f4m_142b6f340 {
extern unsigned char DAT_142cbbd30[];
extern void* DAT_1459db1a0;

void FUN_140434490(void* object);
void FUN_140434360(void* object);

void FUN_142b6f340()
{
    DAT_1459db1a0 = DAT_142cbbd30;
    FUN_140434490(&DAT_1459db1a0);
    FUN_140434360(&DAT_1459db1a0);
}
}   // namespace f4m_142b6f340

// @f4 0x142b6f370
namespace f4m_142b6f370 {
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
void DestroyNiPtrArray_142b6f370() {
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
}   // namespace f4m_142b6f370

// @f4 0x142b6f3d0
namespace f4m_142b6f3d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f3d0()
{
}
}   // namespace f4m_142b6f3d0

// @f4 0x142b6f3e0
namespace f4m_142b6f3e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f3e0()
{
}
}   // namespace f4m_142b6f3e0

// @f4 0x142b6f3f0
namespace f4m_142b6f3f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f3f0()
{
}
}   // namespace f4m_142b6f3f0

// @f4 0x142b6f400
namespace f4m_142b6f400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f400()
{
}
}   // namespace f4m_142b6f400

// @f4 0x142b6f410
namespace f4m_142b6f410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f410()
{
}
}   // namespace f4m_142b6f410

// @f4 0x142b6f420
namespace f4m_142b6f420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f420()
{
}
}   // namespace f4m_142b6f420

// @f4 0x142b6f430
namespace f4m_142b6f430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143715fc8;
void FUN_14060cee0(void *object);

void FUN_142b6f430() { FUN_14060cee0(&DAT_143715fc8); }
}   // namespace f4m_142b6f430

// @f4 0x142b6f440
namespace f4m_142b6f440 {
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
void FUN_142b6f440()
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
}   // namespace f4m_142b6f440

// @f4 0x142b6f4a0
namespace f4m_142b6f4a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f4a0()
{
}
}   // namespace f4m_142b6f4a0

// @f4 0x142b6f4b0
namespace f4m_142b6f4b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f4b0()
{
}
}   // namespace f4m_142b6f4b0

// @f4 0x142b6f4c0
namespace f4m_142b6f4c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f4c0()
{
}
}   // namespace f4m_142b6f4c0

// @f4 0x142b6f4d0
namespace f4m_142b6f4d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f4d0()
{
}
}   // namespace f4m_142b6f4d0

// @f4 0x142b6f4e0
namespace f4m_142b6f4e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f4e0()
{
}
}   // namespace f4m_142b6f4e0

// @f4 0x142b6f4f0
namespace f4m_142b6f4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f4f0()
{
}
}   // namespace f4m_142b6f4f0

// @f4 0x142b6f500
namespace f4m_142b6f500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459db3d0;
void FUN_141b41e60(void *object);

void FUN_142b6f500() { FUN_141b41e60(&DAT_1459db3d0); }
}   // namespace f4m_142b6f500

// @f4 0x142b6f510
namespace f4m_142b6f510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459db328;
void FUN_1402d1cf0(void *object);

void FUN_142b6f510() { FUN_1402d1cf0(&DAT_1459db328); }
}   // namespace f4m_142b6f510

// @f4 0x142b6f520
namespace f4m_142b6f520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459db360;
void FUN_1402d1cf0(void *object);

void FUN_142b6f520() { FUN_1402d1cf0(&DAT_1459db360); }
}   // namespace f4m_142b6f520

// @f4 0x142b6f530
namespace f4m_142b6f530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459db280;
void FUN_1402d1cf0(void *object);

void FUN_142b6f530() { FUN_1402d1cf0(&DAT_1459db280); }
}   // namespace f4m_142b6f530

// @f4 0x142b6f540
namespace f4m_142b6f540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459db2b8;
void FUN_1402d1cf0(void *object);

void FUN_142b6f540() { FUN_1402d1cf0(&DAT_1459db2b8); }
}   // namespace f4m_142b6f540

// @f4 0x142b6f550
namespace f4m_142b6f550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459db2f0;
void FUN_1402d1cf0(void *object);

void FUN_142b6f550() { FUN_1402d1cf0(&DAT_1459db2f0); }
}   // namespace f4m_142b6f550

// @f4 0x142b6f560
namespace f4m_142b6f560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459db398;
void FUN_1402d1cf0(void *object);

void FUN_142b6f560() { FUN_1402d1cf0(&DAT_1459db398); }
}   // namespace f4m_142b6f560

// @f4 0x142b6f570
namespace f4m_142b6f570 {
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

// The INI setting "bValidateStanceData:Animation".
extern SettingT<INISettingCollection> DAT_143715ff0;

// Exit-time destructor of the INI setting "bValidateStanceData:Animation".  src: STRING "bValidateStanceData:Animation" (the setting's key)
void DestroyINISetting_bValidateStanceData_Animation()
{
    DAT_143715ff0.~SettingT();
}
}   // namespace f4m_142b6f570

// @f4 0x142b6f6e0
namespace f4m_142b6f6e0 {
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
void DestroyNiPtrArray_142b6f6e0() {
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
}   // namespace f4m_142b6f6e0

// @f4 0x142b6f740
namespace f4m_142b6f740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f740()
{
}
}   // namespace f4m_142b6f740

// @f4 0x142b6f750
namespace f4m_142b6f750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f750()
{
}
}   // namespace f4m_142b6f750

// @f4 0x142b6f760
namespace f4m_142b6f760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f760()
{
}
}   // namespace f4m_142b6f760

// @f4 0x142b6f770
namespace f4m_142b6f770 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "iStandardEmotionValue" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143716230;

void SettingDestructor_iStandardEmotionValue()
{
    DAT_143716230 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143716230);

    FUN_141c91ef0(&DAT_143716230);
}
}   // namespace f4m_142b6f770

// @f4 0x142b6f7b0
namespace f4m_142b6f7b0 {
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

// The INI setting "sFileTypeFUZ:Voice".
extern SettingT<INISettingCollection> DAT_143716218;

// Exit-time destructor of the INI setting "sFileTypeFUZ:Voice".  src: STRING "sFileTypeFUZ:Voice" (the setting's key)
void DestroyINISetting_sFileTypeFUZ_Voice()
{
    DAT_143716218.~SettingT();
}
}   // namespace f4m_142b6f7b0

// @f4 0x142b6f7f0
namespace f4m_142b6f7f0 {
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

// The INI setting "sFileTypeGame:Voice".
extern SettingT<INISettingCollection> DAT_1437161b8;

// Exit-time destructor of the INI setting "sFileTypeGame:Voice".  src: STRING "sFileTypeGame:Voice" (the setting's key)
void DestroyINISetting_sFileTypeGame_Voice()
{
    DAT_1437161b8.~SettingT();
}
}   // namespace f4m_142b6f7f0

// @f4 0x142b6f830
namespace f4m_142b6f830 {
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

// The INI setting "sFileTypeLTF:Voice".
extern SettingT<INISettingCollection> DAT_143716200;

// Exit-time destructor of the INI setting "sFileTypeLTF:Voice".  src: STRING "sFileTypeLTF:Voice" (the setting's key)
void DestroyINISetting_sFileTypeLTF_Voice()
{
    DAT_143716200.~SettingT();
}
}   // namespace f4m_142b6f830

// @f4 0x142b6f870
namespace f4m_142b6f870 {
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

// The INI setting "sFileTypeLip:Voice".
extern SettingT<INISettingCollection> DAT_1437161e8;

// Exit-time destructor of the INI setting "sFileTypeLip:Voice".  src: STRING "sFileTypeLip:Voice" (the setting's key)
void DestroyINISetting_sFileTypeLip_Voice()
{
    DAT_1437161e8.~SettingT();
}
}   // namespace f4m_142b6f870

// @f4 0x142b6f8b0
namespace f4m_142b6f8b0 {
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

// The INI setting "sFileTypeSource:Voice".
extern SettingT<INISettingCollection> DAT_1437161d0;

// Exit-time destructor of the INI setting "sFileTypeSource:Voice".  src: STRING "sFileTypeSource:Voice" (the setting's key)
void DestroyINISetting_sFileTypeSource_Voice()
{
    DAT_1437161d0.~SettingT();
}
}   // namespace f4m_142b6f8b0

// @f4 0x142b6f8f0
namespace f4m_142b6f8f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437162e0;
void FUN_140615c40(void *object);

void FUN_142b6f8f0() { FUN_140615c40(&DAT_1437162e0); }
}   // namespace f4m_142b6f8f0

// @f4 0x142b6f900
namespace f4m_142b6f900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437162b0;
void FUN_140615c40(void *object);

void FUN_142b6f900() { FUN_140615c40(&DAT_1437162b0); }
}   // namespace f4m_142b6f900

// @f4 0x142b6f910
namespace f4m_142b6f910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143716250;
void FUN_140615d00(void *object);

void FUN_142b6f910() { FUN_140615d00(&DAT_143716250); }
}   // namespace f4m_142b6f910

// @f4 0x142b6f920
namespace f4m_142b6f920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143716340;
void FUN_140615e80(void *object);

void FUN_142b6f920() { FUN_140615e80(&DAT_143716340); }
}   // namespace f4m_142b6f920

// @f4 0x142b6f930
namespace f4m_142b6f930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143716310;
void FUN_140615e80(void *object);

void FUN_142b6f930() { FUN_140615e80(&DAT_143716310); }
}   // namespace f4m_142b6f930

// @f4 0x142b6f940
namespace f4m_142b6f940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143716280;
void FUN_140615f40(void *object);

void FUN_142b6f940() { FUN_140615f40(&DAT_143716280); }
}   // namespace f4m_142b6f940

// @f4 0x142b6f950
namespace f4m_142b6f950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143716370;
void FUN_140615dc0(void *object);

void FUN_142b6f950() { FUN_140615dc0(&DAT_143716370); }
}   // namespace f4m_142b6f950

// @f4 0x142b6f960
namespace f4m_142b6f960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437177c8;
void FUN_14061d640(void *object);

void FUN_142b6f960() { FUN_14061d640(&DAT_1437177c8); }
}   // namespace f4m_142b6f960

// @f4 0x142b6f970
namespace f4m_142b6f970 {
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
void DestroyNiPtrArray_142b6f970() {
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
}   // namespace f4m_142b6f970

// @f4 0x142b6f9d0
namespace f4m_142b6f9d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f9d0()
{
}
}   // namespace f4m_142b6f9d0

// @f4 0x142b6f9e0
namespace f4m_142b6f9e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f9e0()
{
}
}   // namespace f4m_142b6f9e0

// @f4 0x142b6f9f0
namespace f4m_142b6f9f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6f9f0()
{
}
}   // namespace f4m_142b6f9f0

// @f4 0x142b6fa00
namespace f4m_142b6fa00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6fa00()
{
}
}   // namespace f4m_142b6fa00

// @f4 0x142b6fa10
namespace f4m_142b6fa10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6fa10()
{
}
}   // namespace f4m_142b6fa10

// @f4 0x142b6fa20
namespace f4m_142b6fa20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437178c8;
void FUN_14061d580(void *object);

void FUN_142b6fa20() { FUN_14061d580(&DAT_1437178c8); }
}   // namespace f4m_142b6fa20

// @f4 0x142b6fa70
namespace f4m_142b6fa70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459db4b0;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142b6fa70()
{
    void* rbx = DAT_1459db4b0;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_1459db4b0 = 0;
    }
}
}   // namespace f4m_142b6fa70

// @f4 0x142b6fad0
namespace f4m_142b6fad0 {
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_1459db4c0;

// Returns the global block to the memory pool and clears the pointer.
void FUN_142b6fad0()
{
    void* block = DAT_1459db4c0;
    if (block) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, block, 0);
        DAT_1459db4c0 = 0;
    }
}
}   // namespace f4m_142b6fad0

// @f4 0x142b6fb30
namespace f4m_142b6fb30 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sDefaultPlayerAddressDisplayMiss" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143717890;

void SettingDestructor_sDefaultPlayerAddressDisplayMiss()
{
    DAT_143717890 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143717890);

    FUN_141c91ef0(&DAT_143717890);
}
}   // namespace f4m_142b6fb30

// @f4 0x142b6fb70
namespace f4m_142b6fb70 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sDefaultPlayerAddressDisplayMr" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143717860;

void SettingDestructor_sDefaultPlayerAddressDisplayMr()
{
    DAT_143717860 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143717860);

    FUN_141c91ef0(&DAT_143717860);
}
}   // namespace f4m_142b6fb70

// @f4 0x142b6fbb0
namespace f4m_142b6fbb0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sDefaultPlayerAddressFileMiss" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437178a8;

void SettingDestructor_sDefaultPlayerAddressFileMiss()
{
    DAT_1437178a8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1437178a8);

    FUN_141c91ef0(&DAT_1437178a8);
}
}   // namespace f4m_142b6fbb0

// @f4 0x142b6fbf0
namespace f4m_142b6fbf0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sDefaultPlayerAddressFileMr" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143717878;

void SettingDestructor_sDefaultPlayerAddressFileMr()
{
    DAT_143717878 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143717878);

    FUN_141c91ef0(&DAT_143717878);
}
}   // namespace f4m_142b6fbf0

// @f4 0x142b6fca0
namespace f4m_142b6fca0 {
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
void FUN_142b6fca0()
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
}   // namespace f4m_142b6fca0

// @f4 0x142b6fd00
namespace f4m_142b6fd00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6fd00()
{
}
}   // namespace f4m_142b6fd00

// @f4 0x142b6fd10
namespace f4m_142b6fd10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6fd10()
{
}
}   // namespace f4m_142b6fd10

// @f4 0x142b6fd20
namespace f4m_142b6fd20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6fd20()
{
}
}   // namespace f4m_142b6fd20

// @f4 0x142b6fd30
namespace f4m_142b6fd30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459db518;
void FUN_141b41e60(void *object);

void FUN_142b6fd30() { FUN_141b41e60(&DAT_1459db518); }
}   // namespace f4m_142b6fd30

// @f4 0x142b6fd40
namespace f4m_142b6fd40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717c20;
void FUN_140628880(void *object);

void FUN_142b6fd40() { FUN_140628880(&DAT_143717c20); }
}   // namespace f4m_142b6fd40

// @f4 0x142b6fd50
namespace f4m_142b6fd50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717b30;
void FUN_140628880(void *object);

void FUN_142b6fd50() { FUN_140628880(&DAT_143717b30); }
}   // namespace f4m_142b6fd50

// @f4 0x142b6fd60
namespace f4m_142b6fd60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717a70;
void FUN_140628a00(void *object);

void FUN_142b6fd60() { FUN_140628a00(&DAT_143717a70); }
}   // namespace f4m_142b6fd60

// @f4 0x142b6fd70
namespace f4m_142b6fd70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717bf0;
void FUN_140628ea0(void *object);

void FUN_142b6fd70() { FUN_140628ea0(&DAT_143717bf0); }
}   // namespace f4m_142b6fd70

// @f4 0x142b6fd80
namespace f4m_142b6fd80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717bc0;
void FUN_140628940(void *object);

void FUN_142b6fd80() { FUN_140628940(&DAT_143717bc0); }
}   // namespace f4m_142b6fd80

// @f4 0x142b6fd90
namespace f4m_142b6fd90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717aa0;
void FUN_140628dc0(void *object);

void FUN_142b6fd90() { FUN_140628dc0(&DAT_143717aa0); }
}   // namespace f4m_142b6fd90

// @f4 0x142b6fda0
namespace f4m_142b6fda0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717b60;
void FUN_140628c40(void *object);

void FUN_142b6fda0() { FUN_140628c40(&DAT_143717b60); }
}   // namespace f4m_142b6fda0

// @f4 0x142b6fdb0
namespace f4m_142b6fdb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717b00;
void FUN_140628d00(void *object);

void FUN_142b6fdb0() { FUN_140628d00(&DAT_143717b00); }
}   // namespace f4m_142b6fdb0

// @f4 0x142b6fdc0
namespace f4m_142b6fdc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717c80;
void FUN_140628ac0(void *object);

void FUN_142b6fdc0() { FUN_140628ac0(&DAT_143717c80); }
}   // namespace f4m_142b6fdc0

// @f4 0x142b6fdd0
namespace f4m_142b6fdd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717ad0;
void FUN_140628b80(void *object);

void FUN_142b6fdd0() { FUN_140628b80(&DAT_143717ad0); }
}   // namespace f4m_142b6fdd0

// @f4 0x142b6fde0
namespace f4m_142b6fde0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717c50;
void FUN_140628f80(void *object);

void FUN_142b6fde0() { FUN_140628f80(&DAT_143717c50); }
}   // namespace f4m_142b6fde0

// @f4 0x142b6fdf0
namespace f4m_142b6fdf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717b90;
void FUN_140629040(void *object);

void FUN_142b6fdf0() { FUN_140629040(&DAT_143717b90); }
}   // namespace f4m_142b6fdf0
