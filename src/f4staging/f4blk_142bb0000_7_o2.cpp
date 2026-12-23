// src/f4staging/f4blk_142bb0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bb7000
namespace f4m_142bb7000 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb7000()
{
}
}   // namespace f4m_142bb7000

// @f4 0x142bb7010
namespace f4m_142bb7010 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb7010()
{
}
}   // namespace f4m_142bb7010

// @f4 0x142bb7020
namespace f4m_142bb7020 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb7020()
{
}
}   // namespace f4m_142bb7020

// @f4 0x142bb7030
namespace f4m_142bb7030 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb7030()
{
}
}   // namespace f4m_142bb7030

// @f4 0x142bb7040
namespace f4m_142bb7040 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb7040()
{
}
}   // namespace f4m_142bb7040

// @f4 0x142bb7050
namespace f4m_142bb7050 {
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

// The INI setting "bApplyWrinkles:FaceGen".
extern SettingT<INISettingCollection> DAT_143733db0;

// Exit-time destructor of the INI setting "bApplyWrinkles:FaceGen".  src: STRING "bApplyWrinkles:FaceGen" (the setting's key)
void DestroyINISetting_bApplyWrinkles_FaceGen()
{
    DAT_143733db0.~SettingT();
}
}   // namespace f4m_142bb7050

// @f4 0x142bb7090
namespace f4m_142bb7090 {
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

// The INI setting "bDisableCustomFaceGeneration:General".
extern SettingT<INISettingCollection> DAT_143733cf0;

// Exit-time destructor of the INI setting "bDisableCustomFaceGeneration:General".  src: STRING "bDisableCustomFaceGeneration:General" (the setting's key)
void DestroyINISetting_bDisableCustomFaceGeneration_General()
{
    DAT_143733cf0.~SettingT();
}
}   // namespace f4m_142bb7090

// @f4 0x142bb70d0
namespace f4m_142bb70d0 {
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

// The INI setting "bLoadBackgroundFaceGen:BackgroundLoad".
extern SettingT<INISettingCollection> DAT_143733d68;

// Exit-time destructor of the INI setting "bLoadBackgroundFaceGen:BackgroundLoad".  src: STRING "bLoadBackgroundFaceGen:BackgroundLoad" (the setting's key)
void DestroyINISetting_bLoadBackgroundFaceGen_BackgroundLoad()
{
    DAT_143733d68.~SettingT();
}
}   // namespace f4m_142bb70d0

// @f4 0x142bb7110
namespace f4m_142bb7110 {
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

// The INI setting "bUseCustomizationMorphs:FaceGen".
extern SettingT<INISettingCollection> DAT_143733d98;

// Exit-time destructor of the INI setting "bUseCustomizationMorphs:FaceGen".  src: STRING "bUseCustomizationMorphs:FaceGen" (the setting's key)
void DestroyINISetting_bUseCustomizationMorphs_FaceGen()
{
    DAT_143733d98.~SettingT();
}
}   // namespace f4m_142bb7110

// @f4 0x142bb7150
namespace f4m_142bb7150 {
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

// The INI setting "bUseEyeEnvMapping:General".
extern SettingT<INISettingCollection> DAT_143733d50;

// Exit-time destructor of the INI setting "bUseEyeEnvMapping:General".  src: STRING "bUseEyeEnvMapping:General" (the setting's key)
void DestroyINISetting_bUseEyeEnvMapping_General()
{
    DAT_143733d50.~SettingT();
}
}   // namespace f4m_142bb7150

// @f4 0x142bb7190
namespace f4m_142bb7190 {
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

// The INI setting "bUseFaceGenPreprocessedHeads:General".
extern SettingT<INISettingCollection> DAT_143733cd8;

// Exit-time destructor of the INI setting "bUseFaceGenPreprocessedHeads:General".  src: STRING "bUseFaceGenPreprocessedHeads:General" (the setting's key)
void DestroyINISetting_bUseFaceGenPreprocessedHeads_General()
{
    DAT_143733cd8.~SettingT();
}
}   // namespace f4m_142bb7190

// @f4 0x142bb71d0
namespace f4m_142bb71d0 {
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

// The INI setting "bUseMultiThreadedFaceGen:BackgroundLoad".
extern SettingT<INISettingCollection> DAT_143733d38;

// Exit-time destructor of the INI setting "bUseMultiThreadedFaceGen:BackgroundLoad".  src: STRING "bUseMultiThreadedFaceGen:BackgroundLoad" (the setting's key)
void DestroyINISetting_bUseMultiThreadedFaceGen_BackgroundLoad()
{
    DAT_143733d38.~SettingT();
}
}   // namespace f4m_142bb71d0

// @f4 0x142bb7210
namespace f4m_142bb7210 {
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

// The INI setting "bUseRaceMorph:FaceGen".
extern SettingT<INISettingCollection> DAT_143733d80;

// Exit-time destructor of the INI setting "bUseRaceMorph:FaceGen".  src: STRING "bUseRaceMorph:FaceGen" (the setting's key)
void DestroyINISetting_bUseRaceMorph_FaceGen()
{
    DAT_143733d80.~SettingT();
}
}   // namespace f4m_142bb7210

// @f4 0x142bb7250
namespace f4m_142bb7250 {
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

// The INI setting "fLodDistance:LOD".
extern SettingT<INISettingCollection> DAT_143733d08;

// Exit-time destructor of the INI setting "fLodDistance:LOD".  src: STRING "fLodDistance:LOD" (the setting's key)
void DestroyINISetting_fLodDistance_LOD()
{
    DAT_143733d08.~SettingT();
}
}   // namespace f4m_142bb7250

// @f4 0x142bb7290
namespace f4m_142bb7290 {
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

// The INI setting "fTalkingDistance:LOD".
extern SettingT<INISettingCollection> DAT_143733d20;

// Exit-time destructor of the INI setting "fTalkingDistance:LOD".  src: STRING "fTalkingDistance:LOD" (the setting's key)
void DestroyINISetting_fTalkingDistance_LOD()
{
    DAT_143733d20.~SettingT();
}
}   // namespace f4m_142bb7290

// @f4 0x142bb72d0
namespace f4m_142bb72d0 {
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

// The INI setting "uiNumActorsAllowedToMorph:FaceGen".
extern SettingT<INISettingCollection> DAT_143733dc8;

// Exit-time destructor of the INI setting "uiNumActorsAllowedToMorph:FaceGen".  src: STRING "uiNumActorsAllowedToMorph:FaceGen" (the setting's key)
void DestroyINISetting_uiNumActorsAllowedToMorph_FaceGen()
{
    DAT_143733dc8.~SettingT();
}
}   // namespace f4m_142bb72d0

// @f4 0x142bb7310
namespace f4m_142bb7310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb7310()
{
}
}   // namespace f4m_142bb7310

// @f4 0x142bb7320
namespace f4m_142bb7320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb7320()
{
}
}   // namespace f4m_142bb7320

// @f4 0x142bb73f0
namespace f4m_142bb73f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a00e80;
void FUN_141b41e60(void *object);

void FUN_142bb73f0() { FUN_141b41e60(&DAT_145a00e80); }
}   // namespace f4m_142bb73f0

// @f4 0x142bb7400
namespace f4m_142bb7400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb7400()
{
}
}   // namespace f4m_142bb7400

// @f4 0x142bb7410
namespace f4m_142bb7410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb7410()
{
}
}   // namespace f4m_142bb7410

// @f4 0x142bb7420
namespace f4m_142bb7420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb7420()
{
}
}   // namespace f4m_142bb7420

// @f4 0x142bb7430
namespace f4m_142bb7430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a00ea0;
void FUN_141b41e60(void *object);

void FUN_142bb7430() { FUN_141b41e60(&DAT_145a00ea0); }
}   // namespace f4m_142bb7430

// @f4 0x142bb7490
namespace f4m_142bb7490 {
struct Element_142bb7490 {
    char data[0x10];
};
extern Element_142bb7490 DAT_145a00f00[54];
void FUN_141b41e60(Element_142bb7490* element);  // destroys one element

// Destroys the 54 elements of the global array at 0x145a00f00 at exit, last first.
void FUN_142bb7490()
{
    Element_142bb7490* element = DAT_145a00f00 + 54;
    int count = 53;
    do {
        --element;
        FUN_141b41e60(element);
    } while (--count >= 0);
}
}   // namespace f4m_142bb7490

// @f4 0x142bb74d0
namespace f4m_142bb74d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a00ef0;
void FUN_141b41e60(void *object);

void FUN_142bb74d0() { FUN_141b41e60(&DAT_145a00ef0); }
}   // namespace f4m_142bb74d0

// @f4 0x142bb7560
namespace f4m_142bb7560 {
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
void FUN_142bb7560()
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
}   // namespace f4m_142bb7560

// @f4 0x142bb7640
namespace f4m_142bb7640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a012a0;
void FUN_141b41e60(void *object);

void FUN_142bb7640() { FUN_141b41e60(&DAT_145a012a0); }
}   // namespace f4m_142bb7640

// @f4 0x142bb7650
namespace f4m_142bb7650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a01298;
void FUN_141b41e60(void *object);

void FUN_142bb7650() { FUN_141b41e60(&DAT_145a01298); }
}   // namespace f4m_142bb7650

// @f4 0x142bb7660
namespace f4m_142bb7660 {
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

// The INI setting "fGeneticBlendFactorBodyMorphRegions:Facegen".
extern SettingT<INISettingCollection> DAT_143734280;

// Exit-time destructor of the INI setting "fGeneticBlendFactorBodyMorphRegions:Facegen".  src: STRING "fGeneticBlendFactorBodyMorphRegions:Facegen" (the setting's key)
void DestroyINISetting_fGeneticBlendFactorBodyMorphRegions_Facegen()
{
    DAT_143734280.~SettingT();
}
}   // namespace f4m_142bb7660

// @f4 0x142bb76a0
namespace f4m_142bb76a0 {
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

// The INI setting "fGeneticBlendFactorFacialBoneRegions:Facegen".
extern SettingT<INISettingCollection> DAT_143734298;

// Exit-time destructor of the INI setting "fGeneticBlendFactorFacialBoneRegions:Facegen".  src: STRING "fGeneticBlendFactorFacialBoneRegions:Facegen" (the setting's key)
void DestroyINISetting_fGeneticBlendFactorFacialBoneRegions_Facegen()
{
    DAT_143734298.~SettingT();
}
}   // namespace f4m_142bb76a0

// @f4 0x142bb76e0
namespace f4m_142bb76e0 {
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

// The INI setting "fGeneticBlendFactorMorphSliders:Facegen".
extern SettingT<INISettingCollection> DAT_1437342b0;

// Exit-time destructor of the INI setting "fGeneticBlendFactorMorphSliders:Facegen".  src: STRING "fGeneticBlendFactorMorphSliders:Facegen" (the setting's key)
void DestroyINISetting_fGeneticBlendFactorMorphSliders_Facegen()
{
    DAT_1437342b0.~SettingT();
}
}   // namespace f4m_142bb76e0

// @f4 0x142bb7720
namespace f4m_142bb7720 {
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

// The INI setting "fGeneticBlendFactorSkinTone:Facegen".
extern SettingT<INISettingCollection> DAT_143734250;

// Exit-time destructor of the INI setting "fGeneticBlendFactorSkinTone:Facegen".  src: STRING "fGeneticBlendFactorSkinTone:Facegen" (the setting's key)
void DestroyINISetting_fGeneticBlendFactorSkinTone_Facegen()
{
    DAT_143734250.~SettingT();
}
}   // namespace f4m_142bb7720

// @f4 0x142bb7760
namespace f4m_142bb7760 {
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

// The INI setting "fGeneticBlendFactorWeight:Facegen".
extern SettingT<INISettingCollection> DAT_143734268;

// Exit-time destructor of the INI setting "fGeneticBlendFactorWeight:Facegen".  src: STRING "fGeneticBlendFactorWeight:Facegen" (the setting's key)
void DestroyINISetting_fGeneticBlendFactorWeight_Facegen()
{
    DAT_143734268.~SettingT();
}
}   // namespace f4m_142bb7760

// @f4 0x142bb77a0
namespace f4m_142bb77a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a012d0;
void FUN_141b41e60(void *object);

void FUN_142bb77a0() { FUN_141b41e60(&DAT_145a012d0); }
}   // namespace f4m_142bb77a0

// @f4 0x142bb77b0
namespace f4m_142bb77b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb77b0()
{
}
}   // namespace f4m_142bb77b0

// @f4 0x142bb77c0
namespace f4m_142bb77c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb77c0()
{
}
}   // namespace f4m_142bb77c0

// @f4 0x142bb77d0
namespace f4m_142bb77d0 {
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

// The INI setting "bEnableTreeAnimations:Trees".
extern SettingT<INISettingCollection> DAT_143734330;

// Exit-time destructor of the INI setting "bEnableTreeAnimations:Trees".  src: STRING "bEnableTreeAnimations:Trees" (the setting's key)
void DestroyINISetting_bEnableTreeAnimations_Trees()
{
    DAT_143734330.~SettingT();
}
}   // namespace f4m_142bb77d0

// @f4 0x142bb7810
namespace f4m_142bb7810 {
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

// The INI setting "bEnableTrees:Trees".
extern SettingT<INISettingCollection> DAT_143734318;

// Exit-time destructor of the INI setting "bEnableTrees:Trees".  src: STRING "bEnableTrees:Trees" (the setting's key)
void DestroyINISetting_bEnableTrees_Trees()
{
    DAT_143734318.~SettingT();
}
}   // namespace f4m_142bb7810

// @f4 0x142bb7850
namespace f4m_142bb7850 {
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

// The INI setting "bForceFullDetail:Trees".
extern SettingT<INISettingCollection> DAT_143734348;

// Exit-time destructor of the INI setting "bForceFullDetail:Trees".  src: STRING "bForceFullDetail:Trees" (the setting's key)
void DestroyINISetting_bForceFullDetail_Trees()
{
    DAT_143734348.~SettingT();
}
}   // namespace f4m_142bb7850

// @f4 0x142bb7890
namespace f4m_142bb7890 {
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

// The INI setting "bPickSkinnedTrees:Trees".
extern SettingT<INISettingCollection> DAT_143734360;

// Exit-time destructor of the INI setting "bPickSkinnedTrees:Trees".  src: STRING "bPickSkinnedTrees:Trees" (the setting's key)
void DestroyINISetting_bPickSkinnedTrees_Trees()
{
    DAT_143734360.~SettingT();
}
}   // namespace f4m_142bb7890

// @f4 0x142bb7b10
namespace f4m_142bb7b10 {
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
void FUN_142bb7b10()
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
}   // namespace f4m_142bb7b10

// @f4 0x142bb7ee0
namespace f4m_142bb7ee0 {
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
void DestroyNiPtrArray_142bb7ee0() {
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
}   // namespace f4m_142bb7ee0

// @f4 0x142bb7f40
namespace f4m_142bb7f40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb7f40()
{
}
}   // namespace f4m_142bb7f40

// @f4 0x142bb7f50
namespace f4m_142bb7f50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb7f50()
{
}
}   // namespace f4m_142bb7f50

// @f4 0x142bb7f60
namespace f4m_142bb7f60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb7f60()
{
}
}   // namespace f4m_142bb7f60

// @f4 0x142bb7f70
namespace f4m_142bb7f70 {
// A global BSTArray: the shared heap block followed by the element count.
struct GlobalArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

extern GlobalArray DAT_145a01388;

void FUN_14069ac30(GlobalArray* array, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit-time destructor of the global array: destroys the elements, frees the block, then runs the base destructors.
void FUN_142bb7f70()
{
    if (DAT_145a01388.data)
    {
        FUN_14069ac30(&DAT_145a01388, 0, DAT_145a01388.size);
        DAT_145a01388.Deallocate();
        DAT_145a01388.size = 0;
    }
    FUN_141b10fc0(&DAT_145a01388);
    FUN_141b11250(&DAT_145a01388);
}
}   // namespace f4m_142bb7f70

// @f4 0x142bb7fd0
namespace f4m_142bb7fd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb7fd0()
{
}
}   // namespace f4m_142bb7fd0

// @f4 0x142bb7fe0
namespace f4m_142bb7fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a014d8;
void FUN_1402d1cf0(void *object);

void FUN_142bb7fe0() { FUN_1402d1cf0(&DAT_145a014d8); }
}   // namespace f4m_142bb7fe0

// @f4 0x142bb7ff0
namespace f4m_142bb7ff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a01468;
void FUN_1402d1cf0(void *object);

void FUN_142bb7ff0() { FUN_1402d1cf0(&DAT_145a01468); }
}   // namespace f4m_142bb7ff0
