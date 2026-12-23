// src/f4staging/f4blk_142b70000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142b71050
namespace f4m_142b71050 {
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

// src: STRING "fSecundaZOffset" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143718d78;

void SettingDestructor_fSecundaZOffset()
{
    DAT_143718d78 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143718d78);

    FUN_141c91ef0(&DAT_143718d78);
}
}   // namespace f4m_142b71050

// @f4 0x142b710d0
namespace f4m_142b710d0 {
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

// The INI setting "fSkyStaticFadeStart:Weather".
extern SettingT<INISettingCollection> DAT_143718f10;

// Exit-time destructor of the INI setting "fSkyStaticFadeStart:Weather".  src: STRING "fSkyStaticFadeStart:Weather" (the setting's key)
void DestroyINISetting_fSkyStaticFadeStart_Weather()
{
    DAT_143718f10.~SettingT();
}
}   // namespace f4m_142b710d0

// @f4 0x142b71550
namespace f4m_142b71550 {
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
void FUN_142b71550()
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
}   // namespace f4m_142b71550

// @f4 0x142b715b0
namespace f4m_142b715b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b715b0()
{
}
}   // namespace f4m_142b715b0

// @f4 0x142b715c0
namespace f4m_142b715c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b715c0()
{
}
}   // namespace f4m_142b715c0

// @f4 0x142b716d0
namespace f4m_142b716d0 {
struct EntryQueue_142bfc610 {
    void FUN_14000e6f0(void* apEntry);
};

struct EntryDB_142bfc610 {
    uint8_t pad0[0x8b700];
    uint32_t uiQueueIndex;
};

extern EntryDB_142bfc610* DAT_1458cd0a0;
extern void* DAT_1459dba38;

bool FUN_141b6e100(void* apEntry);

void FUN_142b716d0()
{
    void* pEntry = DAT_1459dba38;
    if (pEntry) {
        EntryDB_142bfc610* pDB = DAT_1458cd0a0;
        if (FUN_141b6e100(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 511;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
            ((EntryQueue_142bfc610*)&((void**)pDB)[uiSlot + uiSlot * 2 + 69856])[0].FUN_14000e6f0(pEntry);
        }
    }
}
}   // namespace f4m_142b716d0

// @f4 0x142b71730
namespace f4m_142b71730 {
struct ObjectReference
{
    virtual ~ObjectReference();
    virtual void DeleteThis();

    volatile long handleAndReferences;
};

struct HandleEntry
{
    ObjectReference* reference;
    uint32_t generation;
};

extern HandleEntry DAT_1438cd038[0x200000];

void FUN_142b71730()
{
    int32_t index = 0x1fffff;
    HandleEntry* cursor = DAT_1438cd038 + (index + 1);
    do
    {
        ObjectReference* reference = (--cursor)->reference;
        if (reference)
        {
            const long count = _InterlockedExchangeAdd(&reference->handleAndReferences, -1) - 1;
            if (!(count & 0x3ff))
                reference->DeleteThis();
        }
    }
    while (--index >= 0);
}
}   // namespace f4m_142b71730

// @f4 0x142b71790
namespace f4m_142b71790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b71790()
{
}
}   // namespace f4m_142b71790

// @f4 0x142b717a0
namespace f4m_142b717a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b717a0()
{
}
}   // namespace f4m_142b717a0

// @f4 0x142b717b0
namespace f4m_142b717b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b717b0()
{
}
}   // namespace f4m_142b717b0

// @f4 0x142b717c0
namespace f4m_142b717c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b717c0()
{
}
}   // namespace f4m_142b717c0

// @f4 0x142b717d0
namespace f4m_142b717d0 {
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

// src: STRING "fSunAlphaTransTime" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437191f0;

void SettingDestructor_fSunAlphaTransTime()
{
    DAT_1437191f0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1437191f0);

    FUN_141c91ef0(&DAT_1437191f0);
}
}   // namespace f4m_142b717d0

// @f4 0x142b71810
namespace f4m_142b71810 {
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

// The INI setting "fSunBaseSize:Weather".
extern SettingT<INISettingCollection> DAT_143719190;

// Exit-time destructor of the INI setting "fSunBaseSize:Weather".  src: STRING "fSunBaseSize:Weather" (the setting's key)
void DestroyINISetting_fSunBaseSize_Weather()
{
    DAT_143719190.~SettingT();
}
}   // namespace f4m_142b71810

// @f4 0x142b71850
namespace f4m_142b71850 {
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

// The INI setting "fSunGlareSize:Weather".
extern SettingT<INISettingCollection> DAT_1437191a8;

// Exit-time destructor of the INI setting "fSunGlareSize:Weather".  src: STRING "fSunGlareSize:Weather" (the setting's key)
void DestroyINISetting_fSunGlareSize_Weather()
{
    DAT_1437191a8.~SettingT();
}
}   // namespace f4m_142b71850

// @f4 0x142b71890
namespace f4m_142b71890 {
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

// src: STRING "fSunMinimumGlareScale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437191c0;

void SettingDestructor_fSunMinimumGlareScale()
{
    DAT_1437191c0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1437191c0);

    FUN_141c91ef0(&DAT_1437191c0);
}
}   // namespace f4m_142b71890

// @f4 0x142b718d0
namespace f4m_142b718d0 {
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

// src: STRING "fSunReduceGlareSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437191d8;

void SettingDestructor_fSunReduceGlareSpeed()
{
    DAT_1437191d8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1437191d8);

    FUN_141c91ef0(&DAT_1437191d8);
}
}   // namespace f4m_142b718d0

// @f4 0x142b71910
namespace f4m_142b71910 {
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

// src: STRING "fSunShadowMinAngle" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143719250;

void SettingDestructor_fSunShadowMinAngle()
{
    DAT_143719250 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143719250);

    FUN_141c91ef0(&DAT_143719250);
}
}   // namespace f4m_142b71910

// @f4 0x142b71950
namespace f4m_142b71950 {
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

// src: STRING "fSunShadowScale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143719268;

void SettingDestructor_fSunShadowScale()
{
    DAT_143719268 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143719268);

    FUN_141c91ef0(&DAT_143719268);
}
}   // namespace f4m_142b71950

// @f4 0x142b71990
namespace f4m_142b71990 {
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

// src: STRING "fSunXExtreme" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143719208;

void SettingDestructor_fSunXExtreme()
{
    DAT_143719208 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143719208);

    FUN_141c91ef0(&DAT_143719208);
}
}   // namespace f4m_142b71990

// @f4 0x142b719d0
namespace f4m_142b719d0 {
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

// src: STRING "fSunYExtreme" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143719220;

void SettingDestructor_fSunYExtreme()
{
    DAT_143719220 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143719220);

    FUN_141c91ef0(&DAT_143719220);
}
}   // namespace f4m_142b719d0

// @f4 0x142b71a10
namespace f4m_142b71a10 {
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

// src: STRING "fSunZExtreme" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143719238;

void SettingDestructor_fSunZExtreme()
{
    DAT_143719238 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143719238);

    FUN_141c91ef0(&DAT_143719238);
}
}   // namespace f4m_142b71a10

// @f4 0x142b71a90
namespace f4m_142b71a90 {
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
void DestroyNiPtrArray_142b71a90() {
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
}   // namespace f4m_142b71a90

// @f4 0x142b71b50
namespace f4m_142b71b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbab0;
void FUN_1402d1cf0(void *object);

void FUN_142b71b50() { FUN_1402d1cf0(&DAT_1459dbab0); }
}   // namespace f4m_142b71b50

// @f4 0x142b71b60
namespace f4m_142b71b60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dba78;
void FUN_1402d1cf0(void *object);

void FUN_142b71b60() { FUN_1402d1cf0(&DAT_1459dba78); }
}   // namespace f4m_142b71b60

// @f4 0x142b71b70
namespace f4m_142b71b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbae8;
void FUN_1402d1cf0(void *object);

void FUN_142b71b70() { FUN_1402d1cf0(&DAT_1459dbae8); }
}   // namespace f4m_142b71b70

// @f4 0x142b71b80
namespace f4m_142b71b80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dbb20;
void FUN_1402d1cf0(void *object);

void FUN_142b71b80() { FUN_1402d1cf0(&DAT_1459dbb20); }
}   // namespace f4m_142b71b80

// @f4 0x142b71b90
namespace f4m_142b71b90 {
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

// The INI setting "bHealthRegenFromRacePlayerOnly:General".
extern SettingT<INISettingCollection> DAT_14371c968;

// Exit-time destructor of the INI setting "bHealthRegenFromRacePlayerOnly:General".  src: STRING "bHealthRegenFromRacePlayerOnly:General" (the setting's key)
void DestroyINISetting_bHealthRegenFromRacePlayerOnly_General()
{
    DAT_14371c968.~SettingT();
}
}   // namespace f4m_142b71b90
