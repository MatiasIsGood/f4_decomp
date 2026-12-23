// src/f4staging/f4blk_142bc0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bc3000
namespace f4m_142bc3000 {
extern void* DAT_145a58a20;
extern uint8_t DAT_145a58a30[];
extern uint8_t DAT_145a58a40[];

struct Fn_142bc3000 { bool value; };
extern "C" void FUN_140831260(void* array, Fn_142bc3000* fn);
extern "C" void FUN_140831d20(void* array, uint32_t index, uint32_t count);
extern "C" void FUN_141b111f0(void* allocator);
extern "C" void FUN_141b10fc0(void* base);
extern "C" void FUN_141b11250(void* allocator);

// src: PC_PDB_2019 0x142bc3000
void FUN_142bc3000()
{
    {
        Fn_142bc3000 fn = Fn_142bc3000();
        FUN_140831260(&DAT_145a58a20, &fn);
    }

    uint64_t data = *(uint64_t*)&DAT_145a58a20;
    uint32_t count = *(uint32_t*)DAT_145a58a30;

    if (data != 0)
    {
        FUN_140831d20(&DAT_145a58a20, 0, count);
        FUN_141b111f0(&DAT_145a58a20);
        data = *(uint64_t*)&DAT_145a58a20;
        count = 0;
        *(uint32_t*)DAT_145a58a30 = count;
    }

    *(uint64_t*)DAT_145a58a40 = 0;

    if (data != 0)
    {
        FUN_140831d20(&DAT_145a58a20, 0, count);
        FUN_141b111f0(&DAT_145a58a20);
        *(uint32_t*)DAT_145a58a30 = 0;
    }

    FUN_141b10fc0(DAT_145a58a30);
    FUN_141b11250(&DAT_145a58a20);
}
}   // namespace f4m_142bc3000

// @f4 0x142bc30b0
namespace f4m_142bc30b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14374c610;
void FUN_140157570(void *object);

void FUN_142bc30b0() { FUN_140157570(&DAT_14374c610); }
}   // namespace f4m_142bc30b0

// @f4 0x142bc30c0
namespace f4m_142bc30c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58af0;
void FUN_1402d1cf0(void *object);

void FUN_142bc30c0() { FUN_1402d1cf0(&DAT_145a58af0); }
}   // namespace f4m_142bc30c0

// @f4 0x142bc30d0
namespace f4m_142bc30d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58c40;
void FUN_1402d1cf0(void *object);

void FUN_142bc30d0() { FUN_1402d1cf0(&DAT_145a58c40); }
}   // namespace f4m_142bc30d0

// @f4 0x142bc30e0
namespace f4m_142bc30e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58d90;
void FUN_1402d1cf0(void *object);

void FUN_142bc30e0() { FUN_1402d1cf0(&DAT_145a58d90); }
}   // namespace f4m_142bc30e0

// @f4 0x142bc30f0
namespace f4m_142bc30f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58b60;
void FUN_1402d1cf0(void *object);

void FUN_142bc30f0() { FUN_1402d1cf0(&DAT_145a58b60); }
}   // namespace f4m_142bc30f0

// @f4 0x142bc3100
namespace f4m_142bc3100 {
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

// The game setting "fPipboyRadioMaxFrequency".
extern SettingT<GameSettingCollection> DAT_14374c6f8;

// Exit-time destructor of the game setting "fPipboyRadioMaxFrequency".  src: STRING "fPipboyRadioMaxFrequency" (the setting's key)
void DestroyGameSetting_fPipboyRadioMaxFrequency()
{
    DAT_14374c6f8.~SettingT();
}
}   // namespace f4m_142bc3100

// @f4 0x142bc3140
namespace f4m_142bc3140 {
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

// The game setting "fPipboyRadioMinFrequency".
extern SettingT<GameSettingCollection> DAT_14374c6e0;

// Exit-time destructor of the game setting "fPipboyRadioMinFrequency".  src: STRING "fPipboyRadioMinFrequency" (the setting's key)
void DestroyGameSetting_fPipboyRadioMinFrequency()
{
    DAT_14374c6e0.~SettingT();
}
}   // namespace f4m_142bc3140

// @f4 0x142bc3180
namespace f4m_142bc3180 {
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

// The game setting "fRadioStationFuzzyRange".
extern SettingT<GameSettingCollection> DAT_14374c6b0;

// Exit-time destructor of the game setting "fRadioStationFuzzyRange".  src: STRING "fRadioStationFuzzyRange" (the setting's key)
void DestroyGameSetting_fRadioStationFuzzyRange()
{
    DAT_14374c6b0.~SettingT();
}
}   // namespace f4m_142bc3180

// @f4 0x142bc31c0
namespace f4m_142bc31c0 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fSidechainAttackSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374c638;

void SettingDestructor_fSidechainAttackSecs_Audio()
{
    DAT_14374c638 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_14374c638);

    FUN_141c91ef0(&DAT_14374c638);
}
}   // namespace f4m_142bc31c0

// @f4 0x142bc3200
namespace f4m_142bc3200 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fSidechainReleaseSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374c650;

void SettingDestructor_fSidechainReleaseSecs_Audio()
{
    DAT_14374c650 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_14374c650);

    FUN_141c91ef0(&DAT_14374c650);
}
}   // namespace f4m_142bc3200

// @f4 0x142bc3240
namespace f4m_142bc3240 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fSidechainThresholdMaxDB:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374c680;

void SettingDestructor_fSidechainThresholdMaxDB_Audio()
{
    DAT_14374c680 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_14374c680);

    FUN_141c91ef0(&DAT_14374c680);
}
}   // namespace f4m_142bc3240

// @f4 0x142bc3280
namespace f4m_142bc3280 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fSidechainThresholdMinDB:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374c668;

void SettingDestructor_fSidechainThresholdMinDB_Audio()
{
    DAT_14374c668 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_14374c668);

    FUN_141c91ef0(&DAT_14374c668);
}
}   // namespace f4m_142bc3280

// @f4 0x142bc32c0
namespace f4m_142bc32c0 {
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

// The game setting "fSpeedOfSoundDefault".
extern SettingT<GameSettingCollection> DAT_14374c698;

// Exit-time destructor of the game setting "fSpeedOfSoundDefault".  src: STRING "fSpeedOfSoundDefault" (the setting's key)
void DestroyGameSetting_fSpeedOfSoundDefault()
{
    DAT_14374c698.~SettingT();
}
}   // namespace f4m_142bc32c0

// @f4 0x142bc3300
namespace f4m_142bc3300 {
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

// The game setting "uiRadioStaticAttackTimeMS".
extern SettingT<GameSettingCollection> DAT_14374c6c8;

// Exit-time destructor of the game setting "uiRadioStaticAttackTimeMS".  src: STRING "uiRadioStaticAttackTimeMS" (the setting's key)
void DestroyGameSetting_uiRadioStaticAttackTimeMS()
{
    DAT_14374c6c8.~SettingT();
}
}   // namespace f4m_142bc3300

// @f4 0x142bc3340
namespace f4m_142bc3340 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "bAudioRumbleEnabled:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374c9e8;

void SettingDestructor_bAudioRumbleEnabled_Audio()
{
    DAT_14374c9e8 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_14374c9e8);

    FUN_141c91ef0(&DAT_14374c9e8);
}
}   // namespace f4m_142bc3340

// @f4 0x142bc3380
namespace f4m_142bc3380 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fAudioRumbleBigExponent:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374c9d0;

void SettingDestructor_fAudioRumbleBigExponent_Audio()
{
    DAT_14374c9d0 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_14374c9d0);

    FUN_141c91ef0(&DAT_14374c9d0);
}
}   // namespace f4m_142bc3380

// @f4 0x142bc33c0
namespace f4m_142bc33c0 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fAudioRumbleSmallExponent:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374c9b8;

void SettingDestructor_fAudioRumbleSmallExponent_Audio()
{
    DAT_14374c9b8 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_14374c9b8);

    FUN_141c91ef0(&DAT_14374c9b8);
}
}   // namespace f4m_142bc33c0

// @f4 0x142bc3400
namespace f4m_142bc3400 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fBigRumbleDecayHalflife:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374ca30;

void SettingDestructor_fBigRumbleDecayHalflife_Audio()
{
    DAT_14374ca30 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_14374ca30);

    FUN_141c91ef0(&DAT_14374ca30);
}
}   // namespace f4m_142bc3400

// @f4 0x142bc3440
namespace f4m_142bc3440 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fSidechainDecayHalflife:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374ca00;

void SettingDestructor_fSidechainDecayHalflife_Audio()
{
    DAT_14374ca00 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_14374ca00);

    FUN_141c91ef0(&DAT_14374ca00);
}
}   // namespace f4m_142bc3440

// @f4 0x142bc3480
namespace f4m_142bc3480 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fSmallRumbleDecayHalflife:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374ca18;

void SettingDestructor_fSmallRumbleDecayHalflife_Audio()
{
    DAT_14374ca18 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_14374ca18);

    FUN_141c91ef0(&DAT_14374ca18);
}
}   // namespace f4m_142bc3480

// @f4 0x142bc34c0
namespace f4m_142bc34c0 {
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
void DestroyNiPtrArray_142bc34c0() {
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
}   // namespace f4m_142bc34c0

// @f4 0x142bc3520
namespace f4m_142bc3520 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3520()
{
}
}   // namespace f4m_142bc3520

// @f4 0x142bc3530
namespace f4m_142bc3530 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3530()
{
}
}   // namespace f4m_142bc3530

// @f4 0x142bc3540
namespace f4m_142bc3540 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3540()
{
}
}   // namespace f4m_142bc3540

// @f4 0x142bc3550
namespace f4m_142bc3550 {
struct HandleObject
{
    virtual void Destroy(uint32_t flags);
    virtual void ReleaseHandle();
    long referenceState;
};

struct HandleEntry
{
    HandleObject* object;
    uint64_t handleState;
};

static const int32_t handleCount = 0x200000;
extern HandleEntry DAT_1438cd038[handleCount];

void FUN_142bc3550()
{
    int32_t remaining = handleCount - 1;
    HandleEntry* cursor = DAT_1438cd038 + handleCount;
    do
    {
        HandleObject* object = (--cursor)->object;
        if (object && (_InterlockedDecrement(&object->referenceState) & 0x3ff) == 0)
            object->ReleaseHandle();
    }
    while (--remaining >= 0);
}
}   // namespace f4m_142bc3550

// @f4 0x142bc35b0
namespace f4m_142bc35b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc35b0()
{
}
}   // namespace f4m_142bc35b0

// @f4 0x142bc35c0
namespace f4m_142bc35c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc35c0()
{
}
}   // namespace f4m_142bc35c0

// @f4 0x142bc35d0
namespace f4m_142bc35d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc35d0()
{
}
}   // namespace f4m_142bc35d0

// @f4 0x142bc35e0
namespace f4m_142bc35e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc35e0()
{
}
}   // namespace f4m_142bc35e0

// @f4 0x142bc35f0
namespace f4m_142bc35f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a59030;
void FUN_141b41e60(void *object);

void FUN_142bc35f0() { FUN_141b41e60(&DAT_145a59030); }
}   // namespace f4m_142bc35f0

// @f4 0x142bc3600
namespace f4m_142bc3600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a59028;
void FUN_141b41e60(void *object);

void FUN_142bc3600() { FUN_141b41e60(&DAT_145a59028); }
}   // namespace f4m_142bc3600

// @f4 0x142bc3610
namespace f4m_142bc3610 {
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
void DestroyNiPtrArray_142bc3610() {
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
}   // namespace f4m_142bc3610

// @f4 0x142bc3670
namespace f4m_142bc3670 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3670()
{
}
}   // namespace f4m_142bc3670

// @f4 0x142bc3680
namespace f4m_142bc3680 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3680()
{
}
}   // namespace f4m_142bc3680

// @f4 0x142bc3690
namespace f4m_142bc3690 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3690()
{
}
}   // namespace f4m_142bc3690

// @f4 0x142bc36a0
namespace f4m_142bc36a0 {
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
void DestroyNiPtrArray_142bc36a0() {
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
}   // namespace f4m_142bc36a0

// @f4 0x142bc3700
namespace f4m_142bc3700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3700()
{
}
}   // namespace f4m_142bc3700

// @f4 0x142bc3710
namespace f4m_142bc3710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3710()
{
}
}   // namespace f4m_142bc3710

// @f4 0x142bc3720
namespace f4m_142bc3720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3720()
{
}
}   // namespace f4m_142bc3720

// @f4 0x142bc3730
namespace f4m_142bc3730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3730()
{
}
}   // namespace f4m_142bc3730

// @f4 0x142bc3740
namespace f4m_142bc3740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3740()
{
}
}   // namespace f4m_142bc3740

// @f4 0x142bc3750
namespace f4m_142bc3750 {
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
void FUN_142bc3750()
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
}   // namespace f4m_142bc3750

// @f4 0x142bc37b0
namespace f4m_142bc37b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc37b0()
{
}
}   // namespace f4m_142bc37b0

// @f4 0x142bc37c0
namespace f4m_142bc37c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc37c0()
{
}
}   // namespace f4m_142bc37c0

// @f4 0x142bc37d0
namespace f4m_142bc37d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc37d0()
{
}
}   // namespace f4m_142bc37d0

// @f4 0x142bc37e0
namespace f4m_142bc37e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc37e0()
{
}
}   // namespace f4m_142bc37e0

// @f4 0x142bc37f0
namespace f4m_142bc37f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc37f0()
{
}
}   // namespace f4m_142bc37f0

// @f4 0x142bc39c0
namespace f4m_142bc39c0 {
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
void DestroyNiPtrArray_142bc39c0() {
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
}   // namespace f4m_142bc39c0

// @f4 0x142bc3a20
namespace f4m_142bc3a20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3a20()
{
}
}   // namespace f4m_142bc3a20

// @f4 0x142bc3a30
namespace f4m_142bc3a30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3a30()
{
}
}   // namespace f4m_142bc3a30

// @f4 0x142bc3a40
namespace f4m_142bc3a40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3a40()
{
}
}   // namespace f4m_142bc3a40

// @f4 0x142bc3a50
namespace f4m_142bc3a50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3a50()
{
}
}   // namespace f4m_142bc3a50

// @f4 0x142bc3a60
namespace f4m_142bc3a60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3a60()
{
}
}   // namespace f4m_142bc3a60

// @f4 0x142bc3a70
namespace f4m_142bc3a70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc3a70()
{
}
}   // namespace f4m_142bc3a70

// @f4 0x142bc3a80
namespace f4m_142bc3a80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a591c0;
void FUN_141b41e60(void *object);

void FUN_142bc3a80() { FUN_141b41e60(&DAT_145a591c0); }
}   // namespace f4m_142bc3a80

// @f4 0x142bc3a90
namespace f4m_142bc3a90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a591d0;
void FUN_141b41e60(void *object);

void FUN_142bc3a90() { FUN_141b41e60(&DAT_145a591d0); }
}   // namespace f4m_142bc3a90

// @f4 0x142bc3aa0
namespace f4m_142bc3aa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a591e0;
void FUN_141b41e60(void *object);

void FUN_142bc3aa0() { FUN_141b41e60(&DAT_145a591e0); }
}   // namespace f4m_142bc3aa0

// @f4 0x142bc3ab0
namespace f4m_142bc3ab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a591f0;
void FUN_141b41e60(void *object);

void FUN_142bc3ab0() { FUN_141b41e60(&DAT_145a591f0); }
}   // namespace f4m_142bc3ab0

// @f4 0x142bc3ac0
namespace f4m_142bc3ac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a59200;
void FUN_141b41e60(void *object);

void FUN_142bc3ac0() { FUN_141b41e60(&DAT_145a59200); }
}   // namespace f4m_142bc3ac0

// @f4 0x142bc3ad0
namespace f4m_142bc3ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a59210;
void FUN_141b41e60(void *object);

void FUN_142bc3ad0() { FUN_141b41e60(&DAT_145a59210); }
}   // namespace f4m_142bc3ad0

// @f4 0x142bc3ae0
namespace f4m_142bc3ae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a59220;
void FUN_141b41e60(void *object);

void FUN_142bc3ae0() { FUN_141b41e60(&DAT_145a59220); }
}   // namespace f4m_142bc3ae0
