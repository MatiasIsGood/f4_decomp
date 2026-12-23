// src/f4staging/f4blk_140e60000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include <new>
#include <utility>

// @f4 0x140e64460
namespace f4m_140e64460 {
// src: PC_PDB_2019 0x140e64460 (`anonymous namespace'::CheckShouldHelp, Game/AI/AIProcess_High.cpp)

class Actor;

class BGSWorldLocation
{
public:
    float fX;
    float fY;
    float fZ;
    void* pWorldSpace;
};

class AITimeStamp
{
public:
    float fTime;
};

class AIProcess
{
public:
    AITimeStamp GetDeathTimeStamp() const;
};

class CombatGroup
{
public:
    Actor* FindTargetNearLocation(const BGSWorldLocation& arLocation, float afRadius, bool abIgnoreLOS) const;
};

class CombatManager
{
public:
    bool GetWanttoHelpGroup(Actor* apHelper, Actor* apTarget);
};

class TESObjectREFR
{
public:
    virtual void VirtualSlot000();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192, src: vtable + shared symbol map
    virtual void VirtualSlot193();
    virtual void VirtualSlot194();
    virtual void VirtualSlot195();
    virtual void VirtualSlot196();
    virtual void VirtualSlot197();
    virtual void VirtualSlot198();
    virtual void VirtualSlot199();
    virtual void VirtualSlot200();
    virtual void VirtualSlot201();
    virtual void VirtualSlot202();
    virtual void VirtualSlot203();
    virtual void VirtualSlot204();
    virtual void VirtualSlot205();
    virtual void VirtualSlot206();
    virtual void VirtualSlot207();
    virtual void VirtualSlot208();
    virtual void VirtualSlot209();
    virtual void VirtualSlot210();
    virtual void VirtualSlot211();
    virtual void VirtualSlot212();
    virtual void VirtualSlot213();
    virtual void VirtualSlot214();
    virtual void VirtualSlot215();
    virtual void VirtualSlot216();
    virtual void VirtualSlot217();
    virtual void VirtualSlot218();
    virtual void VirtualSlot219();
    virtual void VirtualSlot220();
    virtual void VirtualSlot221();
    virtual void VirtualSlot222();
    virtual void VirtualSlot223();
    virtual void VirtualSlot224();
    virtual void VirtualSlot225();
    virtual void VirtualSlot226();
    virtual void VirtualSlot227();
    virtual void VirtualSlot228();
    virtual void VirtualSlot229();
    virtual void VirtualSlot230();
    virtual void VirtualSlot231();
    virtual void VirtualSlot232();
    virtual void VirtualSlot233();
    virtual void VirtualSlot234();
    virtual void VirtualSlot235();
    virtual void VirtualSlot236();
    virtual void VirtualSlot237();
    virtual void VirtualSlot238();
    virtual void VirtualSlot239();
    virtual void VirtualSlot240();
    virtual void VirtualSlot241();
    virtual CombatGroup* GetCombatGroup() const;       // slot 242, reads pCombatController->pCombatGroup
    virtual void VirtualSlot243();
    virtual void VirtualSlot244();
    virtual void VirtualSlot245();
    virtual void VirtualSlot246();
    virtual void VirtualSlot247();
    virtual void VirtualSlot248();
    virtual void VirtualSlot249();
    virtual void VirtualSlot250();
    virtual void VirtualSlot251();
    virtual void VirtualSlot252();
    virtual void VirtualSlot253();
    virtual bool IsInCombat() const;                   // slot 254, reasoned: combat controller present and active

    BGSWorldLocation GetWorldLocation() const;
};

// src: PC_PDB_2019 (Actor, reduced to the fields this function reads)
class Actor : public TESObjectREFR
{
public:
    bool IsAlarmed();
    bool IsInCombatantFaction() const;
    bool AreCombatTargetsInCombatantFaction() const;
    bool GetShouldHelp(Actor* apTarget);

    char pad[0x300 - 8];
    AIProcess* pCurrentProcess;            // 0x300
    char pad2[0x384 - 0x308];
    unsigned int hMyKiller;                // 0x384
};

extern CombatManager* DAT_1459d9dc8;   // CombatManager::pinstanceS
extern float DAT_145ac7a08;            // current game time

namespace
{
    bool CheckShouldHelp(Actor* apOwner, Actor* apTarget)
    {
        bool bShouldHelp = false;
        if (apTarget->IsInCombat() && !apTarget->IsDead(false) && !apOwner->IsAlarmed()
            && (apOwner->IsInCombatantFaction() || !apTarget->IsInCombatantFaction()
                || !apTarget->AreCombatTargetsInCombatantFaction()))
        {
            if (apTarget->GetCombatGroup())
            {
                if (apOwner->GetCombatGroup() != apTarget->GetCombatGroup()
                    && apTarget->GetCombatGroup()->FindTargetNearLocation(apTarget->GetWorldLocation(), 8192.0f, false))
                {
                    bShouldHelp = DAT_1459d9dc8->GetWanttoHelpGroup(apOwner, apTarget);
                }
            }
        }
        else if (apTarget->pCurrentProcess
            && DAT_145ac7a08 - apTarget->pCurrentProcess->GetDeathTimeStamp().fTime < 5.0f
            && apTarget->hMyKiller)
        {
            if (apOwner->GetShouldHelp(apTarget))
                bShouldHelp = true;
        }
        return bShouldHelp;
    }
}
}   // namespace f4m_140e64460

// @f4 0x140e646c0
namespace f4m_140e646c0 {
class ActorValueInfo;

// Only the members this function needs. The layouts follow the PC_PDB_2019 base lists; names marked
// "guess" are reasoned. Virtual slots named SlotXX are not called here and were not identified.

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// The ActorValue singleton holds one ActorValueInfo pointer per actor value.
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    ActorValueInfo* pUnknown00;   // +00 meaning unknown
    ActorValueInfo* pUnknown08;   // +08 meaning unknown
    ActorValueInfo* pAggression;  // +10 registered as "Aggression" (RegisterActorValues)
    ActorValueInfo* pUnknown18;   // +18 meaning unknown
    ActorValueInfo* pUnknown20;   // +20 meaning unknown
    ActorValueInfo* pUnknown28;   // +28 meaning unknown
    ActorValueInfo* pUnknown30;   // +30 meaning unknown
    ActorValueInfo* pUnknown38;   // +38 meaning unknown
    ActorValueInfo* pUnknown40;   // +40 meaning unknown
    ActorValueInfo* pUnknown48;   // +48 meaning unknown
    ActorValueInfo* pUnknown50;   // +50 meaning unknown
    ActorValueInfo* pUnknown58;   // +58 meaning unknown
    ActorValueInfo* pUnknown60;   // +60 meaning unknown
    ActorValueInfo* pUnknown68;   // +68 meaning unknown
    ActorValueInfo* pUnknown70;   // +70 meaning unknown
    ActorValueInfo* pUnknown78;   // +78 meaning unknown
    ActorValueInfo* pUnknown80;   // +80 meaning unknown
    ActorValueInfo* pUnknown88;   // +88 meaning unknown
    ActorValueInfo* pUnknown90;   // +90 meaning unknown
    ActorValueInfo* pConfidence;  // +98 registered as "Confidence" (RegisterActorValues)
};

class TESForm
{
public:
    virtual ~TESForm();

    void* pSourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class BSHandleRefObject : public NiRefObject
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;  // parameter name is a guess
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSource
{
public:
    BSTArray<BSTEventSink<Event>*> Sinks;               // +00 guess
    BSTArray<BSTEventSink<Event>*> PendingRegisters;    // +18 guess
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;  // +30 guess
    BSSpinLock Lock;                                    // +48 guess
    bool bNotifying;                                    // +50 guess
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
    virtual void Slot07(); virtual void Slot08(); virtual void Slot09(); virtual void Slot0A(); virtual void Slot0B(); virtual void Slot0C();
    virtual void Slot0D(); virtual void Slot0E(); virtual void Slot0F(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12();
    virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18();
    virtual void Slot19(); virtual void Slot1A(); virtual void Slot1B(); virtual void Slot1C(); virtual void Slot1D(); virtual void Slot1E();
    virtual void Slot1F(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29(); virtual void Slot2A();
    virtual void Slot2B(); virtual void Slot2C(); virtual void Slot2D(); virtual void Slot2E(); virtual void Slot2F(); virtual void Slot30();
    virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36();
    virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual void Slot3A(); virtual void Slot3B(); virtual void Slot3C();
    virtual void Slot3D(); virtual void Slot3E(); virtual void Slot3F(); virtual void Slot40(); virtual void Slot41(); virtual void Slot42();
    virtual void Slot43(); virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47(); virtual void Slot48();
    virtual void Slot49(); virtual void Slot4A(); virtual void Slot4B(); virtual void Slot4C(); virtual void Slot4D(); virtual void Slot4E();
    virtual void Slot4F(); virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53(); virtual void Slot54();
    virtual void Slot55(); virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59(); virtual void Slot5A();
    virtual void Slot5B(); virtual void Slot5C(); virtual void Slot5D(); virtual void Slot5E(); virtual void Slot5F(); virtual void Slot60();
    virtual void Slot61(); virtual void Slot62(); virtual void Slot63(); virtual void Slot64(); virtual void Slot65(); virtual void Slot66();
    virtual void Slot67(); virtual void Slot68(); virtual void Slot69(); virtual void Slot6A(); virtual void Slot6B(); virtual void Slot6C();
    virtual void Slot6D(); virtual void Slot6E(); virtual void Slot6F(); virtual void Slot70(); virtual void Slot71(); virtual void Slot72();
    virtual void Slot73(); virtual void Slot74(); virtual void Slot75(); virtual void Slot76(); virtual void Slot77(); virtual void Slot78();
    virtual void Slot79(); virtual void Slot7A(); virtual void Slot7B(); virtual void Slot7C(); virtual void Slot7D(); virtual void Slot7E();
    virtual void Slot7F(); virtual void Slot80(); virtual void Slot81(); virtual void Slot82(); virtual void Slot83(); virtual void Slot84();
    virtual void Slot85(); virtual void Slot86(); virtual void Slot87(); virtual void Slot88(); virtual void Slot89(); virtual void Slot8A();
    virtual void Slot8B(); virtual void Slot8C(); virtual void Slot8D(); virtual void Slot8E(); virtual void Slot8F(); virtual void Slot90();
    virtual void Slot91(); virtual void Slot92(); virtual void Slot93(); virtual void Slot94(); virtual void Slot95(); virtual void Slot96();
    virtual void Slot97(); virtual void Slot98(); virtual void Slot99(); virtual void Slot9A(); virtual void Slot9B(); virtual void Slot9C();
    virtual void Slot9D(); virtual void Slot9E(); virtual void Slot9F(); virtual void SlotA0(); virtual void SlotA1(); virtual void SlotA2();
    virtual void SlotA3(); virtual void SlotA4(); virtual void SlotA5(); virtual void SlotA6(); virtual void SlotA7(); virtual void SlotA8();
    virtual void SlotA9(); virtual void SlotAA(); virtual void SlotAB(); virtual void SlotAC(); virtual void SlotAD(); virtual void SlotAE();
    virtual void SlotAF(); virtual void SlotB0(); virtual void SlotB1(); virtual void SlotB2(); virtual void SlotB3(); virtual void SlotB4();
    virtual void SlotB5(); virtual void SlotB6(); virtual void SlotB7(); virtual void SlotB8(); virtual void SlotB9(); virtual void SlotBA();
    virtual void SlotBB(); virtual void SlotBC(); virtual void SlotBD(); virtual void SlotBE(); virtual void SlotBF();
    virtual bool IsDead(bool abNotEssential) const;  // slot C0, parameter name is a guess

    TESObjectCELL* pParentCell;          // +B8
    OBJ_REFR data;                       // +C0
    LOADED_REF_DATA* pLoadedData;        // +F0
    BGSInventoryList* pInventoryList;    // +F8
    ExtraDataList* pExtraList;           // +100 guess: a smart pointer in the original
    unsigned short usRefScale;           // +108
    unsigned char eModelState;           // +10A
    bool bPredestroyed;                  // +10B
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;  // +08 guess
    unsigned char ucFlags;        // +10 guess
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiFlags01;  // +08 guess; bits 17-20 hold the life state
    unsigned int uiFlags02;  // +0C guess
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual void SlotC1(); virtual void SlotC2(); virtual void SlotC3(); virtual void SlotC4(); virtual void SlotC5(); virtual void SlotC6();
    virtual void SlotC7(); virtual void SlotC8(); virtual void SlotC9(); virtual void SlotCA(); virtual void SlotCB(); virtual void SlotCC();
    virtual void SlotCD(); virtual void SlotCE(); virtual void SlotCF(); virtual void SlotD0(); virtual void SlotD1(); virtual void SlotD2();
    virtual void SlotD3(); virtual void SlotD4(); virtual void SlotD5(); virtual void SlotD6(); virtual void SlotD7(); virtual void SlotD8();
    virtual void SlotD9(); virtual void SlotDA(); virtual void SlotDB(); virtual void SlotDC(); virtual void SlotDD(); virtual void SlotDE();
    virtual void SlotDF(); virtual void SlotE0(); virtual void SlotE1(); virtual void SlotE2(); virtual void SlotE3(); virtual void SlotE4();
    virtual void SlotE5(); virtual void SlotE6(); virtual void SlotE7(); virtual void SlotE8(); virtual void SlotE9(); virtual void SlotEA();
    virtual void SlotEB(); virtual void SlotEC(); virtual void SlotED(); virtual void SlotEE(); virtual void SlotEF(); virtual void SlotF0();
    virtual void SlotF1(); virtual void SlotF2(); virtual void SlotF3(); virtual void SlotF4(); virtual void SlotF5(); virtual void SlotF6();
    virtual void SlotF7(); virtual void SlotF8(); virtual void SlotF9(); virtual void SlotFA(); virtual void SlotFB(); virtual void SlotFC();
    virtual void SlotFD();
    virtual bool IsInCombat() const;  // slot FE, guess: true when the actor has an active combat controller
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;  // ActorValueOwner override

    bool GetShouldAttackActor(Actor* apTarget, char acValue);  // parameter names are guesses
    float CalculateCombatStrength(Actor* apOpponent);          // parameter name is a guess
};

class TESAIForm
{
public:
    static float GetConfidenceLevel(unsigned char aeLevel);  // decorated name takes unsigned char; parameter name is a guess
};

namespace
{

// src: PC_PDB_2019 0x140e646c0
bool CheckShouldAvoid(Actor* apOwner, Actor* apTarget)
{
    bool bShouldAvoid = false;
    if (!apOwner->IsInCombat() && !apTarget->IsDead(false)) {
        unsigned int uiLifeState = (apTarget->uiFlags01 >> 17) & 0xF;
        if (uiLifeState != 3 && uiLifeState != 6) {  // guess: 3 = unconscious, 6 = restrained
            const ActorValueInfo* pAggressionInfo = ActorValue::QInstance().pAggression;
            if (apOwner->GetActorValue(*pAggressionInfo) <= 0.0f
                && apTarget->GetShouldAttackActor(apOwner, -1)) {
                float fOwnerStrength = apOwner->CalculateCombatStrength(apTarget);
                float fTargetStrength = apTarget->CalculateCombatStrength(apOwner);
                if (fTargetStrength == 0.0f)
                    fTargetStrength = 1.0f;
                const ActorValueInfo* pConfidenceInfo = ActorValue::QInstance().pConfidence;
                float fConfidence = apOwner->GetActorValue(*pConfidenceInfo);
                if (fOwnerStrength / fTargetStrength < TESAIForm::GetConfidenceLevel((unsigned char)fConfidence))
                    bShouldAvoid = true;
            }
        }
    }
    return bShouldAvoid;
}

}
}   // namespace f4m_140e646c0

// @f4 0x140e64e70
namespace f4m_140e64e70 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class BGSAttractionRule;

// src: PC_PDB_2019 (BGSKeyword::GetAttractionRuleForKeyword, 0x140568f70)
class BGSKeyword : public TESForm
{
public:
    static BGSAttractionRule* GetAttractionRuleForKeyword(const BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 (BGSAttractionRule: nested ATTRACTION_RULE_DATA at +0x20)
class BGSAttractionRule : public TESForm
{
public:
    struct ATTRACTION_RULE_DATA
    {
        float fRadius;       // 0x00
        float fMinDelay;     // 0x04
        float fMaxDelay;     // 0x08
        bool bRequiresLOS;   // 0x0c
        bool bCombatTarget;  // 0x0d
    };

    ATTRACTION_RULE_DATA Data;   // 0x20
};

// src: PC_PDB_2019 (AttractionObjectLOSManager::CalculateAttractionObjectLOS, 0x1408350f0)
class AttractionObjectLOSManager
{
public:
    bool CalculateAttractionObjectLOS(Actor* apOwner, TESObjectREFR* apRef, float afRadius);
};

// TESObjectREFR methods not yet declared in TESObjectREFR.h:
// CheckKeywordAttraction (0x1403f72a0), GetDistanceSqFromReference (0x14040f6f0), GetHandle (0x140411410).
const BGSKeyword* FUN_1403f72a0(const TESObjectREFR* apThis, const TESObjectREFR& arRef);
float FUN_14040f6f0(const TESObjectREFR* apThis, const TESObjectREFR* apRef, bool abUse3DMax, bool abUseZ, bool abRelativeToOwner);
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& FUN_140411410(
    TESObjectREFR* apThis,
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arOut);

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);

    template <class T>
    unsigned int CRC64(const T& aData, unsigned int aInitialValue)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }
}

struct KeywordDelayEntry_140e64e70
{
    const BGSKeyword* Key;              // 0x00
    AITimeStamp Value;                  // 0x08
    KeywordDelayEntry_140e64e70* pNext; // 0x10
};

struct KeywordDelayHashMap_140e64e70
{
    const KeywordDelayEntry_140e64e70* FindEntry(unsigned int auiHashValue, const BGSKeyword* const& aKey) const
    {
        const KeywordDelayEntry_140e64e70* pFound = 0;
        if (pTable)
        {
            const KeywordDelayEntry_140e64e70* pEntry = &pTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAt(const BGSKeyword* const& aKey, AITimeStamp& aValue) const
    {
        const KeywordDelayEntry_140e64e70* pEntry = FindEntry(BSCRC32::CRC64(aKey, 0), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->Value;
        return bFound;
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    unsigned int uiSize;                      // 0x0c
    unsigned int uiFree;                      // 0x10
    unsigned int uiLastFree;                  // 0x14
    KeywordDelayEntry_140e64e70* pTerminator; // 0x18
    uint64_t unk20;                           // 0x20
    KeywordDelayEntry_140e64e70* pTable;      // 0x28
};

extern KeywordDelayHashMap_140e64e70 DAT_143794df0;
extern float DAT_145ac7a08;
extern SettingT<GameSettingCollection> fDistanceforAttractionObject;
extern AttractionObjectLOSManager* DAT_145a59110;

namespace
{
    // src: PC_PDB_2019 (struct AttractData in Game/AI/AIProcess_High.cpp)
    struct AttractData
    {
        AttractData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, const BGSKeyword* apKeyword)
            : hRef(ahRef), pKeyword(apKeyword)
        {
        }

        AttractData(AttractData&& aOther)
            : hRef(aOther.hRef), pKeyword(aOther.pKeyword)
        {
        }

        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 0x00
        const BGSKeyword* pKeyword;                                             // 0x08
    };
}

// src: PC_PDB_2019 (BSScrapArray<T> over shared BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(T&& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(std::move(arItem));
        return uiIndex;
    }
};

// src: PC_PDB_2019 (closure of lambda_ce48759b82db5b174c4cf4cb276f15a1 in AIProcess::UpdateDetection)
class lambda_ce48759b82db5b174c4cf4cb276f15a1
{
public:
    lambda_ce48759b82db5b174c4cf4cb276f15a1(Actor*& _ApOwner, BSScrapArray<AttractData>& _AttractObjects)
        : apOwner(_ApOwner), attractObjects(_AttractObjects)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectREFR& arRef) const;

    Actor*& apOwner;                            // 0x00
    BSScrapArray<AttractData>& attractObjects;  // 0x08
};

static inline bool TestFlagBit(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

static inline bool GetDisabledOrDeleted(const TESForm& arForm)
{
    return TestFlagBit(arForm.iFormFlags, 11) || TestFlagBit(arForm.iFormFlags, 5);
}

static inline bool HasAttractionKeywordFlag(const TESForm& arForm)
{
    return TestFlagBit(arForm.sInGameFormFlags, 5);
}

// src: PC_PDB_2019 0x140e64e70
BSContainer::ForEachResult lambda_ce48759b82db5b174c4cf4cb276f15a1::operator()(TESObjectREFR& arRef) const
{
    if (&arRef != apOwner && !GetDisabledOrDeleted(arRef) && HasAttractionKeywordFlag(arRef))
    {
        const BGSKeyword* pKeyword = FUN_1403f72a0(&arRef, *apOwner);
        if (pKeyword)
        {
            BGSAttractionRule* pRule = BGSKeyword::GetAttractionRuleForKeyword(pKeyword);
            if (!pRule || !pRule->Data.bCombatTarget)
            {
                AITimeStamp delay;
                if (!DAT_143794df0.GetAt(pKeyword, delay) || (delay.fTimeStamp - DAT_145ac7a08) <= 0.0f)
                {
                    const float fRadius = pRule ? pRule->Data.fRadius : fDistanceforAttractionObject.uValue.f;
                    if (FUN_14040f6f0(&arRef, apOwner, false, false, true) <= fRadius * fRadius)
                    {
                        if (!pRule || !pRule->Data.bRequiresLOS ||
                            DAT_145a59110->CalculateAttractionObjectLOS(apOwner, &arRef, -1.0f))
                        {
                            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
                            attractObjects.Add(AttractData(FUN_140411410(&arRef, hRef), pKeyword));
                        }
                    }
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140e64e70
