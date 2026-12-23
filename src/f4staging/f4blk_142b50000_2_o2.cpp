// src/f4staging/f4blk_142b50000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142b52000
namespace f4m_142b52000 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "fRangingCompanionFailsAtDistanceRatio".
extern SettingT<GameSettingCollection> DAT_1436cc430;

// Exit-time destructor of the game setting "fRangingCompanionFailsAtDistanceRatio".  src: STRING "fRangingCompanionFailsAtDistanceRatio" (the setting's key)
void DestroyGameSetting_fRangingCompanionFailsAtDistanceRatio()
{
    DAT_1436cc430.~SettingT();
}
}   // namespace f4m_142b52000

// @f4 0x142b52040
namespace f4m_142b52040 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "fRangingGoalRadiusSC".
extern SettingT<GameSettingCollection> DAT_1436cc328;

// Exit-time destructor of the game setting "fRangingGoalRadiusSC".  src: STRING "fRangingGoalRadiusSC" (the setting's key)
void DestroyGameSetting_fRangingGoalRadiusSC()
{
    DAT_1436cc328.~SettingT();
}
}   // namespace f4m_142b52040

// @f4 0x142b52080
namespace f4m_142b52080 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "fRangingLeaderLOSHScaleSC".
extern SettingT<GameSettingCollection> DAT_1436cc388;

// Exit-time destructor of the game setting "fRangingLeaderLOSHScaleSC".  src: STRING "fRangingLeaderLOSHScaleSC" (the setting's key)
void DestroyGameSetting_fRangingLeaderLOSHScaleSC()
{
    DAT_1436cc388.~SettingT();
}
}   // namespace f4m_142b52080

// @f4 0x142b520c0
namespace f4m_142b520c0 {
struct GameSetting
{
    const void* dispatch;
    uint64_t value;
    const char* name;
};

struct GameSettingCollection;
struct GameSettingCollectionDispatch
{
    void (*destroy)(GameSettingCollection* collection);
    bool (*add)(GameSettingCollection* collection, GameSetting* setting);
    bool (*remove)(GameSettingCollection* collection, GameSetting* setting);
};

struct GameSettingCollection
{
    const GameSettingCollectionDispatch* dispatch;
};

extern GameSetting DAT_1436cc448;
extern GameSettingCollection* DAT_1458e1030;
extern const char DAT_142c4a918[];

void FUN_1400240b0();
void FUN_141c91ef0(GameSetting* setting);

void FUN_142b520c0()
{
    DAT_1436cc448.dispatch = DAT_142c4a918;
    FUN_1400240b0();
    GameSettingCollection* collection = DAT_1458e1030;
    collection->dispatch->remove(collection, &DAT_1436cc448);
    return FUN_141c91ef0(&DAT_1436cc448);
}
}   // namespace f4m_142b520c0

// @f4 0x142b52100
namespace f4m_142b52100 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "fRangingSearchDistanceSC".
extern SettingT<GameSettingCollection> DAT_1436cc2f8;

// Exit-time destructor of the game setting "fRangingSearchDistanceSC".  src: STRING "fRangingSearchDistanceSC" (the setting's key)
void DestroyGameSetting_fRangingSearchDistanceSC()
{
    DAT_1436cc2f8.~SettingT();
}
}   // namespace f4m_142b52100

// @f4 0x142b52140
namespace f4m_142b52140 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "fRangingStickyHScaleSC".
extern SettingT<GameSettingCollection> DAT_1436cc340;

// Exit-time destructor of the game setting "fRangingStickyHScaleSC".  src: STRING "fRangingStickyHScaleSC" (the setting's key)
void DestroyGameSetting_fRangingStickyHScaleSC()
{
    DAT_1436cc340.~SettingT();
}
}   // namespace f4m_142b52140

// @f4 0x142b52180
namespace f4m_142b52180 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "fRangingTargetDirDoesNotCrossLeaderHScaleSC".
extern SettingT<GameSettingCollection> DAT_1436cc3b8;

// Exit-time destructor of the game setting "fRangingTargetDirDoesNotCrossLeaderHScaleSC".  src: STRING "fRangingTargetDirDoesNotCrossLeaderHScaleSC" (the setting's key)
void DestroyGameSetting_fRangingTargetDirDoesNotCrossLeaderHScaleSC()
{
    DAT_1436cc3b8.~SettingT();
}
}   // namespace f4m_142b52180

// @f4 0x142b521c0
namespace f4m_142b521c0 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "fRangingTargetInCameraFrustumHScaleSC".
extern SettingT<GameSettingCollection> DAT_1436cc3a0;

// Exit-time destructor of the game setting "fRangingTargetInCameraFrustumHScaleSC".  src: STRING "fRangingTargetInCameraFrustumHScaleSC" (the setting's key)
void DestroyGameSetting_fRangingTargetInCameraFrustumHScaleSC()
{
    DAT_1436cc3a0.~SettingT();
}
}   // namespace f4m_142b521c0

// @f4 0x142b52200
namespace f4m_142b52200 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "fRangingearchHeightSC".
extern SettingT<GameSettingCollection> DAT_1436cc310;

// Exit-time destructor of the game setting "fRangingearchHeightSC".  src: STRING "fRangingearchHeightSC" (the setting's key)
void DestroyGameSetting_fRangingearchHeightSC()
{
    DAT_1436cc310.~SettingT();
}
}   // namespace f4m_142b52200

// @f4 0x142b52240
namespace f4m_142b52240 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "uRangingCompanionFailsBeforeWarpAttempt".
extern SettingT<GameSettingCollection> DAT_1436cc418;

// Exit-time destructor of the game setting "uRangingCompanionFailsBeforeWarpAttempt".  src: STRING "uRangingCompanionFailsBeforeWarpAttempt" (the setting's key)
void DestroyGameSetting_uRangingCompanionFailsBeforeWarpAttempt()
{
    DAT_1436cc418.~SettingT();
}
}   // namespace f4m_142b52240

// @f4 0x142b52280
namespace f4m_142b52280 {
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

void FUN_142b52280()
{
    int32_t remaining = 0x1fffff;
    ResourceSlot* slot = DAT_1438cd038 + 0x200000;
    do
    {
        Resource* resource = (--slot)->resource;
        if (resource && ((_InterlockedExchangeAdd(&resource->referenceFlags, -1) - 1) & 0x3ff) == 0)
            resource->DeleteThis();
    } while (--remaining >= 0);
}
}   // namespace f4m_142b52280

// @f4 0x142b522e0
namespace f4m_142b522e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b522e0()
{
}
}   // namespace f4m_142b522e0

// @f4 0x142b522f0
namespace f4m_142b522f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b522f0()
{
}
}   // namespace f4m_142b522f0

// @f4 0x142b52300
namespace f4m_142b52300 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52300()
{
}
}   // namespace f4m_142b52300

// @f4 0x142b52310
namespace f4m_142b52310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52310()
{
}
}   // namespace f4m_142b52310

// @f4 0x142b52320
namespace f4m_142b52320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52320()
{
}
}   // namespace f4m_142b52320

// @f4 0x142b52330
namespace f4m_142b52330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52330()
{
}
}   // namespace f4m_142b52330

// @f4 0x142b52340
namespace f4m_142b52340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142b52340() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142b52340

// @f4 0x142b52350
namespace f4m_142b52350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceb90;
void FUN_141b41e60(void *object);

void FUN_142b52350() { FUN_141b41e60(&DAT_1458ceb90); }
}   // namespace f4m_142b52350

// @f4 0x142b52360
namespace f4m_142b52360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceba0;
void FUN_141b41e60(void *object);

void FUN_142b52360() { FUN_141b41e60(&DAT_1458ceba0); }
}   // namespace f4m_142b52360

// @f4 0x142b52370
namespace f4m_142b52370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142b52370() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142b52370

// @f4 0x142b52380
namespace f4m_142b52380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceb98;
void FUN_141b41e60(void *object);

void FUN_142b52380() { FUN_141b41e60(&DAT_1458ceb98); }
}   // namespace f4m_142b52380

// @f4 0x142b52390
namespace f4m_142b52390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceba8;
void FUN_141b41e60(void *object);

void FUN_142b52390() { FUN_141b41e60(&DAT_1458ceba8); }
}   // namespace f4m_142b52390

// @f4 0x142b523a0
namespace f4m_142b523a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142b523a0() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142b523a0

// @f4 0x142b523b0
namespace f4m_142b523b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142b523b0() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142b523b0

// @f4 0x142b523c0
namespace f4m_142b523c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142b523c0() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142b523c0

// @f4 0x142b523d0
namespace f4m_142b523d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142b523d0() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142b523d0

// @f4 0x142b523e0
namespace f4m_142b523e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142b523e0() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142b523e0

// @f4 0x142b523f0
namespace f4m_142b523f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142b523f0() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142b523f0

// @f4 0x142b52400
namespace f4m_142b52400 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142b52400() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142b52400

// @f4 0x142b52410
namespace f4m_142b52410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142b52410() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142b52410

// @f4 0x142b52420
namespace f4m_142b52420 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142b52420() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142b52420

// @f4 0x142b52430
namespace f4m_142b52430 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_1458cebc0;

void FUN_142b52430()
{
    DAT_1458cebc0 = &DAT_142c49858;
}
}   // namespace f4m_142b52430

// @f4 0x142b52440
namespace f4m_142b52440 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_1458cebb0;

void FUN_142b52440()
{
    DAT_1458cebb0 = &DAT_142c49d38;
}
}   // namespace f4m_142b52440

// @f4 0x142b52450
namespace f4m_142b52450 {
struct ReferenceCount;
struct ReferenceMethods
{
    void (*Destroy)(ReferenceCount*);
    void (*DeleteThis)(ReferenceCount*);
};

struct ReferenceCount
{
    ReferenceMethods* methods;
    long packedCount;
};

struct HandleEntry
{
    ReferenceCount* object;
    uint32_t handle;
    uint32_t nextFree;
};

static const int32_t handleCapacity = 0x200000;
extern HandleEntry DAT_1458cd038[];

void FUN_142b52450()
{
    int32_t remaining = handleCapacity - 1;
    uintptr_t entry = reinterpret_cast<uintptr_t>(DAT_1458cd038);
    do
    {
        entry -= sizeof(HandleEntry);
        ReferenceCount* object = reinterpret_cast<HandleEntry*>(entry)->object;
        if (object && !(_InterlockedDecrement(&object->packedCount) & 0x3ff))
            object->methods->DeleteThis(object);
    }
    while (--remaining >= 0);
}
}   // namespace f4m_142b52450

// @f4 0x142b524b0
namespace f4m_142b524b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b524b0()
{
}
}   // namespace f4m_142b524b0

// @f4 0x142b524c0
namespace f4m_142b524c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b524c0()
{
}
}   // namespace f4m_142b524c0

// @f4 0x142b524d0
namespace f4m_142b524d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b524d0()
{
}
}   // namespace f4m_142b524d0

// @f4 0x142b524e0
namespace f4m_142b524e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b524e0()
{
}
}   // namespace f4m_142b524e0

// @f4 0x142b524f0
namespace f4m_142b524f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b524f0()
{
}
}   // namespace f4m_142b524f0

// @f4 0x142b52500
namespace f4m_142b52500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52500()
{
}
}   // namespace f4m_142b52500

// @f4 0x142b52510
namespace f4m_142b52510 {
// The destructor of a static array of handle entries, written out as the function the compiler generates,
// because the checker binds only placeholders: it releases the entries from the last to the first.


class BSHandleRefObject  // src: RTTI
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;  // low 10 bits: references; bit 10: a handle is active
};

class HandleEntry
{
public:
    ~HandleEntry()
    {
        BSHandleRefObject* released = object;
        if (released && (_InterlockedDecrement(&released->refCount) & 0x3FF) == 0)
            released->DeleteThis();
    }

    unsigned int bits;
    unsigned char unknown004[4];
    BSHandleRefObject* object;
};

extern HandleEntry DAT_1438cd030[0x200000];

void FUN_142b52510()
{
    HandleEntry* entry = DAT_1438cd030 + 0x200000;
    for (int count = 0x1FFFFF; count >= 0; --count)
    {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace f4m_142b52510

// @f4 0x142b52570
namespace f4m_142b52570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52570()
{
}
}   // namespace f4m_142b52570

// @f4 0x142b52580
namespace f4m_142b52580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52580()
{
}
}   // namespace f4m_142b52580

// @f4 0x142b52590
namespace f4m_142b52590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ced80;
void FUN_141b41e60(void *object);

void FUN_142b52590() { FUN_141b41e60(&DAT_1458ced80); }
}   // namespace f4m_142b52590

// @f4 0x142b525a0
namespace f4m_142b525a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b525a0()
{
}
}   // namespace f4m_142b525a0

// @f4 0x142b525b0
namespace f4m_142b525b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b525b0()
{
}
}   // namespace f4m_142b525b0

// @f4 0x142b525c0
namespace f4m_142b525c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ced90;
void FUN_141b41e60(void *object);

void FUN_142b525c0() { FUN_141b41e60(&DAT_1458ced90); }
}   // namespace f4m_142b525c0

// @f4 0x142b525d0
namespace f4m_142b525d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cedb0;
void FUN_141b41e60(void *object);

void FUN_142b525d0() { FUN_141b41e60(&DAT_1458cedb0); }
}   // namespace f4m_142b525d0

// @f4 0x142b525e0
namespace f4m_142b525e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cedb8;
void FUN_141b41e60(void *object);

void FUN_142b525e0() { FUN_141b41e60(&DAT_1458cedb8); }
}   // namespace f4m_142b525e0

// @f4 0x142b525f0
namespace f4m_142b525f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cedc0;
void FUN_141b41e60(void *object);

void FUN_142b525f0() { FUN_141b41e60(&DAT_1458cedc0); }
}   // namespace f4m_142b525f0

// @f4 0x142b52600
namespace f4m_142b52600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cedc8;
void FUN_141b41e60(void *object);

void FUN_142b52600() { FUN_141b41e60(&DAT_1458cedc8); }
}   // namespace f4m_142b52600

// @f4 0x142b52610
namespace f4m_142b52610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceda8;
void FUN_141b41e60(void *object);

void FUN_142b52610() { FUN_141b41e60(&DAT_1458ceda8); }
}   // namespace f4m_142b52610

// @f4 0x142b52620
namespace f4m_142b52620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cedd0;
void FUN_141b41e60(void *object);

void FUN_142b52620() { FUN_141b41e60(&DAT_1458cedd0); }
}   // namespace f4m_142b52620

// @f4 0x142b52630
namespace f4m_142b52630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ced98;
void FUN_141b41e60(void *object);

void FUN_142b52630() { FUN_141b41e60(&DAT_1458ced98); }
}   // namespace f4m_142b52630

// @f4 0x142b52640
namespace f4m_142b52640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceda0;
void FUN_141b41e60(void *object);

void FUN_142b52640() { FUN_141b41e60(&DAT_1458ceda0); }
}   // namespace f4m_142b52640

// @f4 0x142b52650
namespace f4m_142b52650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cedd8;
void FUN_141b41e60(void *object);

void FUN_142b52650() { FUN_141b41e60(&DAT_1458cedd8); }
}   // namespace f4m_142b52650

// @f4 0x142b52660
namespace f4m_142b52660 {
class BSHandleRefObject142b52660 {
public:
    virtual ~BSHandleRefObject142b52660();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b52660 {
    BSHandleRefObject142b52660* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b52660 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b52660()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b52660* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b52660* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b52660

// @f4 0x142b52700
namespace f4m_142b52700 {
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

// The INI setting "bWarnOnRemoveInvalidMod:General".
extern SettingT<INISettingCollection> DAT_1436cde30;

// Exit-time destructor of the INI setting "bWarnOnRemoveInvalidMod:General".  src: STRING "bWarnOnRemoveInvalidMod:General" (the setting's key)
void DestroyINISetting_bWarnOnRemoveInvalidMod_General()
{
    DAT_1436cde30.~SettingT();
}
}   // namespace f4m_142b52700

// @f4 0x142b52740
namespace f4m_142b52740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52740()
{
}
}   // namespace f4m_142b52740

// @f4 0x142b52750
namespace f4m_142b52750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52750()
{
}
}   // namespace f4m_142b52750

// @f4 0x142b52760
namespace f4m_142b52760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceeb8;
void FUN_140045a90(void *object);

void FUN_142b52760() { FUN_140045a90(&DAT_1458ceeb8); }
}   // namespace f4m_142b52760

// @f4 0x142b52770
namespace f4m_142b52770 {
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

// The INI setting "strPluginsFileHeader:General".
extern SettingT<INISettingCollection> DAT_1436cded0;

// Exit-time destructor of the INI setting "strPluginsFileHeader:General".  src: STRING "strPluginsFileHeader:General" (the setting's key)
void DestroyINISetting_strPluginsFileHeader_General()
{
    DAT_1436cded0.~SettingT();
}
}   // namespace f4m_142b52770

// @f4 0x142b527b0
namespace f4m_142b527b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436cdf18;
void FUN_1400485f0(void *object);

void FUN_142b527b0() { FUN_1400485f0(&DAT_1436cdf18); }
}   // namespace f4m_142b527b0

// @f4 0x142b527c0
namespace f4m_142b527c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b527c0()
{
}
}   // namespace f4m_142b527c0

// @f4 0x142b527d0
namespace f4m_142b527d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b527d0()
{
}
}   // namespace f4m_142b527d0

// @f4 0x142b527e0
namespace f4m_142b527e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b527e0()
{
}
}   // namespace f4m_142b527e0

// @f4 0x142b527f0
namespace f4m_142b527f0 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "iLootJoyEpicCollectionLevelsAllowedBelow".
extern SettingT<GameSettingCollection> DAT_1436ce0f8;

// Exit-time destructor of the game setting "iLootJoyEpicCollectionLevelsAllowedBelow".  src: STRING "iLootJoyEpicCollectionLevelsAllowedBelow" (the setting's key)
void DestroyGameSetting_iLootJoyEpicCollectionLevelsAllowedBelow()
{
    DAT_1436ce0f8.~SettingT();
}
}   // namespace f4m_142b527f0

// @f4 0x142b52870
namespace f4m_142b52870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52870()
{
}
}   // namespace f4m_142b52870

// @f4 0x142b52880
namespace f4m_142b52880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52880()
{
}
}   // namespace f4m_142b52880

// @f4 0x142b528d0
namespace f4m_142b528d0 {
class BSHandleRefObject142b528d0 {
public:
    virtual ~BSHandleRefObject142b528d0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b528d0 {
    BSHandleRefObject142b528d0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b528d0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b528d0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b528d0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b528d0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b528d0

// @f4 0x142b52960
namespace f4m_142b52960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cf090;
void FUN_1402d1cf0(void *object);

void FUN_142b52960() { FUN_1402d1cf0(&DAT_1458cf090); }
}   // namespace f4m_142b52960

// @f4 0x142b52980
namespace f4m_142b52980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436ce460;
void FUN_140056320(void *object);

void FUN_142b52980() { FUN_140056320(&DAT_1436ce460); }
}   // namespace f4m_142b52980

// @f4 0x142b52990
namespace f4m_142b52990 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52990()
{
}
}   // namespace f4m_142b52990

// @f4 0x142b529a0
namespace f4m_142b529a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b529a0()
{
}
}   // namespace f4m_142b529a0

// @f4 0x142b529b0
namespace f4m_142b529b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cf0e8;
void FUN_141b41e60(void *object);

void FUN_142b529b0() { FUN_141b41e60(&DAT_1458cf0e8); }
}   // namespace f4m_142b529b0

// @f4 0x142b529c0
namespace f4m_142b529c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cf0e0;
void FUN_141b41e60(void *object);

void FUN_142b529c0() { FUN_141b41e60(&DAT_1458cf0e0); }
}   // namespace f4m_142b529c0

// @f4 0x142b529d0
namespace f4m_142b529d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4c728;
extern void* DAT_1436ce4f8;

void FUN_142b529d0()
{
    DAT_1436ce4f8 = &DAT_142c4c728;
}
}   // namespace f4m_142b529d0

// @f4 0x142b529e0
namespace f4m_142b529e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b529e0()
{
}
}   // namespace f4m_142b529e0

// @f4 0x142b529f0
namespace f4m_142b529f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b529f0()
{
}
}   // namespace f4m_142b529f0

// @f4 0x142b52a00
namespace f4m_142b52a00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4c728;
extern void* DAT_1436ce7b0;

void FUN_142b52a00()
{
    DAT_1436ce7b0 = &DAT_142c4c728;
}
}   // namespace f4m_142b52a00

// @f4 0x142b52a10
namespace f4m_142b52a10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52a10()
{
}
}   // namespace f4m_142b52a10

// @f4 0x142b52a20
namespace f4m_142b52a20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52a20()
{
}
}   // namespace f4m_142b52a20

// @f4 0x142b52a30
namespace f4m_142b52a30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52a30()
{
}
}   // namespace f4m_142b52a30

// @f4 0x142b52a40
namespace f4m_142b52a40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52a40()
{
}
}   // namespace f4m_142b52a40

// @f4 0x142b52a50
namespace f4m_142b52a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436ceb40;
void FUN_140065230(void *object);

void FUN_142b52a50() { FUN_140065230(&DAT_1436ceb40); }
}   // namespace f4m_142b52a50

// @f4 0x142b52a60
namespace f4m_142b52a60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52a60()
{
}
}   // namespace f4m_142b52a60

// @f4 0x142b52a70
namespace f4m_142b52a70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b52a70()
{
}
}   // namespace f4m_142b52a70

// @f4 0x142b52a80
namespace f4m_142b52a80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cfff0;
void FUN_14069b100(void *object);

void FUN_142b52a80() { FUN_14069b100(&DAT_1458cfff0); }
}   // namespace f4m_142b52a80

// @f4 0x142b52a90
namespace f4m_142b52a90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cf1e0;
void FUN_1404a8ee0(void *object);

void FUN_142b52a90() { FUN_1404a8ee0(&DAT_1458cf1e0); }
}   // namespace f4m_142b52a90

// @f4 0x142b52ae0
namespace f4m_142b52ae0 {
class BGSDualCastData;

// Creates forms of one type.  src: RTTI
class IFormFactory
{
public:
    virtual void* Create();
};

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(IFormFactory* factory);

// The factory for one form class and form type.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};

extern ConcreteFormFactory<BGSDualCastData, 0x85> DAT_1436cef00;

// At-exit destructor of the dual cast data factory: unregisters form type 0x85.
void FUN_142b52ae0()
{
    DAT_1436cef00.ConcreteFormFactory<BGSDualCastData, 0x85>::~ConcreteFormFactory();
}
}   // namespace f4m_142b52ae0

// @f4 0x142b52b30
namespace f4m_142b52b30 {
extern void* DAT_1436cf880;
extern void* DAT_142c4df50[];
extern void* DAT_142c4df38[];
void FUN_140d3e590(void* apThis);

void FUN_142b52b30()
{
	DAT_1436cf880 = DAT_142c4df50;
	FUN_140d3e590(&DAT_1436cf880);
	DAT_1436cf880 = DAT_142c4df38;
}
}   // namespace f4m_142b52b30

// @f4 0x142b52b70
namespace f4m_142b52b70 {
class BSHandleRefObject142b52b70 {
public:
    virtual ~BSHandleRefObject142b52b70();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b52b70 {
    BSHandleRefObject142b52b70* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b52b70 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b52b70()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b52b70* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b52b70* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b52b70
