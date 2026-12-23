// src/f4staging/f4blk_142bb0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bb6190
namespace f4m_142bb6190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459de468;
void FUN_1406670f0(void *object);

void FUN_142bb6190() { FUN_1406670f0(&DAT_1459de468); }
}   // namespace f4m_142bb6190

// @f4 0x142bb61a0
namespace f4m_142bb61a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ce9a90;
extern void* DAT_1459de448;

void FUN_142bb61a0()
{
    DAT_1459de448 = &DAT_142ce9a90;
}
}   // namespace f4m_142bb61a0

// @f4 0x142bb61b0
namespace f4m_142bb61b0 {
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
void DestroyNiPtrArray_142bb61b0() {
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
}   // namespace f4m_142bb61b0

// @f4 0x142bb6250
namespace f4m_142bb6250 {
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

// The game setting "bAllowBlinksDuringSpeech".
extern SettingT<GameSettingCollection> DAT_143733468;

// Exit-time destructor of the game setting "bAllowBlinksDuringSpeech".  src: STRING "bAllowBlinksDuringSpeech" (the setting's key)
void DestroyGameSetting_bAllowBlinksDuringSpeech()
{
    DAT_143733468.~SettingT();
}
}   // namespace f4m_142bb6250

// @f4 0x142bb62d0
namespace f4m_142bb62d0 {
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

// The game setting "fAllowedBlendLipMorphOutSpeedPerSecond".
extern SettingT<GameSettingCollection> DAT_1437334e0;

// Exit-time destructor of the game setting "fAllowedBlendLipMorphOutSpeedPerSecond".  src: STRING "fAllowedBlendLipMorphOutSpeedPerSecond" (the setting's key)
void DestroyGameSetting_fAllowedBlendLipMorphOutSpeedPerSecond()
{
    DAT_1437334e0.~SettingT();
}
}   // namespace f4m_142bb62d0

// @f4 0x142bb6310
namespace f4m_142bb6310 {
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

// The game setting "fBlendInTimeAtStartOfLine".
extern SettingT<GameSettingCollection> DAT_143733450;

// Exit-time destructor of the game setting "fBlendInTimeAtStartOfLine".  src: STRING "fBlendInTimeAtStartOfLine" (the setting's key)
void DestroyGameSetting_fBlendInTimeAtStartOfLine()
{
    DAT_143733450.~SettingT();
}
}   // namespace f4m_142bb6310

// @f4 0x142bb6350
namespace f4m_142bb6350 {
struct GameSetting;

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

struct GameSetting
{
    const void* const* dispatchTable;
};

extern const void* const DAT_142c4a918[];
extern GameSetting DAT_143733438;
extern GameSettingCollection* DAT_1458e1030;

void FUN_1400240b0();
void FUN_141c91ef0(GameSetting* setting);

void FUN_142bb6350()
{
    DAT_143733438.dispatchTable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143733438);
    FUN_141c91ef0(&DAT_143733438);
}
}   // namespace f4m_142bb6350

// @f4 0x142bb6390
namespace f4m_142bb6390 {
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

// The game setting "fBlendInTimeAtStartOfLineGeneratedLips".
extern SettingT<GameSettingCollection> DAT_143733420;

// Exit-time destructor of the game setting "fBlendInTimeAtStartOfLineGeneratedLips".  src: STRING "fBlendInTimeAtStartOfLineGeneratedLips" (the setting's key)
void DestroyGameSetting_fBlendInTimeAtStartOfLineGeneratedLips()
{
    DAT_143733420.~SettingT();
}
}   // namespace f4m_142bb6390

// @f4 0x142bb63d0
namespace f4m_142bb63d0 {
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

// The game setting "fBlendOutTimeAtEndOfLine".
extern SettingT<GameSettingCollection> DAT_1437334f8;

// Exit-time destructor of the game setting "fBlendOutTimeAtEndOfLine".  src: STRING "fBlendOutTimeAtEndOfLine" (the setting's key)
void DestroyGameSetting_fBlendOutTimeAtEndOfLine()
{
    DAT_1437334f8.~SettingT();
}
}   // namespace f4m_142bb63d0

// @f4 0x142bb6410
namespace f4m_142bb6410 {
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

// The game setting "fBlinkDelayMax".
extern SettingT<GameSettingCollection> DAT_1437333a8;

// Exit-time destructor of the game setting "fBlinkDelayMax".  src: STRING "fBlinkDelayMax" (the setting's key)
void DestroyGameSetting_fBlinkDelayMax()
{
    DAT_1437333a8.~SettingT();
}
}   // namespace f4m_142bb6410

// @f4 0x142bb6450
namespace f4m_142bb6450 {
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

// The game setting "fBlinkDelayMin".
extern SettingT<GameSettingCollection> DAT_143733390;

// Exit-time destructor of the game setting "fBlinkDelayMin".  src: STRING "fBlinkDelayMin" (the setting's key)
void DestroyGameSetting_fBlinkDelayMin()
{
    DAT_143733390.~SettingT();
}
}   // namespace f4m_142bb6450

// @f4 0x142bb6490
namespace f4m_142bb6490 {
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

// The game setting "fBlinkDownTime".
extern SettingT<GameSettingCollection> DAT_143733360;

// Exit-time destructor of the game setting "fBlinkDownTime".  src: STRING "fBlinkDownTime" (the setting's key)
void DestroyGameSetting_fBlinkDownTime()
{
    DAT_143733360.~SettingT();
}
}   // namespace f4m_142bb6490

// @f4 0x142bb64d0
namespace f4m_142bb64d0 {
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

// The game setting "fBlinkUpTime".
extern SettingT<GameSettingCollection> DAT_143733378;

// Exit-time destructor of the game setting "fBlinkUpTime".  src: STRING "fBlinkUpTime" (the setting's key)
void DestroyGameSetting_fBlinkUpTime()
{
    DAT_143733378.~SettingT();
}
}   // namespace f4m_142bb64d0

// @f4 0x142bb6510
namespace f4m_142bb6510 {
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

// The game setting "fDefaultDialogueEmotionTransitionTime".
extern SettingT<GameSettingCollection> DAT_1437334c8;

// Exit-time destructor of the game setting "fDefaultDialogueEmotionTransitionTime".  src: STRING "fDefaultDialogueEmotionTransitionTime" (the setting's key)
void DestroyGameSetting_fDefaultDialogueEmotionTransitionTime()
{
    DAT_1437334c8.~SettingT();
}
}   // namespace f4m_142bb6510

// @f4 0x142bb6550
namespace f4m_142bb6550 {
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

// The game setting "fDefaultEmotionTransitionTime".
extern SettingT<GameSettingCollection> DAT_1437334b0;

// Exit-time destructor of the game setting "fDefaultEmotionTransitionTime".  src: STRING "fDefaultEmotionTransitionTime" (the setting's key)
void DestroyGameSetting_fDefaultEmotionTransitionTime()
{
    DAT_1437334b0.~SettingT();
}
}   // namespace f4m_142bb6550

// @f4 0x142bb6c50
namespace f4m_142bb6c50 {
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

// The game setting "fFGBlinkClosedValue".
extern SettingT<GameSettingCollection> DAT_1437333d8;

// Exit-time destructor of the game setting "fFGBlinkClosedValue".  src: STRING "fFGBlinkClosedValue" (the setting's key)
void DestroyGameSetting_fFGBlinkClosedValue()
{
    DAT_1437333d8.~SettingT();
}
}   // namespace f4m_142bb6c50

// @f4 0x142bb6c90
namespace f4m_142bb6c90 {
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

// The game setting "fLidsFollowingEyesScale".
extern SettingT<GameSettingCollection> DAT_1437333c0;

// Exit-time destructor of the game setting "fLidsFollowingEyesScale".  src: STRING "fLidsFollowingEyesScale" (the setting's key)
void DestroyGameSetting_fLidsFollowingEyesScale()
{
    DAT_1437333c0.~SettingT();
}
}   // namespace f4m_142bb6c90

// @f4 0x142bb6d50
namespace f4m_142bb6d50 {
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

// The game setting "fMaxUpDownEyeMovementPerSecondTexCoords".
extern SettingT<GameSettingCollection> DAT_143733120;

// Exit-time destructor of the game setting "fMaxUpDownEyeMovementPerSecondTexCoords".  src: STRING "fMaxUpDownEyeMovementPerSecondTexCoords" (the setting's key)
void DestroyGameSetting_fMaxUpDownEyeMovementPerSecondTexCoords()
{
    DAT_143733120.~SettingT();
}
}   // namespace f4m_142bb6d50

// @f4 0x142bb6d90
namespace f4m_142bb6d90 {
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

// The game setting "fSpeechDelay".
extern SettingT<GameSettingCollection> DAT_143733348;

// Exit-time destructor of the game setting "fSpeechDelay".  src: STRING "fSpeechDelay" (the setting's key)
void DestroyGameSetting_fSpeechDelay()
{
    DAT_143733348.~SettingT();
}
}   // namespace f4m_142bb6d90

// @f4 0x142bb6dd0
namespace f4m_142bb6dd0 {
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

// The game setting "fTimeBetweenHeadtrackSelectAndEyeMove".
extern SettingT<GameSettingCollection> DAT_143733270;

// Exit-time destructor of the game setting "fTimeBetweenHeadtrackSelectAndEyeMove".  src: STRING "fTimeBetweenHeadtrackSelectAndEyeMove" (the setting's key)
void DestroyGameSetting_fTimeBetweenHeadtrackSelectAndEyeMove()
{
    DAT_143733270.~SettingT();
}
}   // namespace f4m_142bb6dd0

// @f4 0x142bb6e10
namespace f4m_142bb6e10 {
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

// The game setting "fVATSEmotionTransitionTime".
extern SettingT<GameSettingCollection> DAT_143733498;

// Exit-time destructor of the game setting "fVATSEmotionTransitionTime".  src: STRING "fVATSEmotionTransitionTime" (the setting's key)
void DestroyGameSetting_fVATSEmotionTransitionTime()
{
    DAT_143733498.~SettingT();
}
}   // namespace f4m_142bb6e10

// @f4 0x142bb6e50
namespace f4m_142bb6e50 {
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

// The game setting "sDefaultEmotionalState".
extern SettingT<GameSettingCollection> DAT_143733480;

// Exit-time destructor of the game setting "sDefaultEmotionalState".  src: STRING "sDefaultEmotionalState" (the setting's key)
void DestroyGameSetting_sDefaultEmotionalState()
{
    DAT_143733480.~SettingT();
}
}   // namespace f4m_142bb6e50

// @f4 0x142bb6e90
namespace f4m_142bb6e90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459de7f0;
void FUN_141b41e60(void *object);

void FUN_142bb6e90() { FUN_141b41e60(&DAT_1459de7f0); }
}   // namespace f4m_142bb6e90

// @f4 0x142bb6ea0
namespace f4m_142bb6ea0 {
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

// The game setting "uFGBlinkLeftEyeMorphIndex".
extern SettingT<GameSettingCollection> DAT_1437333f0;

// Exit-time destructor of the game setting "uFGBlinkLeftEyeMorphIndex".  src: STRING "uFGBlinkLeftEyeMorphIndex" (the setting's key)
void DestroyGameSetting_uFGBlinkLeftEyeMorphIndex()
{
    DAT_1437333f0.~SettingT();
}
}   // namespace f4m_142bb6ea0

// @f4 0x142bb6ee0
namespace f4m_142bb6ee0 {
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

// The game setting "uFGBlinkRightEyeMorphIndex".
extern SettingT<GameSettingCollection> DAT_143733408;

// Exit-time destructor of the game setting "uFGBlinkRightEyeMorphIndex".  src: STRING "uFGBlinkRightEyeMorphIndex" (the setting's key)
void DestroyGameSetting_uFGBlinkRightEyeMorphIndex()
{
    DAT_143733408.~SettingT();
}
}   // namespace f4m_142bb6ee0

// @f4 0x142bb6f20
namespace f4m_142bb6f20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb6f20()
{
}
}   // namespace f4m_142bb6f20

// @f4 0x142bb6f30
namespace f4m_142bb6f30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb6f30()
{
}
}   // namespace f4m_142bb6f30

// @f4 0x142bb6f40
namespace f4m_142bb6f40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb6f40()
{
}
}   // namespace f4m_142bb6f40

// @f4 0x142bb6f50
namespace f4m_142bb6f50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb6f50()
{
}
}   // namespace f4m_142bb6f50

// @f4 0x142bb6f60
namespace f4m_142bb6f60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb6f60()
{
}
}   // namespace f4m_142bb6f60

// @f4 0x142bb6f70
namespace f4m_142bb6f70 {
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
void FUN_142bb6f70()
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
}   // namespace f4m_142bb6f70

// @f4 0x142bb6fd0
namespace f4m_142bb6fd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb6fd0()
{
}
}   // namespace f4m_142bb6fd0

// @f4 0x142bb6fe0
namespace f4m_142bb6fe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb6fe0()
{
}
}   // namespace f4m_142bb6fe0

// @f4 0x142bb6ff0
namespace f4m_142bb6ff0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb6ff0()
{
}
}   // namespace f4m_142bb6ff0
