// src/f4staging/f4blk_142be0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include <intrin.h>

// @f4 0x142be3060
namespace f4m_142be3060 {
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

// The INI setting "fMaxCommandTravelShiftMult:Pathing".
extern SettingT<INISettingCollection> DAT_1437961d8;

// Exit-time destructor of the INI setting "fMaxCommandTravelShiftMult:Pathing".  src: STRING "fMaxCommandTravelShiftMult:Pathing" (the setting's key)
void DestroyINISetting_fMaxCommandTravelShiftMult_Pathing()
{
    DAT_1437961d8.~SettingT();
}
}   // namespace f4m_142be3060

// @f4 0x142be30a0
namespace f4m_142be30a0 {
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

// The INI setting "fMaxDistanceToPathToFurniture:Pathing".
extern SettingT<INISettingCollection> DAT_143795f18;

// Exit-time destructor of the INI setting "fMaxDistanceToPathToFurniture:Pathing".  src: STRING "fMaxDistanceToPathToFurniture:Pathing" (the setting's key)
void DestroyINISetting_fMaxDistanceToPathToFurniture_Pathing()
{
    DAT_143795f18.~SettingT();
}
}   // namespace f4m_142be30a0

// @f4 0x142be3260
namespace f4m_142be3260 {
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

// The INI setting "fPlayerDisableSprintingLoadingCellDistance:GamePlay".
extern SettingT<INISettingCollection> DAT_143795d30;

// Exit-time destructor of the INI setting "fPlayerDisableSprintingLoadingCellDistance:GamePlay".  src: STRING "fPlayerDisableSprintingLoadingCellDistance:GamePlay" (the setting's key)
void DestroyINISetting_fPlayerDisableSprintingLoadingCellDistance_GamePlay()
{
    DAT_143795d30.~SettingT();
}
}   // namespace f4m_142be3260

// @f4 0x142be32a0
namespace f4m_142be32a0 {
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

// The INI setting "fPlayerFirstAccelerationDampenTime:Controls".
extern SettingT<INISettingCollection> DAT_143795ea0;

// Exit-time destructor of the INI setting "fPlayerFirstAccelerationDampenTime:Controls".  src: STRING "fPlayerFirstAccelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerFirstAccelerationDampenTime_Controls()
{
    DAT_143795ea0.~SettingT();
}
}   // namespace f4m_142be32a0

// @f4 0x142be32e0
namespace f4m_142be32e0 {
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

// The INI setting "fPlayerFirstDecelerationDampenTime:Controls".
extern SettingT<INISettingCollection> DAT_143795eb8;

// Exit-time destructor of the INI setting "fPlayerFirstDecelerationDampenTime:Controls".  src: STRING "fPlayerFirstDecelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerFirstDecelerationDampenTime_Controls()
{
    DAT_143795eb8.~SettingT();
}
}   // namespace f4m_142be32e0

// @f4 0x142be3320
namespace f4m_142be3320 {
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

// The INI setting "fPlayerFirstPowerArmorAccelerationDampenTime:Controls".
extern SettingT<INISettingCollection> DAT_143795ed0;

// Exit-time destructor of the INI setting "fPlayerFirstPowerArmorAccelerationDampenTime:Controls".  src: STRING "fPlayerFirstPowerArmorAccelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerFirstPowerArmorAccelerationDampenTime_Controls()
{
    DAT_143795ed0.~SettingT();
}
}   // namespace f4m_142be3320

// @f4 0x142be3360
namespace f4m_142be3360 {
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

// The INI setting "fPlayerFirstPowerArmorDecelerationDampenTime:Controls".
extern SettingT<INISettingCollection> DAT_143795ee8;

// Exit-time destructor of the INI setting "fPlayerFirstPowerArmorDecelerationDampenTime:Controls".  src: STRING "fPlayerFirstPowerArmorDecelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerFirstPowerArmorDecelerationDampenTime_Controls()
{
    DAT_143795ee8.~SettingT();
}
}   // namespace f4m_142be3360

// @f4 0x142be33a0
namespace f4m_142be33a0 {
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

// The INI setting "fPlayerGrabThrowImpulseBase:Gameplay".
extern SettingT<INISettingCollection> DAT_1437960e8;

// Exit-time destructor of the INI setting "fPlayerGrabThrowImpulseBase:Gameplay".  src: STRING "fPlayerGrabThrowImpulseBase:Gameplay" (the setting's key)
void DestroyINISetting_fPlayerGrabThrowImpulseBase_Gameplay()
{
    DAT_1437960e8.~SettingT();
}
}   // namespace f4m_142be33a0

// @f4 0x142be33e0
namespace f4m_142be33e0 {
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

// The INI setting "fPlayerGrabThrowImpulseMax:Gameplay".
extern SettingT<INISettingCollection> DAT_143796118;

// Exit-time destructor of the INI setting "fPlayerGrabThrowImpulseMax:Gameplay".  src: STRING "fPlayerGrabThrowImpulseMax:Gameplay" (the setting's key)
void DestroyINISetting_fPlayerGrabThrowImpulseMax_Gameplay()
{
    DAT_143796118.~SettingT();
}
}   // namespace f4m_142be33e0

// @f4 0x142be3420
namespace f4m_142be3420 {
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

// The INI setting "fPlayerGrabThrowStrengthMult:Gameplay".
extern SettingT<INISettingCollection> DAT_143796100;

// Exit-time destructor of the INI setting "fPlayerGrabThrowStrengthMult:Gameplay".  src: STRING "fPlayerGrabThrowStrengthMult:Gameplay" (the setting's key)
void DestroyINISetting_fPlayerGrabThrowStrengthMult_Gameplay()
{
    DAT_143796100.~SettingT();
}
}   // namespace f4m_142be3420

// @f4 0x142be3460
namespace f4m_142be3460 {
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

// The INI setting "fPlayerHealthSaveOnPauseLimit:GamePlay".
extern SettingT<INISettingCollection> DAT_143795d18;

// Exit-time destructor of the INI setting "fPlayerHealthSaveOnPauseLimit:GamePlay".  src: STRING "fPlayerHealthSaveOnPauseLimit:GamePlay" (the setting's key)
void DestroyINISetting_fPlayerHealthSaveOnPauseLimit_GamePlay()
{
    DAT_143795d18.~SettingT();
}
}   // namespace f4m_142be3460

// @f4 0x142be34a0
namespace f4m_142be34a0 {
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

// The INI setting "fPlayerThirdAccelerationDampenTime:Controls".
extern SettingT<INISettingCollection> DAT_143795e40;

// Exit-time destructor of the INI setting "fPlayerThirdAccelerationDampenTime:Controls".  src: STRING "fPlayerThirdAccelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerThirdAccelerationDampenTime_Controls()
{
    DAT_143795e40.~SettingT();
}
}   // namespace f4m_142be34a0

// @f4 0x142be34e0
namespace f4m_142be34e0 {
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

// The INI setting "fPlayerThirdDecelerationDampenTime:Controls".
extern SettingT<INISettingCollection> DAT_143795e58;

// Exit-time destructor of the INI setting "fPlayerThirdDecelerationDampenTime:Controls".  src: STRING "fPlayerThirdDecelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerThirdDecelerationDampenTime_Controls()
{
    DAT_143795e58.~SettingT();
}
}   // namespace f4m_142be34e0

// @f4 0x142be3520
namespace f4m_142be3520 {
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

// The INI setting "fPlayerThirdPowerArmorAccelerationDampenTime:Controls".
extern SettingT<INISettingCollection> DAT_143795e70;

// Exit-time destructor of the INI setting "fPlayerThirdPowerArmorAccelerationDampenTime:Controls".  src: STRING "fPlayerThirdPowerArmorAccelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerThirdPowerArmorAccelerationDampenTime_Controls()
{
    DAT_143795e70.~SettingT();
}
}   // namespace f4m_142be3520

// @f4 0x142be3560
namespace f4m_142be3560 {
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

// The INI setting "fPlayerThirdPowerArmorDecelerationDampenTime:Controls".
extern SettingT<INISettingCollection> DAT_143795e88;

// Exit-time destructor of the INI setting "fPlayerThirdPowerArmorDecelerationDampenTime:Controls".  src: STRING "fPlayerThirdPowerArmorDecelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerThirdPowerArmorDecelerationDampenTime_Controls()
{
    DAT_143795e88.~SettingT();
}
}   // namespace f4m_142be3560

// @f4 0x142be37a0
namespace f4m_142be37a0 {
struct EntryQueue_142bfc610 {
    void FUN_1400f06c0(void* apEntry);
};

struct EntryDB_142bfc610 {
    uint8_t pad0[0x22d00];
    uint32_t uiQueueIndex;
};

extern EntryDB_142bfc610* DAT_1458d0800;
extern void* DAT_145ac7c00;

bool FUN_141b6e100(void* apEntry);

void FUN_142be37a0()
{
    void* pEntry = DAT_145ac7c00;
    if (pEntry) {
        EntryDB_142bfc610* pDB = DAT_1458d0800;
        if (FUN_141b6e100(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 63;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~63u);
            ((EntryQueue_142bfc610*)&((void**)pDB)[uiSlot + uiSlot * 2 + 17632])[0].FUN_1400f06c0(pEntry);
        }
    }
}
}   // namespace f4m_142be37a0

// @f4 0x142be3800
namespace f4m_142be3800 {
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

// The INI setting "iActorsDismemberedPerFrame:GamePlay".
extern SettingT<INISettingCollection> DAT_143795c28;

// Exit-time destructor of the INI setting "iActorsDismemberedPerFrame:GamePlay".  src: STRING "iActorsDismemberedPerFrame:GamePlay" (the setting's key)
void DestroyINISetting_iActorsDismemberedPerFrame_GamePlay()
{
    DAT_143795c28.~SettingT();
}
}   // namespace f4m_142be3800

// @f4 0x142be3980
namespace f4m_142be3980 {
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
extern NiPointer<ReferenceObject> DAT_145ac7bf8;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void FUN_142be3980()
{
    DAT_145ac7bf8.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142be3980

// @f4 0x142be39b0
namespace f4m_142be39b0 {
struct RefObject_142be39b0
{
    virtual ~RefObject_142be39b0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142be39b0* DAT_145ac7c40;

void FUN_142be39b0()
{
    RefObject_142be39b0* object = DAT_145ac7c40;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142be39b0

// @f4 0x142be39d0
namespace f4m_142be39d0 {
struct Object_142be39d0
{
    virtual ~Object_142be39d0();
    unsigned char unknown[0x28];
    volatile long refs;
};
extern Object_142be39d0* DAT_145ac7c48;

void FUN_142be39d0()
{
    Object_142be39d0* object = DAT_145ac7c48;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        delete object;
}
}   // namespace f4m_142be39d0

// @f4 0x142be3a30
namespace f4m_142be3a30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac8b30;
void FUN_141b41e60(void *object);

void FUN_142be3a30() { FUN_141b41e60(&DAT_145ac8b30); }
}   // namespace f4m_142be3a30

// @f4 0x142be3a40
namespace f4m_142be3a40 {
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
void DestroyNiPtrArray_142be3a40() {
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
}   // namespace f4m_142be3a40

// @f4 0x142be3aa0
namespace f4m_142be3aa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be3aa0()
{
}
}   // namespace f4m_142be3aa0

// @f4 0x142be3ab0
namespace f4m_142be3ab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be3ab0()
{
}
}   // namespace f4m_142be3ab0

// @f4 0x142be3ac0
namespace f4m_142be3ac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be3ac0()
{
}
}   // namespace f4m_142be3ac0

// @f4 0x142be3ad0
namespace f4m_142be3ad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be3ad0()
{
}
}   // namespace f4m_142be3ad0

// @f4 0x142be3ae0
namespace f4m_142be3ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be3ae0()
{
}
}   // namespace f4m_142be3ae0

// @f4 0x142be3af0
namespace f4m_142be3af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be3af0()
{
}
}   // namespace f4m_142be3af0
