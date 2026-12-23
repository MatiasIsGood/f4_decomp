// src/f4staging/f4blk_140c30000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x140c3af30
namespace f4m_140c3af30 {
class Calendar;
class PipboyThrottleManager;
class TBO_InstanceData;

// callees that are members of kit classes without a declaration there, or free functions (PC_PDB_2019 names)
extern void FUN_140c1ae50(void *self, void *pSink);            // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>::RegisterSink
extern void FUN_140c1b510(void *self, void *pSink);            // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>::RegisterSink
extern void FUN_140c3ed60(void *self, void *pSink);            // BSTEventSource<PerkPointIncreaseEvent>::RegisterSink
extern void FUN_140c1b1b0(void *self, void *pSink);            // BSTEventSource<ActorEquipManagerEvent::Event>::RegisterSink
extern void FUN_1403fb380(TESObjectREFR *self, void *apSink);  // TESObjectREFR::RegisterInventoryEventSink
extern void FUN_140e96550(void *apSink);                       // LevelIncrease::UnregisterSink (PDB name)
extern void FUN_140bb8650(void *apSink);                       // SPECIALMenuEvent::UnregisterSink (PDB name)
extern void FUN_140d1d720(void *apSink);                       // HourPassed::UnregisterSink (PDB name)
extern void FUN_1401a8a00(void *apSink);                       // BGSInventoryItemEvent::UnregisterSink (PDB name)
extern void FUN_140e96ec0(void *apSink);                       // PlayerActiveEffectChanged::UnregisterSink (PDB name)
extern void FUN_140e97310(void *apSink);                       // PlayerCharacterQuestEvent::UnregisterSink (PDB name)
extern void FUN_140e96820(void *apSink);                       // PlayerDifficultySettingChanged::UnregisterSink (PDB name)
extern unsigned int FUN_1403fa8d0(const TESObjectREFR *self);  // TESObjectREFR::GetGoldAmount
extern unsigned short FUN_140d79e90(const Actor *self);        // Actor::GetLevel
extern const char *FUN_14040bc60(const TESObjectREFR *self);   // TESObjectREFR::GetBaseFullName
extern int FUN_140d1daa0(const Calendar *self);                // Calendar::GetMonth
extern char FUN_140d1dac0(const Calendar *self);               // Calendar day of month (the PDB name at this address is unproven)
extern unsigned int FUN_140d1d9f0(const Calendar *self);       // Calendar::GetYear
extern float FUN_140d1dae0(const Calendar *self);              // Calendar::GetHour

class ActorValue {
public:
    char beforeActionPoints[8];
    ActorValueInfo *pACTION_POINTS;   // 0x8
    char beforeHealth[0xd8 - 0x10];
    ActorValueInfo *pHEALTH;          // 0xd8
};
extern ActorValue &FUN_14006b1f0();   // BSTSingletonImplicit<ActorValue>::QInstance

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;   // BSIntrusiveRefCounted, 0x8
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData *pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
            delete pData;
    }
    TESForm *pObject;                    // 0x0
    TBO_InstanceData *spInstanceData;    // 0x8 (BSTSmartPointer)
};

// Actor's virtual at vftable slot 300 (+0x960); the kit Actor.h has no virtual list to call it by name
inline void ActorVirtual300(Actor *apActor, BGSObjectInstance *apInstance) {
    typedef void (*Slot)(Actor *, BGSObjectInstance *);
    (*reinterpret_cast<Slot **>(apActor))[300](apActor, apInstance);
}

class PlayerCharacter : public Actor {
public:
    void GetInventoryEncumbrance(float &afCurrentEncumbrance, float &afMaxEncumbrance);
    float GetLevelProgressPct(float afProgress) const;

    char afterActor[0xcf1 - 0x490];
    unsigned char _PerkCount;          // 0xcf1
    char afterPerkCount[0xd80 - 0xcf2];
    TESObjectREFR *pWeaponAmmoRef;     // 0xd80
};
extern PlayerCharacter *DAT_145aa4388;   // PlayerCharacter singleton
// inline, our name: the argument is evaluated before the vftable load, as in the listing (a direct virtual call
// loads the vftable first)
inline float GetValueOf(Actor *apActor, const ActorValueInfo &arInfo) { return apActor->GetActorValue(arInfo); }
// The listing forms player+0x58 (the ActorValueOwner base of Actor) once, with no null test, before both QInstance
// calls of the second value of each pair. A C++ upcast of the pointer or of the dereferenced reference carries a null
// test with this compiler, and the kit ActorValueOwner has no non-virtual member to make the adjusted call through,
// so the base address is formed by offset here.
inline const ActorValueOwner *OwnerOf(const Actor *apActor) {
    return reinterpret_cast<const ActorValueOwner *>(reinterpret_cast<const char *>(apActor) + 0x58);
}
extern Calendar *DAT_1458d0ac0;          // Calendar singleton

namespace ActorEquipManagerEvent { struct Event; }
namespace LevelIncrease { struct Event; }
struct PerkPointIncreaseEvent;
namespace HourPassed { struct Event; }
namespace SPECIALMenuEvent { struct NameChangedEvent; }
struct PlayerUpdateEvent;
namespace BGSInventoryItemEvent { struct Event; }
namespace PlayerActiveEffectChanged { struct Event; }
namespace PlayerCharacterQuestEvent { struct Event; }
namespace PlayerDifficultySettingChanged { struct Event; }

class ActorEquipManager {
public:
    void *singletonBase;
    BSTEventSource<ActorEquipManagerEvent::Event> eventSource;   // 0x8
};
extern ActorEquipManager *DAT_1459d75c8;

namespace BSTGlobalEvent {
    template <class T> class EventSource {
    public:
        EventSource(void *apKillSwitch);
        char singletonBase[0x10];
        BSTEventSource<T> eventSource;   // 0x10
    };
}
extern char *DAT_1458cec18;                                               // BSTGlobalEvent singleton
extern BSTGlobalEvent::EventSource<PerkPointIncreaseEvent> *DAT_145a69a68;   // the event source singleton
extern char DAT_145a69a70[];                                              // its storage

// inline registration with a global event source (our name)
inline void RegisterPerkPointIncreaseSink(BSTEventSink<PerkPointIncreaseEvent> *apSink) {
    if (!DAT_145a69a68)
        DAT_145a69a68 = new (DAT_145a69a70) BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>(DAT_1458cec18 + 0x10);
    FUN_140c3ed60(&DAT_145a69a68->eventSource, apSink);
}

class BSFixedStringCS {
public:
    explicit BSFixedStringCS(const char *apString);
    ~BSFixedStringCS();
    BSStringPool::Entry *pData;
};

// Stand-in for the VS2012 std::function inside PipboyThrottleSettings (std::function itself is refused by the checker).
struct FuncImplBase {
    virtual FuncImplBase *Copy(void *);
    virtual FuncImplBase *Move(void *);
    virtual bool DoCall();
    virtual const void *TargetType();
    virtual void DeleteThis(bool abDeallocate);
};
struct ThrottleCompare {
    void *Space[3];
    FuncImplBase *pImpl;

    ThrottleCompare() { pImpl = 0; }
    // copy as the VS2012 std::function does: an empty source gives an empty copy, a source held in its own small
    // buffer is copied into this buffer, any other source onto the heap
    void CopyFrom(const ThrottleCompare &arOther) {
        if (arOther.pImpl == 0)
            pImpl = 0;
        else if (arOther.Local())
            pImpl = arOther.pImpl->Copy(&Space);
        else
            pImpl = arOther.pImpl->Copy(0);
    }
    ~ThrottleCompare() { Tidy(); }
    bool Local() const { return (void *)pImpl == (void *)&Space; }
    void Tidy() {
        if (pImpl != 0) {
            pImpl->DeleteThis(!Local());
            pImpl = 0;
        }
    }
};
// Our name. A named constant, not a literal at the two constructors: two literal 500.0f arguments merge into
// immediate stores, the listing loads the pool constant into xmm0 at each constructor.
const float fTHROTTLE_MILLISECONDS = 500.0f;
template <class T> struct PipboyThrottleSettings {
    explicit PipboyThrottleSettings(T aThreshold) : fThreshold(aThreshold) {}   // our constructor; the PDB has no record
    T fThreshold;
    ThrottleCompare Compare;
};

class PipboyValue {
public:
    PipboyValue(unsigned __int64 aParent);
    virtual ~PipboyValue();
    static void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

    unsigned int uiId;
    bool bDirtyGame, bDirtyCompanion;
    PipboyValue *pParent;
};
template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue(T aInitial, PipboyValue *apParent) : PipboyValue(reinterpret_cast<unsigned __int64>(apParent)), Value(aInitial) {}
    T Value;
};
// Layout of PipboyPrimitiveThrottledValue<float> (PC_PDB_2019), as plain data for the constructor body below.
// The constructor is PipboyPrimitiveThrottledValue<float>::PipboyPrimitiveThrottledValue<float> in the PDB; it is
// written as the free function FUN_140c2c0d0 because the listing only keeps each settings' implementation pointer in
// a register (reloaded after the constructor call) when the compiler can see the constructor body.
extern unsigned __int64 FUN_141b158f0();   // current timer value (name unproven)
extern float DAT_143845850;   // timer units per millisecond (a global in .data, not a pool constant)
// BSPrecisionTimer (PC_PDB_2019 type name; member and method names are ours). The two fields are zeroed through the
// timer's own method: with direct stores on the outer object the manager store is issued after the vftable stores,
// the listing issues it first.
struct BSPrecisionTimer {
    void Clear() {
        uiStart = 0;
        uiInterval = 0;
    }
    void Start(float afMilliseconds) {
        uiStart = FUN_141b158f0();
        uiInterval = static_cast<__int64>(DAT_143845850 * afMilliseconds);
    }
    unsigned __int64 uiStart;
    unsigned __int64 uiInterval;
};
struct PipboyThrottledFloat {
    void *pVtable;                              // 0x0, PipboyPrimitiveValue<float> part
    unsigned int uiId;
    bool bDirtyGame, bDirtyCompanion;
    PipboyValue *pParent;
    float Value;                                // 0x18
    void *pThrottledVtable;                     // 0x20, the throttled-value base
    PipboyThrottleManager *rManager;            // 0x28
    float LastCleanValue;                       // 0x30
    BSPrecisionTimer LastUpdateTimer;           // 0x38
    PipboyThrottleSettings<float> Settings;     // 0x48
};
extern void *DAT_142d2b970[];   // PipboyPrimitiveThrottledValue<float> vftable
extern void *DAT_142d2b9a8[];   // its throttled-value base vftable
extern void *FUN_140c47ac0(void *self, PipboyValue *apParent);   // PipboyValue::PipboyValue
extern unsigned int FUN_140c47b10(void *self);                     // PipboyValue id getter (name unproven)
extern void FUN_140c46ac0(PipboyThrottleManager *self, void *apValue, unsigned int auiId);   // manager registration (name unproven)
// @f4-second-body 0x140c2c0d0
PipboyThrottledFloat *FUN_140c2c0d0(PipboyThrottledFloat *self, PipboyThrottleManager &arManager, float aValue,
                                    PipboyValue *apParent, const PipboyThrottleSettings<float> &arSettings) {
    FUN_140c47ac0(self, apParent);
    self->Value = aValue;
    self->rManager = &arManager;
    self->LastCleanValue = aValue;
    self->pVtable = DAT_142d2b970;
    self->pThrottledVtable = DAT_142d2b9a8;
    self->LastUpdateTimer.Clear();
    self->Settings.fThreshold = arSettings.fThreshold;
    self->Settings.Compare.CopyFrom(arSettings.Compare);
    FUN_140c46ac0(self->rManager, &self->pThrottledVtable, FUN_140c47b10(self));
    float fThreshold = self->Settings.fThreshold;
    if (fThreshold != -1.0f)
        self->LastUpdateTimer.Start(fThreshold);
    return self;
}
class PipboyArray : public PipboyValue {
public:
    PipboyArray(PipboyValue *apParent);
    char elements[0x80 - 0x18];
};
class PipboyObject : public PipboyValue {
public:
    template <class T> PipboyPrimitiveValue<T> &CreateMember(const BSFixedString &arName, const T &aValue) {
        PipboyPrimitiveValue<T> *pMember = new PipboyPrimitiveValue<T>(aValue, this);
        AddMember(arName, pMember);
        return *pMember;
    }
    // inline, our names: the throttled and the array forms of CreateMember
    template <class T>
    PipboyValue &CreateThrottledMember(const BSFixedString &arName, PipboyThrottleManager &arManager,
                                                            const T &aValue, const PipboyThrottleSettings<T> &arSettings) {
        void *pMemory = PipboyValue::operator new(sizeof(PipboyThrottledFloat));
        PipboyValue *pMember = pMemory ? reinterpret_cast<PipboyValue *>(FUN_140c2c0d0(static_cast<PipboyThrottledFloat *>(pMemory), arManager, aValue, this, arSettings)) : 0;
        AddMember(arName, pMember);
        return *pMember;
    }
    PipboyArray &CreateArrayMember(const BSFixedString &arName) {
        PipboyArray *pMember = new PipboyArray(this);
        AddMember(arName, pMember);
        return *pMember;
    }

private:
    void AddMember(const BSFixedString &arName, PipboyValue *apMember);
};
template <> PipboyPrimitiveValue<BSFixedStringCS> &PipboyObject::CreateMember(const BSFixedString &, const BSFixedStringCS &);

extern BSFixedString DAT_145a69990, DAT_145a69998, DAT_145a699a0, DAT_145a699a8, DAT_145a699b0, DAT_145a699b8, DAT_145a699c0,
    DAT_145a699c8, DAT_145a699d0, DAT_145a699d8, DAT_145a699e0, DAT_145a699e8, DAT_145a699f0, DAT_145a699f8, DAT_145a69a00,
    DAT_145a69a08, DAT_145a69a10, DAT_145a69a18, DAT_145a69a30;

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();
    char groupState[0x80];
    PipboyThrottleManager &rThrottleManager;   // 0x88
    char groupTail[8];
};

class PipboyPlayerInfoData : public PipboyDataGroup,
                             public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                             public BSTEventSink<BGSInventoryListEvent::Event>,
                             public BSTEventSink<ActorEquipManagerEvent::Event>,
                             public BSTEventSink<LevelIncrease::Event>,
                             public BSTEventSink<PerkPointIncreaseEvent>,
                             public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                             public BSTEventSink<HourPassed::Event>,
                             public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
                             public BSTEventSink<PlayerUpdateEvent>,
                             public BSTEventSink<BGSInventoryItemEvent::Event>,
                             public BSTEventSink<PlayerActiveEffectChanged::Event>,
                             public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                             public BSTEventSink<PlayerDifficultySettingChanged::Event> {
public:
    virtual void Populate(bool);

    PipboyObject &rPlayerInfoObject;   // 0x100

private:
    bool UpdateHPGain();
    void FillWeaponData();
    void FillArmorData();
};

// src: PC_PDB_2019 0x140c3af30
void PipboyPlayerInfoData::Populate(bool) {
    // the kit BSTEventSource.h does not declare RegisterSink: the source is passed as the address of its first member
    // (a member access adjusts the pointer without the null test of a pointer cast, as the game's member call does)
    FUN_140c1ae50(&DAT_145aa4388->BSTEventSource<ActorValueEvents::ActorValueChangedEvent>::mLock,
                  static_cast<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>(this));
    FUN_140c1b510(&DAT_145aa4388->BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>::mLock,
                  static_cast<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>(this));
    FUN_1403fb380(DAT_145aa4388, static_cast<BSTEventSink<BGSInventoryListEvent::Event> *>(this));
    if (DAT_145aa4388->pWeaponAmmoRef)
        FUN_1403fb380(DAT_145aa4388->pWeaponAmmoRef, static_cast<BSTEventSink<BGSInventoryListEvent::Event> *>(this));
    FUN_140e96550(static_cast<BSTEventSink<LevelIncrease::Event> *>(this));
    RegisterPerkPointIncreaseSink(this);
    FUN_140bb8650(static_cast<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>(this));
    FUN_140c1b1b0(&DAT_1459d75c8->eventSource, static_cast<BSTEventSink<ActorEquipManagerEvent::Event> *>(this));
    FUN_140d1d720(static_cast<BSTEventSink<HourPassed::Event> *>(this));
    FUN_1401a8a00(static_cast<BSTEventSink<BGSInventoryItemEvent::Event> *>(this));
    FUN_140e96ec0(static_cast<BSTEventSink<PlayerActiveEffectChanged::Event> *>(this));
    FUN_140e97310(static_cast<BSTEventSink<PlayerCharacterQuestEvent::Event> *>(this));
    FUN_140e96820(static_cast<BSTEventSink<PlayerDifficultySettingChanged::Event> *>(this));
    {
        BGSObjectInstance emptyInstance(0, 0);
        ActorVirtual300(DAT_145aa4388, &emptyInstance);
    }

    PipboyThrottleSettings<float> healthThrottleSettings(fTHROTTLE_MILLISECONDS);
    {
        PlayerCharacter *pPlayer = DAT_145aa4388;   // not a PDB local: the listing loads the player before QInstance
        rPlayerInfoObject.CreateThrottledMember(DAT_145a69990, rThrottleManager, GetValueOf(pPlayer, *FUN_14006b1f0().pHEALTH), healthThrottleSettings);
    }

    {
        // pOwner, rDamage, rValue are not PDB locals: the listing's order is owner, damage info, value info, calls
        const ActorValueOwner *pOwner = OwnerOf(DAT_145aa4388);
        const ActorValueInfo &rDamage = *FUN_14006b1f0().pHEALTH;
        const ActorValueInfo &rValue = *FUN_14006b1f0().pHEALTH;
        rPlayerInfoObject.CreateThrottledMember(DAT_145a69998, rThrottleManager, pOwner->GetActorValue(rValue) - pOwner->GetModifier(static_cast<ACTOR_VALUE_MODIFIER>(2), rDamage), healthThrottleSettings);
    }

    float fcurrenc;
    float fmaxenc;
    DAT_145aa4388->GetInventoryEncumbrance(fcurrenc, fmaxenc);
    rPlayerInfoObject.CreateMember(DAT_145a699a0, fcurrenc);
    rPlayerInfoObject.CreateMember(DAT_145a699a8, fmaxenc);
    rPlayerInfoObject.CreateMember(DAT_145a699b0, static_cast<int>(FUN_1403fa8d0(DAT_145aa4388)));
    rPlayerInfoObject.CreateMember(DAT_145a699b8, static_cast<unsigned int>(DAT_145aa4388->_PerkCount));

    PipboyThrottleSettings<float> actionPointsThrottleSettings(fTHROTTLE_MILLISECONDS);
    {
        PlayerCharacter *pPlayer = DAT_145aa4388;   // not a PDB local: the listing loads the player before QInstance
        rPlayerInfoObject.CreateThrottledMember(DAT_145a699c0, rThrottleManager, GetValueOf(pPlayer, *FUN_14006b1f0().pACTION_POINTS), actionPointsThrottleSettings);
    }

    {
        // pOwner, rDamage, rValue are not PDB locals: the listing's order is owner, damage info, value info, calls
        const ActorValueOwner *pOwner = OwnerOf(DAT_145aa4388);
        const ActorValueInfo &rDamage = *FUN_14006b1f0().pACTION_POINTS;
        const ActorValueInfo &rValue = *FUN_14006b1f0().pACTION_POINTS;
        rPlayerInfoObject.CreateThrottledMember(DAT_145a699c8, rThrottleManager, pOwner->GetActorValue(rValue) - pOwner->GetModifier(static_cast<ACTOR_VALUE_MODIFIER>(2), rDamage), actionPointsThrottleSettings);
    }

    rPlayerInfoObject.CreateMember(DAT_145a699d0, static_cast<int>(FUN_140d79e90(DAT_145aa4388)));
    rPlayerInfoObject.CreateMember(DAT_145a699d8, DAT_145aa4388->GetLevelProgressPct(-1.0f));
    rPlayerInfoObject.CreateMember(DAT_145a699e0, BSFixedStringCS(FUN_14040bc60(DAT_145aa4388)));
    rPlayerInfoObject.CreateMember(DAT_145a699e8, static_cast<unsigned int>(FUN_140d1daa0(DAT_1458d0ac0)));
    rPlayerInfoObject.CreateMember(DAT_145a699f0, FUN_140d1dac0(DAT_1458d0ac0));
    rPlayerInfoObject.CreateMember(DAT_145a699f8, FUN_140d1d9f0(DAT_1458d0ac0));
    rPlayerInfoObject.CreateMember(DAT_145a69a00, FUN_140d1dae0(DAT_1458d0ac0));
    rPlayerInfoObject.CreateMember(DAT_145a69a30, 0.0f);
    UpdateHPGain();
    rPlayerInfoObject.CreateArrayMember(DAT_145a69a08);
    FillWeaponData();
    rPlayerInfoObject.CreateArrayMember(DAT_145a69a10);
    rPlayerInfoObject.CreateArrayMember(DAT_145a69a18);
    FillArmorData();
}
}   // namespace f4m_140c3af30
