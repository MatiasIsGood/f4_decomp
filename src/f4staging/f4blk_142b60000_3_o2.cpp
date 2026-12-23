// src/f4staging/f4blk_142b60000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x142b63020
namespace f4m_142b63020 {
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

// src: STRING "sRankSuffix01" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e2008;

void SettingDestructor_sRankSuffix01()
{
    DAT_1436e2008 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e2008);

    FUN_141c91ef0(&DAT_1436e2008);
}
}   // namespace f4m_142b63020

// @f4 0x142b63060
namespace f4m_142b63060 {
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

// src: STRING "sRankSuffix02" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e2020;

void SettingDestructor_sRankSuffix02()
{
    DAT_1436e2020 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e2020);

    FUN_141c91ef0(&DAT_1436e2020);
}
}   // namespace f4m_142b63060

// @f4 0x142b630a0
namespace f4m_142b630a0 {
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

// src: STRING "sRankSuffix03" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e2038;

void SettingDestructor_sRankSuffix03()
{
    DAT_1436e2038 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e2038);

    FUN_141c91ef0(&DAT_1436e2038);
}
}   // namespace f4m_142b630a0

// @f4 0x142b630e0
namespace f4m_142b630e0 {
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

// src: STRING "sRankSuffix04" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e2050;

void SettingDestructor_sRankSuffix04()
{
    DAT_1436e2050 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e2050);

    FUN_141c91ef0(&DAT_1436e2050);
}
}   // namespace f4m_142b630e0

// @f4 0x142b63120
namespace f4m_142b63120 {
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

// src: STRING "sRankSuffix05" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e2068;

void SettingDestructor_sRankSuffix05()
{
    DAT_1436e2068 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e2068);

    FUN_141c91ef0(&DAT_1436e2068);
}
}   // namespace f4m_142b63120

// @f4 0x142b63160
namespace f4m_142b63160 {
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

// src: STRING "sRankSuffix06" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e2080;

void SettingDestructor_sRankSuffix06()
{
    DAT_1436e2080 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e2080);

    FUN_141c91ef0(&DAT_1436e2080);
}
}   // namespace f4m_142b63160

// @f4 0x142b631a0
namespace f4m_142b631a0 {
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

// src: STRING "sRankSuffix07" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e2098;

void SettingDestructor_sRankSuffix07()
{
    DAT_1436e2098 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e2098);

    FUN_141c91ef0(&DAT_1436e2098);
}
}   // namespace f4m_142b631a0

// @f4 0x142b631e0
namespace f4m_142b631e0 {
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

// src: STRING "sRankSuffix08" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e20b0;

void SettingDestructor_sRankSuffix08()
{
    DAT_1436e20b0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e20b0);

    FUN_141c91ef0(&DAT_1436e20b0);
}
}   // namespace f4m_142b631e0

// @f4 0x142b63220
namespace f4m_142b63220 {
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

// src: STRING "sRankSuffix09" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e20c8;

void SettingDestructor_sRankSuffix09()
{
    DAT_1436e20c8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e20c8);

    FUN_141c91ef0(&DAT_1436e20c8);
}
}   // namespace f4m_142b63220

// @f4 0x142b63260
namespace f4m_142b63260 {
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

// src: STRING "sRankSuffix10" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e20e0;

void SettingDestructor_sRankSuffix10()
{
    DAT_1436e20e0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e20e0);

    FUN_141c91ef0(&DAT_1436e20e0);
}
}   // namespace f4m_142b63260

// @f4 0x142b632a0
namespace f4m_142b632a0 {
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

// src: STRING "sRankSuffixXX" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e20f8;

void SettingDestructor_sRankSuffixXX()
{
    DAT_1436e20f8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e20f8);

    FUN_141c91ef0(&DAT_1436e20f8);
}
}   // namespace f4m_142b632a0

// @f4 0x142b632e0
namespace f4m_142b632e0 {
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
void DestroyNiPtrArray_142b632e0() {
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
}   // namespace f4m_142b632e0

// @f4 0x142b63400
namespace f4m_142b63400 {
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
void FUN_142b63400()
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
}   // namespace f4m_142b63400

// @f4 0x142b63490
namespace f4m_142b63490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e30b0;
void FUN_1402d1cf0(void *object);

void FUN_142b63490() { FUN_1402d1cf0(&DAT_1458e30b0); }
}   // namespace f4m_142b63490

// @f4 0x142b63610
namespace f4m_142b63610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63610()
{
}
}   // namespace f4m_142b63610

// @f4 0x142b63620
namespace f4m_142b63620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63620()
{
}
}   // namespace f4m_142b63620

// @f4 0x142b63630
namespace f4m_142b63630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63630()
{
}
}   // namespace f4m_142b63630

// @f4 0x142b63640
namespace f4m_142b63640 {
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

// The INI setting "bCombineStaticCollectionArtOnClone:General".
extern SettingT<INISettingCollection> DAT_1436e25c8;

// Exit-time destructor of the INI setting "bCombineStaticCollectionArtOnClone:General".  src: STRING "bCombineStaticCollectionArtOnClone:General" (the setting's key)
void DestroyINISetting_bCombineStaticCollectionArtOnClone_General()
{
    DAT_1436e25c8.~SettingT();
}
}   // namespace f4m_142b63640

// @f4 0x142b63680
namespace f4m_142b63680 {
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

// The INI setting "bMergeHavokShape:General".
extern SettingT<INISettingCollection> DAT_1436e25b0;

// Exit-time destructor of the INI setting "bMergeHavokShape:General".  src: STRING "bMergeHavokShape:General" (the setting's key)
void DestroyINISetting_bMergeHavokShape_General()
{
    DAT_1436e25b0.~SettingT();
}
}   // namespace f4m_142b63680

// @f4 0x142b636c0
namespace f4m_142b636c0 {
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

// The INI setting "bUsePreCreatedSCOL:General".
extern SettingT<INISettingCollection> DAT_1436e2598;

// Exit-time destructor of the INI setting "bUsePreCreatedSCOL:General".  src: STRING "bUsePreCreatedSCOL:General" (the setting's key)
void DestroyINISetting_bUsePreCreatedSCOL_General()
{
    DAT_1436e2598.~SettingT();
}
}   // namespace f4m_142b636c0

// @f4 0x142b63730
namespace f4m_142b63730 {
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
void DestroyNiPtrArray_142b63730() {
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
}   // namespace f4m_142b63730

// @f4 0x142b63790
namespace f4m_142b63790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63790()
{
}
}   // namespace f4m_142b63790

// @f4 0x142b637a0
namespace f4m_142b637a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b637a0()
{
}
}   // namespace f4m_142b637a0

// @f4 0x142b637b0
namespace f4m_142b637b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b637b0()
{
}
}   // namespace f4m_142b637b0

// @f4 0x142b637c0
namespace f4m_142b637c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b637c0()
{
}
}   // namespace f4m_142b637c0

// @f4 0x142b63800
namespace f4m_142b63800 {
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
void DestroyNiPtrArray_142b63800() {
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
}   // namespace f4m_142b63800

// @f4 0x142b63860
namespace f4m_142b63860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63860()
{
}
}   // namespace f4m_142b63860

// @f4 0x142b63870
namespace f4m_142b63870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63870()
{
}
}   // namespace f4m_142b63870

// @f4 0x142b63880
namespace f4m_142b63880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63880()
{
}
}   // namespace f4m_142b63880

// @f4 0x142b63890
namespace f4m_142b63890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63890()
{
}
}   // namespace f4m_142b63890

// @f4 0x142b63a00
namespace f4m_142b63a00 {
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
void DestroyNiPtrArray_142b63a00() {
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
}   // namespace f4m_142b63a00

// @f4 0x142b63ac0
namespace f4m_142b63ac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63ac0()
{
}
}   // namespace f4m_142b63ac0

// @f4 0x142b63ad0
namespace f4m_142b63ad0 {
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
void DestroyNiPtrArray_142b63ad0() {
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
}   // namespace f4m_142b63ad0

// @f4 0x142b63b30
namespace f4m_142b63b30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63b30()
{
}
}   // namespace f4m_142b63b30

// @f4 0x142b63b40
namespace f4m_142b63b40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63b40()
{
}
}   // namespace f4m_142b63b40

// @f4 0x142b63b50
namespace f4m_142b63b50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63b50()
{
}
}   // namespace f4m_142b63b50

// @f4 0x142b63b60
namespace f4m_142b63b60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3238;
void FUN_1402d1cf0(void *object);

void FUN_142b63b60() { FUN_1402d1cf0(&DAT_1458e3238); }
}   // namespace f4m_142b63b60

// @f4 0x142b63b70
namespace f4m_142b63b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e32a8;
void FUN_1402d1cf0(void *object);

void FUN_142b63b70() { FUN_1402d1cf0(&DAT_1458e32a8); }
}   // namespace f4m_142b63b70

// @f4 0x142b63b80
namespace f4m_142b63b80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3270;
void FUN_1402d1cf0(void *object);

void FUN_142b63b80() { FUN_1402d1cf0(&DAT_1458e3270); }
}   // namespace f4m_142b63b80

// @f4 0x142b63b90
namespace f4m_142b63b90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e32e0;
void FUN_1402d1cf0(void *object);

void FUN_142b63b90() { FUN_1402d1cf0(&DAT_1458e32e0); }
}   // namespace f4m_142b63b90

// @f4 0x142b63c30
namespace f4m_142b63c30 {
class TESForm_FUN_140151e30;
class TESCombatStyle;

void FUN_140151c30(uint8_t formType) throw();
void FUN_140151af0(void* factory) throw();

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    ConcreteFormFactory() throw()
    {
        FUN_140151c30(TypeID);
        FUN_140151af0(this);
    }
    virtual TESForm_FUN_140151e30* Create();
};


extern ConcreteFormFactory<TESCombatStyle, 0x53> DAT_1436e3000;

void FUN_142b63c30()
{
    new (&DAT_1436e3000) ConcreteFormFactory<TESCombatStyle, 0x53>();
}
}   // namespace f4m_142b63c30

// @f4 0x142b63cf0
namespace f4m_142b63cf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3338;
void FUN_141b41e60(void *object);

void FUN_142b63cf0() { FUN_141b41e60(&DAT_1458e3338); }
}   // namespace f4m_142b63cf0

// @f4 0x142b63d00
namespace f4m_142b63d00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3328;
void FUN_141b41e60(void *object);

void FUN_142b63d00() { FUN_141b41e60(&DAT_1458e3328); }
}   // namespace f4m_142b63d00

// @f4 0x142b63d10
namespace f4m_142b63d10 {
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
void FUN_142b63d10()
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
}   // namespace f4m_142b63d10

// @f4 0x142b63db0
namespace f4m_142b63db0 {
struct FloraFormFactory
{
    const void* const* dispatch;
};

extern FloraFormFactory DAT_1436e3228;
extern const void* const DAT_142c76498[];

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(FloraFormFactory* factory);

void FUN_142b63db0()
{
    const uint8_t floraFormType = 0x29;
    DAT_1436e3228.dispatch = DAT_142c76498;
    FUN_140151c30(floraFormType);
    FUN_140151af0(&DAT_1436e3228);
}
}   // namespace f4m_142b63db0

// @f4 0x142b63de0
namespace f4m_142b63de0 {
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
void DestroyNiPtrArray_142b63de0() {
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
}   // namespace f4m_142b63de0

// @f4 0x142b63e40
namespace f4m_142b63e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63e40()
{
}
}   // namespace f4m_142b63e40

// @f4 0x142b63e50
namespace f4m_142b63e50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63e50()
{
}
}   // namespace f4m_142b63e50

// @f4 0x142b63e60
namespace f4m_142b63e60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63e60()
{
}
}   // namespace f4m_142b63e60

// @f4 0x142b63e70
namespace f4m_142b63e70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63e70()
{
}
}   // namespace f4m_142b63e70

// @f4 0x142b63e80
namespace f4m_142b63e80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63e80()
{
}
}   // namespace f4m_142b63e80

// @f4 0x142b63e90
namespace f4m_142b63e90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b63e90()
{
}
}   // namespace f4m_142b63e90

// @f4 0x142b63ea0
namespace f4m_142b63ea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e33c0;
void FUN_140318db0(void *object);

void FUN_142b63ea0() { FUN_140318db0(&DAT_1436e33c0); }
}   // namespace f4m_142b63ea0

// @f4 0x142b63eb0
namespace f4m_142b63eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e33f0;
void FUN_1402d1cf0(void *object);

void FUN_142b63eb0() { FUN_1402d1cf0(&DAT_1458e33f0); }
}   // namespace f4m_142b63eb0

// @f4 0x142b63ec0
namespace f4m_142b63ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e33b8;
void FUN_1402d1cf0(void *object);

void FUN_142b63ec0() { FUN_1402d1cf0(&DAT_1458e33b8); }
}   // namespace f4m_142b63ec0

// @f4 0x142b63ed0
namespace f4m_142b63ed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e34d0;
void FUN_1402d1cf0(void *object);

void FUN_142b63ed0() { FUN_1402d1cf0(&DAT_1458e34d0); }
}   // namespace f4m_142b63ed0

// @f4 0x142b63ee0
namespace f4m_142b63ee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3508;
void FUN_1402d1cf0(void *object);

void FUN_142b63ee0() { FUN_1402d1cf0(&DAT_1458e3508); }
}   // namespace f4m_142b63ee0

// @f4 0x142b63ef0
namespace f4m_142b63ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3540;
void FUN_1402d1cf0(void *object);

void FUN_142b63ef0() { FUN_1402d1cf0(&DAT_1458e3540); }
}   // namespace f4m_142b63ef0

// @f4 0x142b63f00
namespace f4m_142b63f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3658;
void FUN_1402d1cf0(void *object);

void FUN_142b63f00() { FUN_1402d1cf0(&DAT_1458e3658); }
}   // namespace f4m_142b63f00

// @f4 0x142b63f10
namespace f4m_142b63f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3578;
void FUN_1402d1cf0(void *object);

void FUN_142b63f10() { FUN_1402d1cf0(&DAT_1458e3578); }
}   // namespace f4m_142b63f10

// @f4 0x142b63f20
namespace f4m_142b63f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e35e8;
void FUN_1402d1cf0(void *object);

void FUN_142b63f20() { FUN_1402d1cf0(&DAT_1458e35e8); }
}   // namespace f4m_142b63f20

// @f4 0x142b63f30
namespace f4m_142b63f30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3620;
void FUN_1402d1cf0(void *object);

void FUN_142b63f30() { FUN_1402d1cf0(&DAT_1458e3620); }
}   // namespace f4m_142b63f30

// @f4 0x142b63f40
namespace f4m_142b63f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e35b0;
void FUN_1402d1cf0(void *object);

void FUN_142b63f40() { FUN_1402d1cf0(&DAT_1458e35b0); }
}   // namespace f4m_142b63f40

// @f4 0x142b63f50
namespace f4m_142b63f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3498;
void FUN_1402d1cf0(void *object);

void FUN_142b63f50() { FUN_1402d1cf0(&DAT_1458e3498); }
}   // namespace f4m_142b63f50

// @f4 0x142b63f60
namespace f4m_142b63f60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3460;
void FUN_1402d1cf0(void *object);

void FUN_142b63f60() { FUN_1402d1cf0(&DAT_1458e3460); }
}   // namespace f4m_142b63f60

// @f4 0x142b63f70
namespace f4m_142b63f70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3428;
void FUN_1402d1cf0(void *object);

void FUN_142b63f70() { FUN_1402d1cf0(&DAT_1458e3428); }
}   // namespace f4m_142b63f70
