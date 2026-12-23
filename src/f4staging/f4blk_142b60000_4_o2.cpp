// src/f4staging/f4blk_142b60000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142b64070
namespace f4m_142b64070 {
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

// The INI setting "fWaveOffsetRange:Grass".
extern SettingT<INISettingCollection> DAT_1436e35e0;

// Exit-time destructor of the INI setting "fWaveOffsetRange:Grass".  src: STRING "fWaveOffsetRange:Grass" (the setting's key)
void DestroyINISetting_fWaveOffsetRange_Grass()
{
    DAT_1436e35e0.~SettingT();
}
}   // namespace f4m_142b64070

// @f4 0x142b64160
namespace f4m_142b64160 {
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

// src: STRING "iLevCharLevelDifferenceMax" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e3768;

void SettingDestructor_iLevCharLevelDifferenceMax()
{
    DAT_1436e3768 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e3768);

    FUN_141c91ef0(&DAT_1436e3768);
}
}   // namespace f4m_142b64160

// @f4 0x142b641d0
namespace f4m_142b641d0 {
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

// src: STRING "iLevItemLevelDifferenceMax" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e3898;

void SettingDestructor_iLevItemLevelDifferenceMax()
{
    DAT_1436e3898 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e3898);

    FUN_141c91ef0(&DAT_1436e3898);
}
}   // namespace f4m_142b641d0

// @f4 0x142b64210
namespace f4m_142b64210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e38c8;
void FUN_14031d580(void *object);

void FUN_142b64210() { FUN_14031d580(&DAT_1436e38c8); }
}   // namespace f4m_142b64210

// @f4 0x142b64250
namespace f4m_142b64250 {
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
void DestroyNiPtrArray_142b64250() {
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
}   // namespace f4m_142b64250

// @f4 0x142b64310
namespace f4m_142b64310 {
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
void DestroyNiPtrArray_142b64310() {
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
}   // namespace f4m_142b64310

// @f4 0x142b64370
namespace f4m_142b64370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64370()
{
}
}   // namespace f4m_142b64370

// @f4 0x142b64380
namespace f4m_142b64380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64380()
{
}
}   // namespace f4m_142b64380

// @f4 0x142b64390
namespace f4m_142b64390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64390()
{
}
}   // namespace f4m_142b64390

// @f4 0x142b643a0
namespace f4m_142b643a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b643a0()
{
}
}   // namespace f4m_142b643a0

// @f4 0x142b643b0
namespace f4m_142b643b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b643b0()
{
}
}   // namespace f4m_142b643b0

// @f4 0x142b643c0
namespace f4m_142b643c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b643c0()
{
}
}   // namespace f4m_142b643c0

// @f4 0x142b643d0
namespace f4m_142b643d0 {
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

// The INI setting "bOutQuadInLin:bLightAttenuation".
extern SettingT<INISettingCollection> DAT_1436e3b38;

// Exit-time destructor of the INI setting "bOutQuadInLin:bLightAttenuation".  src: STRING "bOutQuadInLin:bLightAttenuation" (the setting's key)
void DestroyINISetting_bOutQuadInLin_bLightAttenuation()
{
    DAT_1436e3b38.~SettingT();
}
}   // namespace f4m_142b643d0

// @f4 0x142b64410
namespace f4m_142b64410 {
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

// The INI setting "uLinearMethod:bLightAttenuation".
extern SettingT<INISettingCollection> DAT_1436e3ac0;

// Exit-time destructor of the INI setting "uLinearMethod:bLightAttenuation".  src: STRING "uLinearMethod:bLightAttenuation" (the setting's key)
void DestroyINISetting_uLinearMethod_bLightAttenuation()
{
    DAT_1436e3ac0.~SettingT();
}
}   // namespace f4m_142b64410

// @f4 0x142b64450
namespace f4m_142b64450 {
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

// The INI setting "uQuadraticMethod:bLightAttenuation".
extern SettingT<INISettingCollection> DAT_1436e3ad8;

// Exit-time destructor of the INI setting "uQuadraticMethod:bLightAttenuation".  src: STRING "uQuadraticMethod:bLightAttenuation" (the setting's key)
void DestroyINISetting_uQuadraticMethod_bLightAttenuation()
{
    DAT_1436e3ad8.~SettingT();
}
}   // namespace f4m_142b64450

// @f4 0x142b64490
namespace f4m_142b64490 {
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

// The INI setting "fConstantValue:bLightAttenuation".
extern SettingT<INISettingCollection> DAT_1436e3b20;

// Exit-time destructor of the INI setting "fConstantValue:bLightAttenuation".  src: STRING "fConstantValue:bLightAttenuation" (the setting's key)
void DestroyINISetting_fConstantValue_bLightAttenuation()
{
    DAT_1436e3b20.~SettingT();
}
}   // namespace f4m_142b64490

// @f4 0x142b644d0
namespace f4m_142b644d0 {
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

// The INI setting "fLinearRadiusMult:bLightAttenuation".
extern SettingT<INISettingCollection> DAT_1436e3b50;

// Exit-time destructor of the INI setting "fLinearRadiusMult:bLightAttenuation".  src: STRING "fLinearRadiusMult:bLightAttenuation" (the setting's key)
void DestroyINISetting_fLinearRadiusMult_bLightAttenuation()
{
    DAT_1436e3b50.~SettingT();
}
}   // namespace f4m_142b644d0

// @f4 0x142b64510
namespace f4m_142b64510 {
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

// The INI setting "fLinearValue:bLightAttenuation".
extern SettingT<INISettingCollection> DAT_1436e3af0;

// Exit-time destructor of the INI setting "fLinearValue:bLightAttenuation".  src: STRING "fLinearValue:bLightAttenuation" (the setting's key)
void DestroyINISetting_fLinearValue_bLightAttenuation()
{
    DAT_1436e3af0.~SettingT();
}
}   // namespace f4m_142b64510

// @f4 0x142b64550
namespace f4m_142b64550 {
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

// The INI setting "fQuadraticRadiusMult:bLightAttenuation".
extern SettingT<INISettingCollection> DAT_1436e3b68;

// Exit-time destructor of the INI setting "fQuadraticRadiusMult:bLightAttenuation".  src: STRING "fQuadraticRadiusMult:bLightAttenuation" (the setting's key)
void DestroyINISetting_fQuadraticRadiusMult_bLightAttenuation()
{
    DAT_1436e3b68.~SettingT();
}
}   // namespace f4m_142b64550

// @f4 0x142b64590
namespace f4m_142b64590 {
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

// The INI setting "fQuadraticValue:bLightAttenuation".
extern SettingT<INISettingCollection> DAT_1436e3b08;

// Exit-time destructor of the INI setting "fQuadraticValue:bLightAttenuation".  src: STRING "fQuadraticValue:bLightAttenuation" (the setting's key)
void DestroyINISetting_fQuadraticValue_bLightAttenuation()
{
    DAT_1436e3b08.~SettingT();
}
}   // namespace f4m_142b64590

// @f4 0x142b645d0
namespace f4m_142b645d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3768;
void FUN_1402d1cf0(void *object);

void FUN_142b645d0() { FUN_1402d1cf0(&DAT_1458e3768); }
}   // namespace f4m_142b645d0

// @f4 0x142b645e0
namespace f4m_142b645e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e37a0;
void FUN_1402d1cf0(void *object);

void FUN_142b645e0() { FUN_1402d1cf0(&DAT_1458e37a0); }
}   // namespace f4m_142b645e0

// @f4 0x142b646e0
namespace f4m_142b646e0 {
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
void DestroyNiPtrArray_142b646e0() {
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
}   // namespace f4m_142b646e0

// @f4 0x142b64740
namespace f4m_142b64740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64740()
{
}
}   // namespace f4m_142b64740

// @f4 0x142b64750
namespace f4m_142b64750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64750()
{
}
}   // namespace f4m_142b64750

// @f4 0x142b64760
namespace f4m_142b64760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64760()
{
}
}   // namespace f4m_142b64760

// @f4 0x142b64770
namespace f4m_142b64770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64770()
{
}
}   // namespace f4m_142b64770

// @f4 0x142b64780
namespace f4m_142b64780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64780()
{
}
}   // namespace f4m_142b64780

// @f4 0x142b64790
namespace f4m_142b64790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64790()
{
}
}   // namespace f4m_142b64790

// @f4 0x142b647a0
namespace f4m_142b647a0 {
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
void DestroyNiPtrArray_142b647a0() {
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
}   // namespace f4m_142b647a0

// @f4 0x142b64800
namespace f4m_142b64800 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64800()
{
}
}   // namespace f4m_142b64800

// @f4 0x142b64810
namespace f4m_142b64810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64810()
{
}
}   // namespace f4m_142b64810

// @f4 0x142b64820
namespace f4m_142b64820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64820()
{
}
}   // namespace f4m_142b64820

// @f4 0x142b64830
namespace f4m_142b64830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64830()
{
}
}   // namespace f4m_142b64830

// @f4 0x142b64840
namespace f4m_142b64840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e3db0;
void FUN_14032b6b0(void *object);

void FUN_142b64840() { FUN_14032b6b0(&DAT_1436e3db0); }
}   // namespace f4m_142b64840

// @f4 0x142b64850
namespace f4m_142b64850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e3e40;
void FUN_14032b5f0(void *object);

void FUN_142b64850() { FUN_14032b5f0(&DAT_1436e3e40); }
}   // namespace f4m_142b64850

// @f4 0x142b64860
namespace f4m_142b64860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e3de0;
void FUN_14032b530(void *object);

void FUN_142b64860() { FUN_14032b530(&DAT_1436e3de0); }
}   // namespace f4m_142b64860

// @f4 0x142b64870
namespace f4m_142b64870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e3e10;
void FUN_14032b470(void *object);

void FUN_142b64870() { FUN_14032b470(&DAT_1436e3e10); }
}   // namespace f4m_142b64870

// @f4 0x142b64880
namespace f4m_142b64880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3888;
void FUN_1402d1cf0(void *object);

void FUN_142b64880() { FUN_1402d1cf0(&DAT_1458e3888); }
}   // namespace f4m_142b64880

// @f4 0x142b64930
namespace f4m_142b64930 {
// src: RTTI (BSHandleRefObject); the low 10 bits of the reference count are the strong references
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// one slot of a table of 0x200000 handle entries (16 bytes each)
struct HandleTableEntry {
    BSHandleRefObject* object;
    uint64_t bits;
};

extern HandleTableEntry DAT_1438cd038[0x200000];

// src: reasoned name (drops the reference of every slot in the table, last slot first)
void ReleaseHandleTableEntries()
{
    int count = 0x200000 - 1;
    HandleTableEntry* entry = DAT_1438cd038 + 0x200000;
    do {
        --entry;
        if (entry->object)
            entry->object->DecRefCount();
    } while (--count >= 0);
}
}   // namespace f4m_142b64930

// @f4 0x142b64a80
namespace f4m_142b64a80 {
struct Resource
{
    virtual void Detach() = 0;
    virtual void DeleteThis() = 0;

    long referenceFlags;
};

struct ResourceSlot
{
    Resource* resource;
    uint64_t key;
};

extern ResourceSlot DAT_1438cd038[0x200000];

void FUN_142b64a80()
{
    int32_t remaining = 0x1fffff;
    ResourceSlot* slot = DAT_1438cd038 + 0x200000;
    do
    {
        Resource* resource = (--slot)->resource;
        if (resource && (_InterlockedDecrement(&resource->referenceFlags) & 0x3ff) == 0)
            resource->DeleteThis();
    } while (--remaining >= 0);
}
}   // namespace f4m_142b64a80

// @f4 0x142b64ae0
namespace f4m_142b64ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64ae0()
{
}
}   // namespace f4m_142b64ae0

// @f4 0x142b64af0
namespace f4m_142b64af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64af0()
{
}
}   // namespace f4m_142b64af0

// @f4 0x142b64b00
namespace f4m_142b64b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64b00()
{
}
}   // namespace f4m_142b64b00

// @f4 0x142b64b10
namespace f4m_142b64b10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b64b10()
{
}
}   // namespace f4m_142b64b10

// @f4 0x142b64e90
namespace f4m_142b64e90 {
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
void ReleaseHandleTableReferences_142b64e90()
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
}   // namespace f4m_142b64e90

// @f4 0x142b64f20
namespace f4m_142b64f20 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_1403380a0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1458e39c8;
extern ElementArray DAT_1458e39b0;
extern ElementArray DAT_1458e3998;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_1403380a0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142b64f20() {
    DestroyArray(&DAT_1458e39c8);
    DestroyArray(&DAT_1458e39b0);
    DestroyArray(&DAT_1458e3998);
}
}   // namespace f4m_142b64f20
