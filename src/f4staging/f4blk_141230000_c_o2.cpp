// src/f4staging/f4blk_141230000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x14123c030
namespace f4m_14123c030 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14123c030 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14123c030 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14123c030* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry14123c030* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14123c030(void* context, Entry14123c030** item)
{
    EntryManager14123c030* manager = DAT_1458cd0a0;
    Entry14123c030* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14123c030

// @f4 0x14123c080
namespace f4m_14123c080 {
class BSHandleRefObject : public NiRefObject {};
class TESFile;
class CombatController;
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
class TESBoundObject;
class AIProcess;
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESPackage;
struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};
template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    bool cNotifying;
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
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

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
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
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

    unsigned int uiFlags01;  // +08 guess
    unsigned int uiFlags02;  // +0C guess
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess
};

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table types cut down to the two template arguments this layout needs (the real traits take more).
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>,
                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >
{
    BSTScatterTableEntry<Key, Value>* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class AITimer
{
public:
    float fStartTime;  // name inferred
    float fDuration;   // name inferred
};

class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                  // +30
    unsigned uiRegisteredEvents;                                      // +38
    unsigned uiModifiedCount;                                         // +3C
};

class CombatController : public CombatEventSource
{
public:
    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
};

// Member types inferred from the inventory and equipment constructors and their save routines.
class CombatInventoryItem;
template<class T> class NiPointer { T* m_pObject; };
class CombatEquipment
{
    BSTArray<NiPointer<CombatInventoryItem> > items; // name inferred
    float fUnknown18; // meaning unknown
    float fUnknown1C; // meaning unknown
    float fUnknown20; // meaning unknown
    float fUnknown24; // meaning unknown
    uint16_t uiUnknown28; // meaning unknown
};

class BGSObjectInstance;
class CombatInventory
{
public:
    CombatController* pController; // name inferred
    BSTArray<NiPointer<CombatInventoryItem> > itemsByCategory[7]; // constructor initializes seven arrays
    BSTArray<BGSObjectInstance> uiUnknownB0; // meaning unknown
    BSTArray<TESForm*> uiUnknownC8; // meaning unknown
    uint64_t uiUnknownE0; // meaning unknown
    BSTHashMap<BGSObjectInstance, unsigned> uiUnknownE8; // meaning unknown
    BSTArray<BGSObjectInstance> uiUnknown118; // meaning unknown
    CombatEquipment uiUnknown130; // meaning unknown
    CombatEquipment uiUnknown160; // meaning unknown
    BSTArray<class TimedItem> uiUnknown190; // meaning unknown
    AITimer uiUnknown1A8; // meaning unknown
    float fUnknown1B0; // meaning unknown
    float fUnknown1B4; // meaning unknown
    float fUnknown1B8; // meaning unknown
    float fUnknown1BC; // meaning unknown
    float fUnknown1C0; // meaning unknown
    float fUnknown1C4; // meaning unknown
    float fUnknown1C8; // meaning unknown
    float fUnknown1CC; // meaning unknown
    float fUnknown1D0; // meaning unknown
    float fUnknown1D4; // meaning unknown
    float fUnknown1D8; // meaning unknown
    float fUnknown1DC; // meaning unknown
};

class AITimeStamp
{
public:
    AITimeStamp(float afTime) : fTimeStamp(afTime) {}
    float fTimeStamp;
};

class CombatState
{
public:
    uint64_t uiUnknown0;    // meaning unknown
    uint64_t uiUnknown8;    // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint32_t uiUnknown58;   // meaning unknown
    AITimeStamp kLastAttackedTimestamp;  // +5C (name from the local this function reads it into)
};

class CombatRange
{
public:
    CombatRange(float afMinRange, float afMaxRange) : fMinRange(afMinRange), fMaxRange(afMaxRange) {}
    CombatRange& operator=(const CombatRange& arRange)
    {
        fMinRange = arRange.fMinRange;
        fMaxRange = arRange.fMaxRange;
        return *this;
    }
    float fMinRange;
    float fMaxRange;
};

class CombatUtilities
{
public:
    static bool IsTargetIncapacitated(Actor* apTarget);
};

class CombatAIFormulas
{
public:
    static void CalcAdvanceRanges(Actor* apActor, Actor* apTarget, CombatRange& arRange);
    static float CalcModifiedOffensiveMult(Actor* apActor);
    static float Interpolate(float afValue, float afMin, float afMid, float afMax);
};

extern SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMin;
extern SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMid;
extern SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMax;
extern SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMin;
extern SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMid;
extern SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMax;
extern SettingT<GameSettingCollection> fCombatAdvanceRadiusStaggerMult;
extern SettingT<GameSettingCollection> fCombatAdvanceLastAttackedThreshold;
extern float DAT_142c4b1f4;  // default time stamp when there is no combat controller
extern float DAT_145ac7a08;  // current AI time

// Not bound in the symbol map: CombatAIFormulas::CalcDefensiveMult and
// CombatUtilities::CalculateAttackRange.
float FUN_14123b710(Actor* apActor);
float FUN_1410b82a0(Actor* apTarget, Actor* apActor);

// src: PC_PDB_2019 0x14123c080
void CombatAIFormulas::CalcAdvanceRanges(Actor* apActor, Actor* apTarget, CombatRange& arRange)
{
    float fOffensiveMult = CalcModifiedOffensiveMult(apActor);
    float fDefensiveMult = FUN_14123b710(apActor);
    if (CombatUtilities::IsTargetIncapacitated(apTarget))
        fDefensiveMult *= fCombatAdvanceRadiusStaggerMult.uValue.f;
    float fMult = fDefensiveMult - fOffensiveMult;

    float fMinRange = Interpolate(fMult, fCombatAdvanceInnerRadiusMin.uValue.f,
        fCombatAdvanceInnerRadiusMid.uValue.f, fCombatAdvanceInnerRadiusMax.uValue.f);
    float fMaxRange = Interpolate(fMult, fCombatAdvanceOuterRadiusMin.uValue.f,
        fCombatAdvanceOuterRadiusMid.uValue.f, fCombatAdvanceOuterRadiusMax.uValue.f);
    arRange.fMinRange = fMinRange;
    arRange.fMaxRange = fMaxRange;

    if (fMult > 0.0f)
    {
        float fRangeOffset = 0.0f;
        if (apActor->pCombatController)
            fRangeOffset = apActor->pCombatController->pCombatInventory->fUnknown1B4;

        float fAttackRange = FUN_1410b82a0(apTarget, apActor);
        AITimeStamp flastAttackedTimestamp = apActor->pCombatController
            ? apActor->pCombatController->pCombatState->kLastAttackedTimestamp
            : AITimeStamp(DAT_142c4b1f4);

        if (fAttackRange > arRange.fMinRange + fRangeOffset
            || fRangeOffset > arRange.fMinRange + fAttackRange
            || DAT_145ac7a08 - flastAttackedTimestamp.fTimeStamp > fCombatAdvanceLastAttackedThreshold.uValue.f)
        {
            arRange = CombatRange(fCombatAdvanceInnerRadiusMid.uValue.f, fCombatAdvanceOuterRadiusMid.uValue.f);
        }
    }
}
}   // namespace f4m_14123c080

// @f4 0x14123c1f0
namespace f4m_14123c1f0 {
extern "C" {
    extern float DAT_14371e818;
    extern float DAT_14371e800;
    float FUN_14123ba30(float a, float b, float c);
    void* FUN_140dfcb30();
}

struct FUN_140dfcb30_Result {
    uint64_t unk00;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    float unk50;
    float unk54;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    float unk68;
    float unk6c;
    float unk70;
    float unk74;
    float unk78;
    float unk7c;
    float unk80;
};

void FUN_14123c1f0(float a, float b, float c, float d) {
    FUN_140dfcb30_Result* result = static_cast<FUN_140dfcb30_Result*>(FUN_140dfcb30());
    float factor_05 = DAT_14371e818;
    float factor_unknown = DAT_14371e800;
    float val_from_rax = result->unk80;

    FUN_14123ba30(val_from_rax, factor_unknown, factor_05);
}
}   // namespace f4m_14123c1f0

// @f4 0x14123c220
namespace f4m_14123c220 {
extern "C" void* FUN_140dfcb30(void* self);
extern "C" float FUN_14123ba30(float a, float b, float c);
extern "C" float FUN_140d864d0(void* self);
extern "C" float DAT_14371e848;
extern "C" float DAT_14371e830;
extern "C" float DAT_142c49180;

extern "C" float FUN_14123c220(void* self)
{
    void* obj = FUN_140dfcb30(self);
    float xmm6 = FUN_14123ba30(*reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0x80), DAT_14371e830, DAT_14371e848);
    float xmm0 = FUN_140d864d0(self) * DAT_142c49180;
    if (xmm6 > xmm0) {
        xmm0 = xmm6;
    }
    return xmm0;
}
}   // namespace f4m_14123c220

// @f4 0x14123c280
namespace f4m_14123c280 {
extern "C" {
    extern float DAT_14371e8a8;
    extern float DAT_14371e890;
    float FUN_14123ba30(float a, float b, float c);
    void* FUN_140dfcb30();
}

struct FUN_140dfcb30_Result {
    uint64_t unk00;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    float unk50;
    float unk54;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    float unk68;
    float unk6c;
    float unk70;
    float unk74;
    float unk78;
    float unk7c;
    float unk80;
};

void FUN_14123c280(float a, float b, float c, float d) {
    FUN_140dfcb30_Result* result = static_cast<FUN_140dfcb30_Result*>(FUN_140dfcb30());
    float factor_05 = DAT_14371e8a8;
    float factor_unknown = DAT_14371e890;
    float val_from_rax = result->unk80;

    FUN_14123ba30(val_from_rax, factor_unknown, factor_05);
}
}   // namespace f4m_14123c280

// @f4 0x14123c2b0
namespace f4m_14123c2b0 {
char* FUN_140dfcb30(void* object);
float FUN_14123ba30(float value, float low, float high);
extern float DAT_14371e8c0;
extern float DAT_14371e8d8;

// src: reasoned name (passes the float at offset 0x7C of the object FUN_140dfcb30 returns, with the two global limits
// DAT_14371e8c0 and DAT_14371e8d8, on to FUN_14123ba30).
float FUN_14123c2b0(void* object)
{
    return FUN_14123ba30(*reinterpret_cast<float*>(FUN_140dfcb30(object) + 0x7C), DAT_14371e8c0, DAT_14371e8d8);
}
}   // namespace f4m_14123c2b0

// @f4 0x14123c400
namespace f4m_14123c400 {
// Same code as 0x14007b910 (matched). Original name unknown.

extern float DAT_14371e9f8;

float FUN_14123c400()
{
    return DAT_14371e9f8;
}
}   // namespace f4m_14123c400

// @f4 0x14123c410
namespace f4m_14123c410 {
char* FUN_140dfcb30(void* object);
float FUN_14123ba30(float value, float low, float high);
extern float DAT_14371e9c8;
extern float DAT_14371e9e0;

// src: reasoned name (passes the float at offset 0x7C of the object FUN_140dfcb30 returns, with the two global limits
// DAT_14371e9c8 and DAT_14371e9e0, on to FUN_14123ba30).
float FUN_14123c410(void* object)
{
    return FUN_14123ba30(*reinterpret_cast<float*>(FUN_140dfcb30(object) + 0x7C), DAT_14371e9c8, DAT_14371e9e0);
}
}   // namespace f4m_14123c410

// @f4 0x14123c440
namespace f4m_14123c440 {
extern float DAT_14371f460;
extern float DAT_14371f448;
extern float DAT_14371f490;
extern float DAT_14371f478;
extern float DAT_142c48d60;

struct Settings_14123c440
{
    char pad00[0x84];
    float first;            // 0x84
    char pad88[0x1c];
    float second;           // 0xa4
};

Settings_14123c440* FUN_140dfcb30();
float FUN_14123ba30(float a, float b, float c);
float FUN_141b12e50(float a, float b);

float FUN_14123c440()
{
    Settings_14123c440* settings = FUN_140dfcb30();
    float a = FUN_14123ba30(settings->first, DAT_14371f448, DAT_14371f460);
    float b = FUN_14123ba30(settings->second, DAT_14371f478, DAT_14371f490);
    return (FUN_141b12e50(-b, b) + DAT_142c48d60) * a;
}
}   // namespace f4m_14123c440

// @f4 0x14123c4d0
namespace f4m_14123c4d0 {
extern "C" const float DAT_14371f898;
extern "C" const float DAT_14371f880;
extern "C" const float DAT_14371f8c8;
extern "C" const float DAT_14371f8b0;

struct ValueSource {
    virtual void Slot0();
    virtual float GetValue(void* context);
};

struct Target {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    ValueSource source;
};

struct Context {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* current;
};

struct Scaler {
    float FUN_14123c4d0(Target* target);
};

float FUN_140dfe680(Scaler* self, Target* target);
Context* FUN_14006b1f0();
float MapRangeClamped(float value, float a, float b, float c, float d);

float Scaler::FUN_14123c4d0(Target* target)
{
    float scale = FUN_140dfe680(this, target);
    Context* ctx = FUN_14006b1f0();
    float value = target->source.GetValue(ctx->current);
    return MapRangeClamped(value / scale, DAT_14371f8b0, DAT_14371f8c8, DAT_14371f880, DAT_14371f898);
}
}   // namespace f4m_14123c4d0

// @f4 0x14123c540
namespace f4m_14123c540 {
class TESCombatStyle
{
public:
    char pad00[0x84];
    float fDistractMin;
    char pad88[0x1c];
    float fDistractVariance;
};

class Actor
{
public:
    TESCombatStyle* GetCombatStyle() const;
    float GetRadius() const;
};

class CombatAIFormulas
{
public:
    static float CalcDistractDistance(Actor* apActor, Actor* apTarget);
};

float LerpByFactor(float value, float min, float max);
extern "C" float FUN_141b12e50(float min, float max);

extern const float DAT_14371f8f8;
extern const float DAT_14371f8e0;
extern const float DAT_14371f490;
extern const float DAT_14371f478;
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x14123c540
float CombatAIFormulas::CalcDistractDistance(Actor* apActor, Actor* apTarget)
{
    TESCombatStyle* style = apActor->GetCombatStyle();
    float base = LerpByFactor(style->fDistractMin, DAT_14371f8e0, DAT_14371f8f8);
    float spread = LerpByFactor(style->fDistractVariance, DAT_14371f478, DAT_14371f490);
    base *= FUN_141b12e50(-spread, spread) + DAT_142c48d60;
    return apTarget->GetRadius() + base;
}
}   // namespace f4m_14123c540

// @f4 0x14123c5e0
namespace f4m_14123c5e0 {
char* FUN_140dfcb30(void* object);
float FUN_14123ba30(float value, float low, float high);
extern float DAT_14371f850;
extern float DAT_14371f868;

// src: reasoned name (passes the float at offset 0x88 of the object FUN_140dfcb30 returns, with the two global limits
// DAT_14371f850 and DAT_14371f868, on to FUN_14123ba30).
float FUN_14123c5e0(void* object)
{
    return FUN_14123ba30(*reinterpret_cast<float*>(FUN_140dfcb30(object) + 0x88), DAT_14371f850, DAT_14371f868);
}
}   // namespace f4m_14123c5e0

// @f4 0x14123c610
namespace f4m_14123c610 {
char* FUN_140dfcb30(void* object);
float FUN_14123ba30(float value, float low, float high);
extern float DAT_14371f970;
extern float DAT_14371f988;

// src: reasoned name (passes the float at offset 0x8C of the object FUN_140dfcb30 returns, with the two global limits
// DAT_14371f970 and DAT_14371f988, on to FUN_14123ba30).
float FUN_14123c610(void* object)
{
    return FUN_14123ba30(*reinterpret_cast<float*>(FUN_140dfcb30(object) + 0x8C), DAT_14371f970, DAT_14371f988);
}
}   // namespace f4m_14123c610

// @f4 0x14123c640
namespace f4m_14123c640 {
char* FUN_140dfcb30(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
float FUN_14123c640(void* p0)
{
    char* r1 = FUN_140dfcb30(p0);
    float v2 = *reinterpret_cast<float*>((r1 + 0x90));
    return v2;
}
}   // namespace f4m_14123c640

// @f4 0x14123c660
namespace f4m_14123c660 {
char* FUN_140dfcb30(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
float FUN_14123c660(void* p0)
{
    char* r1 = FUN_140dfcb30(p0);
    float v2 = *reinterpret_cast<float*>((r1 + 0x94));
    return v2;
}
}   // namespace f4m_14123c660

// @f4 0x14123c680
namespace f4m_14123c680 {
char* FUN_140dfcb30(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
float FUN_14123c680(void* p0)
{
    char* r1 = FUN_140dfcb30(p0);
    float v2 = *reinterpret_cast<float*>((r1 + 0x98));
    return v2;
}
}   // namespace f4m_14123c680

// @f4 0x14123c6a0
namespace f4m_14123c6a0 {
char* FUN_140dfcb30(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
float FUN_14123c6a0(void* p0)
{
    char* r1 = FUN_140dfcb30(p0);
    float v2 = *reinterpret_cast<float*>((r1 + 0x9C));
    return v2;
}
}   // namespace f4m_14123c6a0

// @f4 0x14123c6c0
namespace f4m_14123c6c0 {
char* FUN_140dfcb30(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_14123c6c0(void* p0)
{
    char* r1 = FUN_140dfcb30(p0);
    uint32_t v2 = *reinterpret_cast<uint32_t*>((r1 + 0xA0));
    return v2;
}
}   // namespace f4m_14123c6c0

// @f4 0x14123c6e0
namespace f4m_14123c6e0 {
extern float DAT_14371fda8;  // src: reasoned

class Actor;  // src: PC_PDB_2019 0x14123c6e0

// src: PC_PDB_2019 0x14123c6e0 (Actor::GetActorWidthOrRefDiameter, address-bound)
float FUN_140d86590(Actor* apActor);

// src: PC_PDB_2019 0x14123c6e0
class CombatAIFormulas {
public:
    static float CalcRelentDistance(Actor* apActor, Actor* apTarget);
};

// src: PC_PDB_2019 0x14123c6e0
float CombatAIFormulas::CalcRelentDistance(Actor* apActor, Actor* apTarget) {
    float base = DAT_14371fda8;
    float width = FUN_140d86590(apActor) + FUN_140d86590(apTarget);
    return width * 1.4142135f + base;
}
}   // namespace f4m_14123c6e0

// @f4 0x14123c740
namespace f4m_14123c740 {
struct Actor;

extern float DAT_14371fdf0;
float FUN_140d86590(const Actor* actor);

float FUN_14123c740(const Actor* first, const Actor* second)
{
    const float separationMargin = DAT_14371fdf0;
    return (FUN_140d86590(first) + FUN_140d86590(second)) + separationMargin;
}
}   // namespace f4m_14123c740

// @f4 0x14123c7a0
namespace f4m_14123c7a0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123c7a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123c7a0

// @f4 0x14123c820
namespace f4m_14123c820 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123c820(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123c820

// @f4 0x14123c8b0
namespace f4m_14123c8b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14123c8b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14123c8b0

// @f4 0x14123c8d0
namespace f4m_14123c8d0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14123c8d0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14123c8d0

// @f4 0x14123c920
namespace f4m_14123c920 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123c920(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123c920

// @f4 0x14123c970
namespace f4m_14123c970 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123c970(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123c970

// @f4 0x14123caa0
namespace f4m_14123caa0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123caa0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123caa0

// @f4 0x14123caf0
namespace f4m_14123caf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123caf0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123caf0

// @f4 0x14123cb40
namespace f4m_14123cb40 {
class AIProcess;
class ActorMover;
class BGSKeyword;
class BGSLocation;
class MovementControllerNPC;
class TESForm;
class TESPackage;

// src: reasoned layout for the cover distance limits
class CombatRangeData
{
public:
    std::aligned_storage<0x1B0, 8>::type precedingData;
    float maxRange;
    std::aligned_storage<0x28, 4>::type interveningData;
    float activeMaxRange;
};

// src: reasoned layout from the actor's combat controller access
class CombatController
{
public:
    std::aligned_storage<0x50, 8>::type controllerState;
    CombatRangeData* rangeData;
};

// src: PC_PDB_2019 0x14123cb40
class Actor
{
public:
    std::aligned_storage<0x2D0, 8>::type baseSubobjects;
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
};

// src: PC_PDB_2019 0x14123cb40
class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}

    float fMinRange;
    float fMaxRange;
};

// src: PC_PDB_2019 0x14123cb40
class CombatAIFormulas
{
public:
    static void CalcCoverRanges(Actor* apActor, const NiPoint3& arTargetLocation, CombatRange& arCoverRange);

    // src: PC_PDB_2019 0x1412416b0
    static void CalcActiveOptimalRanges(Actor* apActor, const NiPoint3& arTargetLocation, CombatRange& arOptimalRange);
};

// src: PC_PDB_2019 0x143720658
extern SettingT<GameSettingCollection> fCombatCoverRangeMultMax;
// src: PC_PDB_2019 0x143720688
extern SettingT<GameSettingCollection> fCombatCoverRangeOffsetMax;
// src: PC_PDB_2019 0x143720640
extern SettingT<GameSettingCollection> fCombatCoverRangeMultMin;
// src: PC_PDB_2019 0x143720718
extern SettingT<GameSettingCollection> fCombatCoverMinimumRange;
// src: PC_PDB_2019 0x143720670
extern SettingT<GameSettingCollection> fCombatCoverRangeOffsetMin;

// src: PC_PDB_2019 0x14123cb40
void CombatAIFormulas::CalcCoverRanges(Actor* apActor, const NiPoint3& arTargetLocation, CombatRange& arCoverRange)
{
    if (!apActor->pCombatController)
        return;

    CombatRange optimalRange;
    CalcActiveOptimalRanges(apActor, arTargetLocation, optimalRange);

    const CombatRangeData* rangeData = apActor->pCombatController->rangeData;
    // Q14: Read the secondary limit before the primary limit.
    const float activeMaxRange = rangeData->activeMaxRange;
    float maxAllowed = rangeData->maxRange;
    if (maxAllowed >= activeMaxRange)
        maxAllowed = activeMaxRange;

    const float scaledMax = fCombatCoverRangeMultMax.uValue.f * optimalRange.fMaxRange + fCombatCoverRangeOffsetMax.uValue.f;
    const float nonnegativeMax = scaledMax > 0.0f ? scaledMax : 0.0f;
    const float coverMax = !(nonnegativeMax >= maxAllowed) ? nonnegativeMax : maxAllowed;
    arCoverRange.fMaxRange = coverMax;

    const float scaledMin = fCombatCoverRangeMultMin.uValue.f * optimalRange.fMinRange + fCombatCoverRangeOffsetMin.uValue.f;
    const float clampedMin = scaledMin > fCombatCoverMinimumRange.uValue.f ? scaledMin : fCombatCoverMinimumRange.uValue.f;
    arCoverRange.fMinRange = !(clampedMin >= coverMax) ? clampedMin : coverMax;
}
}   // namespace f4m_14123cb40

// @f4 0x14123ccd0
namespace f4m_14123ccd0 {
uint64_t FUN_140dfcb30();
uint64_t FUN_14123ba30(float, float, float);

extern float DAT_143720780;
extern float DAT_143720768;

uint64_t FUN_14123ccd0()
{
    const uint64_t callResult41 = FUN_140dfcb30();
    const float value121 = *reinterpret_cast<const float*>(callResult41 + 0xbc);
    if (!(value121 > _mm_cvtss_f32(_mm_setzero_ps()))) {
        return callResult41;
    } else {
        const float value251 = DAT_143720780;
        const float value331 = DAT_143720768;
        return FUN_14123ba30(value121, value331, value251);
    }
}
}   // namespace f4m_14123ccd0

// @f4 0x14123cd10
namespace f4m_14123cd10 {
float FUN_14123b870(void* subject) throw();
float FUN_14123ba90(float value, float first, float second, float third) throw();
// A random number between the two bounds.
float FUN_141b12e50(float low, float high) throw();

extern float DAT_1437208a0;
extern float DAT_1437208b8;
extern float DAT_1437208d0;
extern float DAT_1437208e8;

// The subject's value shaped by three settings and then varied at random by up to the fourth setting.
float FUN_14123cd10(void* subject)
{
    float shaped = FUN_14123ba90(FUN_14123b870(subject), DAT_1437208a0, DAT_1437208b8, DAT_1437208d0);
    return (FUN_141b12e50(-DAT_1437208e8, DAT_1437208e8) + 1.0f) * shaped;
}
}   // namespace f4m_14123cd10

// @f4 0x14123cd80
namespace f4m_14123cd80 {
extern float FUN_14123b800();
extern float FUN_14123ba90(float a, float b, float c, float d);
extern float FUN_141b12e50(float lo, float hi);

extern float DAT_1437209d8;
extern float DAT_1437209c0;
extern float DAT_1437209a8;
extern float DAT_1437209f0;
extern float DAT_142c48d60;

// Scales a value drawn from the symmetric range [-r, r] (plus an offset)
// by a factor computed from the current state.
float FUN_14123cd80()
{
    float scale = FUN_14123ba90(FUN_14123b800(), DAT_1437209a8, DAT_1437209c0, DAT_1437209d8);
    return (FUN_141b12e50(-DAT_1437209f0, DAT_1437209f0) + DAT_142c48d60) * scale;
}
}   // namespace f4m_14123cd80

// @f4 0x14123cdf0
namespace f4m_14123cdf0 {
extern float DAT_143720ab0;
extern float DAT_143720ac8;
extern float DAT_143720ae0;
extern float DAT_143720af8;

float LerpByFactor(float a, float b, float c);
float MapRangeClamped(float value, float inLow, float inHigh, float outLow, float outHigh);

struct Inner_14123cdf0
{
    char pad00[0x48];
    void* field48;              // 0x48
};

struct Obj_14123cdf0
{
    char pad00[0x328];
    Inner_14123cdf0* inner;     // 0x328

    float FUN_14123cdf0();
};

float FUN_14108e370(void* arg);
float FUN_140d7a310(Obj_14123cdf0* self, float arg);
float FUN_14123b710(Obj_14123cdf0* self);

float Obj_14123cdf0::FUN_14123cdf0()
{
    if (inner)
    {
        float current = FUN_140d7a310(this, FUN_14108e370(inner->field48));
        float threshold = LerpByFactor(FUN_14123b710(this), DAT_143720ac8, DAT_143720ab0);
        if (current > threshold)
            return MapRangeClamped(current, threshold, DAT_143720ac8, DAT_143720ae0, DAT_143720af8);
        return 0.0f;
    }
    return 0.0f;
}
}   // namespace f4m_14123cdf0

// @f4 0x14123cf10
namespace f4m_14123cf10 {
extern float DAT_143720c48;
extern float DAT_143720c60;
void FUN_141b12e50(float, float);

void FUN_14123cf10()
{
    FUN_141b12e50(DAT_143720c48, DAT_143720c60);
}
}   // namespace f4m_14123cf10

// @f4 0x14123cf30
namespace f4m_14123cf30 {
extern "C" const float DAT_143720d80;

// src: reasoned - return the float constant at DAT_143720d80
float FUN_14123cf30()
{
    return DAT_143720d80;
}
}   // namespace f4m_14123cf30

// @f4 0x14123cf40
namespace f4m_14123cf40 {
extern float DAT_143720e28;

float FUN_14123cf40()
{
    return DAT_143720e28;
}
}   // namespace f4m_14123cf40

// @f4 0x14123cf50
namespace f4m_14123cf50 {
extern "C" float FUN_14123b730();
extern "C" void FUN_14123ba90(float, float, float, float);

extern float DAT_143720f48;
extern float DAT_143720f60;
extern float DAT_143720f78;

void FUN_14123cf50()
{
    FUN_14123ba90(FUN_14123b730(), DAT_143720f48, DAT_143720f60, DAT_143720f78);
}
}   // namespace f4m_14123cf50

// @f4 0x14123cf80
namespace f4m_14123cf80 {
extern "C" float FUN_14123b730();
extern "C" void FUN_14123ba90(float, float, float, float);

extern float DAT_143721158;
extern float DAT_143721170;
extern float DAT_143721188;

void FUN_14123cf80()
{
    FUN_14123ba90(FUN_14123b730(), DAT_143721158, DAT_143721170, DAT_143721188);
}
}   // namespace f4m_14123cf80

// @f4 0x14123cfb0
namespace f4m_14123cfb0 {
extern float DAT_143721290;

float FUN_14123cfb0()
{
    return DAT_143721290;
}
}   // namespace f4m_14123cfb0

// @f4 0x14123cfc0
namespace f4m_14123cfc0 {
extern "C" float FUN_14123b730();
extern "C" void FUN_14123ba90(float, float, float, float);

extern float DAT_1437212d8;
extern float DAT_1437212f0;
extern float DAT_143721308;

void FUN_14123cfc0()
{
    FUN_14123ba90(FUN_14123b730(), DAT_1437212d8, DAT_1437212f0, DAT_143721308);
}
}   // namespace f4m_14123cfc0
