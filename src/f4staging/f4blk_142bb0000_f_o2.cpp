// src/f4staging/f4blk_142bb0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bbf070
namespace f4m_142bbf070 {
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

// The INI setting "fFadeSeconds:TerrainManager".
extern SettingT<INISettingCollection> DAT_143749958;

// Exit-time destructor of the INI setting "fFadeSeconds:TerrainManager".  src: STRING "fFadeSeconds:TerrainManager" (the setting's key)
void DestroyINISetting_fFadeSeconds_TerrainManager()
{
    DAT_143749958.~SettingT();
}
}   // namespace f4m_142bbf070

// @f4 0x142bbf0f0
namespace f4m_142bbf0f0 {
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

// src: STRING "fTreeLoadDistance:TerrainManager" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143749910;

void SettingDestructor_fTreeLoadDistance_TerrainManager()
{
    DAT_143749910 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_143749910);

    FUN_141c91ef0(&DAT_143749910);
}
}   // namespace f4m_142bbf0f0

// @f4 0x142bbf1e0
namespace f4m_142bbf1e0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_145a54578;

void FUN_142bbf1e0()
{
    DeleteCriticalSection(&DAT_145a54578);
}
}   // namespace f4m_142bbf1e0

// @f4 0x142bbf220
namespace f4m_142bbf220 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a545a0;
void FUN_141b41e60(void *object);

void FUN_142bbf220() { FUN_141b41e60(&DAT_145a545a0); }
}   // namespace f4m_142bbf220

// @f4 0x142bbf2a0
namespace f4m_142bbf2a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbf2a0()
{
}
}   // namespace f4m_142bbf2a0

// @f4 0x142bbf2b0
namespace f4m_142bbf2b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbf2b0()
{
}
}   // namespace f4m_142bbf2b0

// @f4 0x142bbf2c0
namespace f4m_142bbf2c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbf2c0()
{
}
}   // namespace f4m_142bbf2c0

// @f4 0x142bbf2d0
namespace f4m_142bbf2d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbf2d0()
{
}
}   // namespace f4m_142bbf2d0

// @f4 0x142bbf2e0
namespace f4m_142bbf2e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbf2e0()
{
}
}   // namespace f4m_142bbf2e0

// @f4 0x142bbf2f0
namespace f4m_142bbf2f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbf2f0()
{
}
}   // namespace f4m_142bbf2f0

// @f4 0x142bbf300
namespace f4m_142bbf300 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbf300()
{
}
}   // namespace f4m_142bbf300

// @f4 0x142bbf310
namespace f4m_142bbf310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbf310()
{
}
}   // namespace f4m_142bbf310

// @f4 0x142bbf320
namespace f4m_142bbf320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14374a068;
void FUN_1407d52d0(void *object);

void FUN_142bbf320() { FUN_1407d52d0(&DAT_14374a068); }
}   // namespace f4m_142bbf320

// @f4 0x142bbf330
namespace f4m_142bbf330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a57a18;
void FUN_141b41e60(void *object);

void FUN_142bbf330() { FUN_141b41e60(&DAT_145a57a18); }
}   // namespace f4m_142bbf330

// @f4 0x142bbf340
namespace f4m_142bbf340 {
extern uint32_t DAT_143749fe0;
extern uint64_t DAT_143749fe8;
extern uint32_t DAT_14374a058;

void FUN_1407d5a50(uint32_t* object, uint32_t mode, uint32_t value);
void FUN_141b11be0(uint32_t* object);
void FUN_141b10fc0(uint32_t* state);

void FUN_142bbf340()
{
    if ((DAT_143749fe0 & 0x80000000u) != 0 || DAT_143749fe8 != 0)
    {
        FUN_1407d5a50(&DAT_143749fe0, 0, DAT_14374a058);
        FUN_141b11be0(&DAT_143749fe0);
        DAT_14374a058 = 0;
    }
    FUN_141b10fc0(&DAT_14374a058);
}
}   // namespace f4m_142bbf340

// @f4 0x142bbf3a0
namespace f4m_142bbf3a0 {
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

// The INI setting "fWaterAudioFadeInSeconds:Audio".
extern SettingT<INISettingCollection> DAT_143749f50;

// Exit-time destructor of the INI setting "fWaterAudioFadeInSeconds:Audio".  src: STRING "fWaterAudioFadeInSeconds:Audio" (the setting's key)
void DestroyINISetting_fWaterAudioFadeInSeconds_Audio()
{
    DAT_143749f50.~SettingT();
}
}   // namespace f4m_142bbf3a0

// @f4 0x142bbf3e0
namespace f4m_142bbf3e0 {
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

// The INI setting "fWaterAudioFadeOutSeconds:Audio".
extern SettingT<INISettingCollection> DAT_143749f68;

// Exit-time destructor of the INI setting "fWaterAudioFadeOutSeconds:Audio".  src: STRING "fWaterAudioFadeOutSeconds:Audio" (the setting's key)
void DestroyINISetting_fWaterAudioFadeOutSeconds_Audio()
{
    DAT_143749f68.~SettingT();
}
}   // namespace f4m_142bbf3e0

// @f4 0x142bbf420
namespace f4m_142bbf420 {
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

// The INI setting "uWaterAudioAmbientAttenuation:Audio".
extern SettingT<INISettingCollection> DAT_143749fb0;

// Exit-time destructor of the INI setting "uWaterAudioAmbientAttenuation:Audio".  src: STRING "uWaterAudioAmbientAttenuation:Audio" (the setting's key)
void DestroyINISetting_uWaterAudioAmbientAttenuation_Audio()
{
    DAT_143749fb0.~SettingT();
}
}   // namespace f4m_142bbf420

// @f4 0x142bbf460
namespace f4m_142bbf460 {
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

// The INI setting "uWaterAudioAxisSamplePoints:Audio".
extern SettingT<INISettingCollection> DAT_143749f98;

// Exit-time destructor of the INI setting "uWaterAudioAxisSamplePoints:Audio".  src: STRING "uWaterAudioAxisSamplePoints:Audio" (the setting's key)
void DestroyINISetting_uWaterAudioAxisSamplePoints_Audio()
{
    DAT_143749f98.~SettingT();
}
}   // namespace f4m_142bbf460

// @f4 0x142bbf4a0
namespace f4m_142bbf4a0 {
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

// The INI setting "uWaterAudioSamplePointsToUse:Audio".
extern SettingT<INISettingCollection> DAT_143749f80;

// Exit-time destructor of the INI setting "uWaterAudioSamplePointsToUse:Audio".  src: STRING "uWaterAudioSamplePointsToUse:Audio" (the setting's key)
void DestroyINISetting_uWaterAudioSamplePointsToUse_Audio()
{
    DAT_143749f80.~SettingT();
}
}   // namespace f4m_142bbf4a0

// @f4 0x142bbf4e0
namespace f4m_142bbf4e0 {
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
void DestroyNiPtrArray_142bbf4e0() {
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
}   // namespace f4m_142bbf4e0

// @f4 0x142bbf590
namespace f4m_142bbf590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14374a1c0;
void FUN_140639f50(void *object);

void FUN_142bbf590() { FUN_140639f50(&DAT_14374a1c0); }
}   // namespace f4m_142bbf590

// @f4 0x142bbf5a0
namespace f4m_142bbf5a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14374a1f0;
void FUN_140639f50(void *object);

void FUN_142bbf5a0() { FUN_140639f50(&DAT_14374a1f0); }
}   // namespace f4m_142bbf5a0

// @f4 0x142bbf6f0
namespace f4m_142bbf6f0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a57ac0;
void FUN_140029990(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bbf6f0()
{
    if (DAT_145a57ac0.heap.data) {
        FUN_140029990(&DAT_145a57ac0, 0, DAT_145a57ac0.base.size);
        DAT_145a57ac0.heap.Deallocate();
        DAT_145a57ac0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57ac0.base);
    FUN_141b11250(&DAT_145a57ac0.heap);
}
}   // namespace f4m_142bbf6f0

// @f4 0x142bbf750
namespace f4m_142bbf750 {
// Object whose reference count is kept in the low ten bits of a flags word.
struct CountedObject
{
    virtual ~CountedObject();
    virtual void DeleteThis();

    long refCountAndFlags;  // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One slot of the global table.
struct TableSlot
{
    CountedObject* object;
    uint64_t data;

    ~TableSlot()
    {
        if (object)
            object->DecRef();
    }
};

extern TableSlot DAT_1438cd038[0x200000];

// Releases the global table's slots at exit, last to first.
void FUN_142bbf750()
{
    int i = 0x1fffff;
    TableSlot* slot = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~TableSlot();
    }
}
}   // namespace f4m_142bbf750

// @f4 0x142bbf800
namespace f4m_142bbf800 {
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

// The INI setting "bAutoWaterSilhouetteReflections:Water".
extern SettingT<INISettingCollection> DAT_14374a6c0;

// Exit-time destructor of the INI setting "bAutoWaterSilhouetteReflections:Water".  src: STRING "bAutoWaterSilhouetteReflections:Water" (the setting's key)
void DestroyINISetting_bAutoWaterSilhouetteReflections_Water()
{
    DAT_14374a6c0.~SettingT();
}
}   // namespace f4m_142bbf800

// @f4 0x142bbf840
namespace f4m_142bbf840 {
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

// The INI setting "bForceHighDetailReflections:Water".
extern SettingT<INISettingCollection> DAT_14374a6d8;

// Exit-time destructor of the INI setting "bForceHighDetailReflections:Water".  src: STRING "bForceHighDetailReflections:Water" (the setting's key)
void DestroyINISetting_bForceHighDetailReflections_Water()
{
    DAT_14374a6d8.~SettingT();
}
}   // namespace f4m_142bbf840

// @f4 0x142bbf880
namespace f4m_142bbf880 {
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

// The INI setting "bForceLowDetailReflections:Water".
extern SettingT<INISettingCollection> DAT_14374a6f0;

// Exit-time destructor of the INI setting "bForceLowDetailReflections:Water".  src: STRING "bForceLowDetailReflections:Water" (the setting's key)
void DestroyINISetting_bForceLowDetailReflections_Water()
{
    DAT_14374a6f0.~SettingT();
}
}   // namespace f4m_142bbf880

// @f4 0x142bbf8c0
namespace f4m_142bbf8c0 {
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

// The INI setting "bReflectExplosions:Water".
extern SettingT<INISettingCollection> DAT_14374a6a8;

// Exit-time destructor of the INI setting "bReflectExplosions:Water".  src: STRING "bReflectExplosions:Water" (the setting's key)
void DestroyINISetting_bReflectExplosions_Water()
{
    DAT_14374a6a8.~SettingT();
}
}   // namespace f4m_142bbf8c0

// @f4 0x142bbf900
namespace f4m_142bbf900 {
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

// The INI setting "bReflectLODLand:Water".
extern SettingT<INISettingCollection> DAT_14374a720;

// Exit-time destructor of the INI setting "bReflectLODLand:Water".  src: STRING "bReflectLODLand:Water" (the setting's key)
void DestroyINISetting_bReflectLODLand_Water()
{
    DAT_14374a720.~SettingT();
}
}   // namespace f4m_142bbf900

// @f4 0x142bbf940
namespace f4m_142bbf940 {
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

// The INI setting "bReflectLODObjects:Water".
extern SettingT<INISettingCollection> DAT_14374a738;

// Exit-time destructor of the INI setting "bReflectLODObjects:Water".  src: STRING "bReflectLODObjects:Water" (the setting's key)
void DestroyINISetting_bReflectLODObjects_Water()
{
    DAT_14374a738.~SettingT();
}
}   // namespace f4m_142bbf940

// @f4 0x142bbf980
namespace f4m_142bbf980 {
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

// The INI setting "bReflectLODTrees:Water".
extern SettingT<INISettingCollection> DAT_14374a750;

// Exit-time destructor of the INI setting "bReflectLODTrees:Water".  src: STRING "bReflectLODTrees:Water" (the setting's key)
void DestroyINISetting_bReflectLODTrees_Water()
{
    DAT_14374a750.~SettingT();
}
}   // namespace f4m_142bbf980

// @f4 0x142bbf9c0
namespace f4m_142bbf9c0 {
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

// The INI setting "bReflectSky:Water".
extern SettingT<INISettingCollection> DAT_14374a768;

// Exit-time destructor of the INI setting "bReflectSky:Water".  src: STRING "bReflectSky:Water" (the setting's key)
void DestroyINISetting_bReflectSky_Water()
{
    DAT_14374a768.~SettingT();
}
}   // namespace f4m_142bbf9c0

// @f4 0x142bbfa00
namespace f4m_142bbfa00 {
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

// The INI setting "bUseBulletWaterDisplacements:Water".
extern SettingT<INISettingCollection> DAT_14374a888;

// Exit-time destructor of the INI setting "bUseBulletWaterDisplacements:Water".  src: STRING "bUseBulletWaterDisplacements:Water" (the setting's key)
void DestroyINISetting_bUseBulletWaterDisplacements_Water()
{
    DAT_14374a888.~SettingT();
}
}   // namespace f4m_142bbfa00

// @f4 0x142bbfa40
namespace f4m_142bbfa40 {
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

// The INI setting "bUseCubeMapReflections:Water".
extern SettingT<INISettingCollection> DAT_14374a678;

// Exit-time destructor of the INI setting "bUseCubeMapReflections:Water".  src: STRING "bUseCubeMapReflections:Water" (the setting's key)
void DestroyINISetting_bUseCubeMapReflections_Water()
{
    DAT_14374a678.~SettingT();
}
}   // namespace f4m_142bbfa40

// @f4 0x142bbfa80
namespace f4m_142bbfa80 {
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

// The INI setting "bUsePerWorldSpaceWaterNoise:Water".
extern SettingT<INISettingCollection> DAT_14374a630;

// Exit-time destructor of the INI setting "bUsePerWorldSpaceWaterNoise:Water".  src: STRING "bUsePerWorldSpaceWaterNoise:Water" (the setting's key)
void DestroyINISetting_bUsePerWorldSpaceWaterNoise_Water()
{
    DAT_14374a630.~SettingT();
}
}   // namespace f4m_142bbfa80

// @f4 0x142bbfac0
namespace f4m_142bbfac0 {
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

// The INI setting "bUseWater:Water".
extern SettingT<INISettingCollection> DAT_14374a5b8;

// Exit-time destructor of the INI setting "bUseWater:Water".  src: STRING "bUseWater:Water" (the setting's key)
void DestroyINISetting_bUseWater_Water()
{
    DAT_14374a5b8.~SettingT();
}
}   // namespace f4m_142bbfac0

// @f4 0x142bbfb00
namespace f4m_142bbfb00 {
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

// src: STRING "bUseWaterDepth:Water" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374a618;

void SettingDestructor_bUseWaterDepth_Water()
{
    DAT_14374a618 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_14374a618);

    FUN_141c91ef0(&DAT_14374a618);
}
}   // namespace f4m_142bbfb00

// @f4 0x142bbfb40
namespace f4m_142bbfb40 {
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

// src: STRING "bUseWaterDisplacements:Water" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374a870;

void SettingDestructor_bUseWaterDisplacements_Water()
{
    DAT_14374a870 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_14374a870);

    FUN_141c91ef0(&DAT_14374a870);
}
}   // namespace f4m_142bbfb40

// @f4 0x142bbfb80
namespace f4m_142bbfb80 {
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

// The INI setting "bUseWaterHDR".
extern SettingT<INISettingCollection> DAT_14374a600;

// Exit-time destructor of the INI setting "bUseWaterHDR".  src: STRING "bUseWaterHDR" (the setting's key)
void DestroyINISetting_bUseWaterHDR()
{
    DAT_14374a600.~SettingT();
}
}   // namespace f4m_142bbfb80

// @f4 0x142bbfbc0
namespace f4m_142bbfbc0 {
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

// The INI setting "bUseWaterHiRes:Water".
extern SettingT<INISettingCollection> DAT_14374a5e8;

// Exit-time destructor of the INI setting "bUseWaterHiRes:Water".  src: STRING "bUseWaterHiRes:Water" (the setting's key)
void DestroyINISetting_bUseWaterHiRes_Water()
{
    DAT_14374a5e8.~SettingT();
}
}   // namespace f4m_142bbfbc0

// @f4 0x142bbfc00
namespace f4m_142bbfc00 {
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

// The INI setting "bUseWaterLOD:Water".
extern SettingT<INISettingCollection> DAT_14374a8a0;

// Exit-time destructor of the INI setting "bUseWaterLOD:Water".  src: STRING "bUseWaterLOD:Water" (the setting's key)
void DestroyINISetting_bUseWaterLOD_Water()
{
    DAT_14374a8a0.~SettingT();
}
}   // namespace f4m_142bbfc00

// @f4 0x142bbfc40
namespace f4m_142bbfc40 {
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

// The INI setting "bUseWaterReflectionBlur:Water".
extern SettingT<INISettingCollection> DAT_14374a660;

// Exit-time destructor of the INI setting "bUseWaterReflectionBlur:Water".  src: STRING "bUseWaterReflectionBlur:Water" (the setting's key)
void DestroyINISetting_bUseWaterReflectionBlur_Water()
{
    DAT_14374a660.~SettingT();
}
}   // namespace f4m_142bbfc40

// @f4 0x142bbfc80
namespace f4m_142bbfc80 {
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

// src: STRING "bUseWaterReflections:Water" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374a648;

void SettingDestructor_bUseWaterReflections_Water()
{
    DAT_14374a648 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_14374a648);

    FUN_141c91ef0(&DAT_14374a648);
}
}   // namespace f4m_142bbfc80

// @f4 0x142bbfcc0
namespace f4m_142bbfcc0 {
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

// src: STRING "bUseWaterRefractions:Water" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374a780;

void SettingDestructor_bUseWaterRefractions_Water()
{
    DAT_14374a780 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_14374a780);

    FUN_141c91ef0(&DAT_14374a780);
}
}   // namespace f4m_142bbfcc0

// @f4 0x142bbfd00
namespace f4m_142bbfd00 {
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

// The INI setting "bUseWaterShader:Water".
extern SettingT<INISettingCollection> DAT_14374a5d0;

// Exit-time destructor of the INI setting "bUseWaterShader:Water".  src: STRING "bUseWaterShader:Water" (the setting's key)
void DestroyINISetting_bUseWaterShader_Water()
{
    DAT_14374a5d0.~SettingT();
}
}   // namespace f4m_142bbfd00

// @f4 0x142bbfd40
namespace f4m_142bbfd40 {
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

// The INI setting "fCubeMapRefreshRate:Water".
extern SettingT<INISettingCollection> DAT_14374a708;

// Exit-time destructor of the INI setting "fCubeMapRefreshRate:Water".  src: STRING "fCubeMapRefreshRate:Water" (the setting's key)
void DestroyINISetting_fCubeMapRefreshRate_Water()
{
    DAT_14374a708.~SettingT();
}
}   // namespace f4m_142bbfd40

// @f4 0x142bbfd80
namespace f4m_142bbfd80 {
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

// The INI setting "fExteriorWaterReflectionThreshold:Water".
extern SettingT<INISettingCollection> DAT_14374a840;

// Exit-time destructor of the INI setting "fExteriorWaterReflectionThreshold:Water".  src: STRING "fExteriorWaterReflectionThreshold:Water" (the setting's key)
void DestroyINISetting_fExteriorWaterReflectionThreshold_Water()
{
    DAT_14374a840.~SettingT();
}
}   // namespace f4m_142bbfd80

// @f4 0x142bbfdc0
namespace f4m_142bbfdc0 {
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

// The INI setting "fInteriorWaterReflectionThreshold:Water".
extern SettingT<INISettingCollection> DAT_14374a858;

// Exit-time destructor of the INI setting "fInteriorWaterReflectionThreshold:Water".  src: STRING "fInteriorWaterReflectionThreshold:Water" (the setting's key)
void DestroyINISetting_fInteriorWaterReflectionThreshold_Water()
{
    DAT_14374a858.~SettingT();
}
}   // namespace f4m_142bbfdc0

// @f4 0x142bbfe00
namespace f4m_142bbfe00 {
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

// The INI setting "fSurfaceTileSize:Water".
extern SettingT<INISettingCollection> DAT_14374a798;

// Exit-time destructor of the INI setting "fSurfaceTileSize:Water".  src: STRING "fSurfaceTileSize:Water" (the setting's key)
void DestroyINISetting_fSurfaceTileSize_Water()
{
    DAT_14374a798.~SettingT();
}
}   // namespace f4m_142bbfe00

// @f4 0x142bbfe40
namespace f4m_142bbfe40 {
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

// The INI setting "fTileTextureDivisor:Water".
extern SettingT<INISettingCollection> DAT_14374a7b0;

// Exit-time destructor of the INI setting "fTileTextureDivisor:Water".  src: STRING "fTileTextureDivisor:Water" (the setting's key)
void DestroyINISetting_fTileTextureDivisor_Water()
{
    DAT_14374a7b0.~SettingT();
}
}   // namespace f4m_142bbfe40

// @f4 0x142bbfe80
namespace f4m_142bbfe80 {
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

// The INI setting "fWadingWaterQuadSize:Water".
extern SettingT<INISettingCollection> DAT_14374a7c8;

// Exit-time destructor of the INI setting "fWadingWaterQuadSize:Water".  src: STRING "fWadingWaterQuadSize:Water" (the setting's key)
void DestroyINISetting_fWadingWaterQuadSize_Water()
{
    DAT_14374a7c8.~SettingT();
}
}   // namespace f4m_142bbfe80

// @f4 0x142bbfec0
namespace f4m_142bbfec0 {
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

// The INI setting "fWadingWaterTextureRes:Water".
extern SettingT<INISettingCollection> DAT_14374a7e0;

// Exit-time destructor of the INI setting "fWadingWaterTextureRes:Water".  src: STRING "fWadingWaterTextureRes:Water" (the setting's key)
void DestroyINISetting_fWadingWaterTextureRes_Water()
{
    DAT_14374a7e0.~SettingT();
}
}   // namespace f4m_142bbfec0

// @f4 0x142bbff00
namespace f4m_142bbff00 {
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

// The INI setting "fWaterGroupHeightRange:Water".
extern SettingT<INISettingCollection> DAT_14374a7f8;

// Exit-time destructor of the INI setting "fWaterGroupHeightRange:Water".  src: STRING "fWaterGroupHeightRange:Water" (the setting's key)
void DestroyINISetting_fWaterGroupHeightRange_Water()
{
    DAT_14374a7f8.~SettingT();
}
}   // namespace f4m_142bbff00

// @f4 0x142bbff40
namespace f4m_142bbff40 {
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

// The INI setting "uSurfaceFPS:Water".
extern SettingT<INISettingCollection> DAT_14374a8b8;

// Exit-time destructor of the INI setting "uSurfaceFPS:Water".  src: STRING "uSurfaceFPS:Water" (the setting's key)
void DestroyINISetting_uSurfaceFPS_Water()
{
    DAT_14374a8b8.~SettingT();
}
}   // namespace f4m_142bbff40

// @f4 0x142bbff80
namespace f4m_142bbff80 {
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

// The INI setting "iWaterBlurAmount:Water".
extern SettingT<INISettingCollection> DAT_14374a690;

// Exit-time destructor of the INI setting "iWaterBlurAmount:Water".  src: STRING "iWaterBlurAmount:Water" (the setting's key)
void DestroyINISetting_iWaterBlurAmount_Water()
{
    DAT_14374a690.~SettingT();
}
}   // namespace f4m_142bbff80

// @f4 0x142bbffc0
namespace f4m_142bbffc0 {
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

// The INI setting "uMaxExteriorWaterReflections:Water".
extern SettingT<INISettingCollection> DAT_14374a810;

// Exit-time destructor of the INI setting "uMaxExteriorWaterReflections:Water".  src: STRING "uMaxExteriorWaterReflections:Water" (the setting's key)
void DestroyINISetting_uMaxExteriorWaterReflections_Water()
{
    DAT_14374a810.~SettingT();
}
}   // namespace f4m_142bbffc0
