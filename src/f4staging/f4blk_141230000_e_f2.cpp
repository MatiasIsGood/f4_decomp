// src/f4staging/f4blk_141230000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <math.h>

// @f4 0x14123e370
namespace f4m_14123e370 {
extern float DAT_14371d6a8;
extern float DAT_14371d690;
extern float DAT_145ac7a08;
extern float DAT_14371d858;

float LerpByFactor(float a, float b, float c);

class Actor;

struct CombatStyleStub
{
    char pad00[0x70];
    float fMult;        // 0x70
};

class TESCombatStyle : public CombatStyleStub {};

float FUN_14123b710(Actor* apActor);

struct AITimeStamp
{
    float fTime;
};

struct ProcessStub
{
    char pad00[0x64];
    AITimeStamp stamp;  // 0x64
};

inline float TimeSince(AITimeStamp ts) { return DAT_145ac7a08 - ts.fTime; }

struct ControllerStub
{
    char pad00[0x48];
    ProcessStub* pProc; // 0x48
};

class Actor
{
public:
    TESCombatStyle* GetCombatStyle() const;

    char pad00[0x328];
    ControllerStub* pCombatController;  // 0x328
};

struct CombatAIFormulas
{
    static float CalcBlockAttackChance(Actor* apActor);
};

// src: PC_PDB_2019 0x14123e370
float CombatAIFormulas::CalcBlockAttackChance(Actor* apActor)
{
    float fChance = LerpByFactor(FUN_14123b710(apActor), DAT_14371d690, DAT_14371d6a8);
    if (apActor->pCombatController)
    {
        float fElapsed = TimeSince(apActor->pCombatController->pProc->stamp);
        if (fElapsed < DAT_14371d858)
            fChance *= apActor->GetCombatStyle()->fMult;
    }
    return fChance;
}
}   // namespace f4m_14123e370

// @f4 0x14123e420
namespace f4m_14123e420 {
struct Actor;
struct BlockChanceShield;
struct BlockChanceCombatStyle;

extern "C"
{
    extern float DAT_14371d738;
    extern float DAT_14371d750;
    extern float DAT_14371d768;
    extern float DAT_14371d858;
    extern float DAT_145ac7a08;

    float FUN_14123b710(Actor* apActor);
    float FUN_14123ba30(float value, float minimum, float maximum);
    BlockChanceShield* FUN_140e00200(Actor* apActor, BlockChanceShield* shield);
    BlockChanceCombatStyle* FUN_140dfcb30(Actor* apActor);
}

struct CombatState
{
    char pad[0x64];
    struct AITimeStamp
    {
        float fTimeStamp;
    } fLastIncapacitatedTimeStamp;
};

struct CombatController
{
    char pad[0x48];
    CombatState* pCombatState;
};

struct Actor
{
    char pad[0x328];
    CombatController* pCombatController;
};

struct ShieldInstanceData
{
    void** vtable;
    long refCount;
};

struct ShieldInstanceRef
{
    ShieldInstanceData* pPtr;
};

struct BlockChanceShield
{
    void* pObject;
    ShieldInstanceRef spInstanceData;
};

struct CombatStyleMeleeData
{
    float fAttackIncapacitatedMult;
    float fPowerAttackIncapacitatedMult;
    float fPowerAttackBlockingMult;
    float fBashMult;
    float fBashRecoiledMult;
    float fBashAttackMult;
    float fBashPowerAttackMult;
    float fSpecialAttackMult;
    float fBlockWhenIncapacitatedMult;
};

struct BlockChanceCombatStyle
{
    char pad[0x50];
    CombatStyleMeleeData MeleeData;
};

struct CombatAIFormulas
{
    static float CalcBlockChance(Actor* apActor);
};

// src: PC_PDB_2019 0x14123e420
float CombatAIFormulas::CalcBlockChance(Actor* apActor)
{
    float defensiveMult = FUN_14123b710(apActor);
    float blockChance = FUN_14123ba30(defensiveMult, DAT_14371d738, DAT_14371d750);
    BlockChanceShield currentShield;
    BlockChanceShield* shield = FUN_140e00200(apActor, &currentShield);
    ShieldInstanceData* instanceData = currentShield.spInstanceData.pPtr;
    bool noShield = shield->pObject == nullptr;

    if (instanceData != nullptr && _InterlockedDecrement(&instanceData->refCount) == 0)
    {
        reinterpret_cast<void (__fastcall *)(ShieldInstanceData*, unsigned int)>(instanceData->vtable[0])(instanceData, 1);
    }

    if (noShield)
    {
        blockChance *= DAT_14371d768;
    }

    CombatController* combatController = apActor->pCombatController;
    if (combatController != nullptr)
    {
        CombatState::AITimeStamp lastIncapacitatedTimeStamp = combatController->pCombatState->fLastIncapacitatedTimeStamp;
        float timeSinceIncapacitated = DAT_145ac7a08 - lastIncapacitatedTimeStamp.fTimeStamp;
        if (timeSinceIncapacitated < DAT_14371d858)
        {
            return blockChance * FUN_140dfcb30(apActor)->MeleeData.fBlockWhenIncapacitatedMult;
        }
    }

    return blockChance;
}
}   // namespace f4m_14123e420

// @f4 0x14123e780
namespace f4m_14123e780 {
float LerpByFactor(float factor, float from, float to); // src: the import's mangled name

extern float DAT_145ac7a08; // the running game time, in seconds
extern float DAT_14371d870; // 0.0
extern float DAT_14371d888; // 1.0
extern float DAT_14371d858; // 1.0 (seconds)

// A time stamp (copied as a whole).
struct FUN_14123e780_Stamp
{
    float time;
};

struct FUN_14123e780_State
{
    uint8_t             unk00[0x64];
    FUN_14123e780_Stamp lastHit; // 0x64
};

struct FUN_14123e780_Link
{
    uint8_t              unk00[0x48];
    FUN_14123e780_State* state; // 0x48
};

struct FUN_14123e780_Settings
{
    uint8_t unk00[0x70];
    float   scale; // 0x70
};

// Reasoned: a factor from 0 to 1, scaled down for one second after the last hit.
struct FUN_14123e780_Actor
{
    float                   FUN_14123b710();
    FUN_14123e780_Settings* FUN_140dfcb30();
    float                   FUN_14123e780();

    uint8_t             unk000[0x328];
    FUN_14123e780_Link* link; // 0x328
};

float FUN_14123e780_Actor::FUN_14123e780()
{
    float factor = LerpByFactor(FUN_14123b710(), DAT_14371d870, DAT_14371d888);
    if (link)
    {
        FUN_14123e780_Stamp stamp = link->state->lastHit;
        if (DAT_145ac7a08 - stamp.time < DAT_14371d858)
            factor *= FUN_140dfcb30()->scale;
    }
    return factor;
}
}   // namespace f4m_14123e780

// @f4 0x14123eb60
namespace f4m_14123eb60 {
extern float DAT_14371d060;
extern float DAT_14371d078;

float FUN_140dac090(float minimum, float maximum, float weight);

float FUN_14123eb60(float minimum, float maximum)
{
    float zero = 0.0f;
    float value = FUN_140dac090(minimum, maximum, zero) - DAT_14371d060;
    if (value > DAT_14371d078)
        return DAT_14371d078;
    else if (value < zero)
        return zero;
    else
        return value;
}
}   // namespace f4m_14123eb60

// @f4 0x14123ed60
namespace f4m_14123ed60 {
class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
};

class IMovementState
{
public:
    virtual ~IMovementState();

    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
};

enum FLY_STATE
{
    FLY_STATE_NONE = 0,     // guess (Skyrim value names)
    FLY_STATE_PERCHED = 5   // guess
};

class ActorState : public IMovementState
{
public:
    virtual void UnknownVirtualF8();   // placeholder, unused here
    // Pure here; Actor's version tests fly state 3 (meaning of the slot unknown).
    virtual bool UnknownVirtual100() const = 0;

    // Bits 14-16 hold the fly state (see Actor::SetFlyState).
    FLY_STATE GetFlyState() const { return (FLY_STATE)((uiFlags01 >> 14) & 7); }
    // Name is a guess: flying and the slot-0x100 test is false.
    bool IsFlyingNotHovering() const { return IsFlying() && !UnknownVirtual100(); }
    bool IsFlying() const
    {
        FLY_STATE eState = GetFlyState();
        return eState != FLY_STATE_NONE && eState != FLY_STATE_PERCHED;
    }

    uint32_t uiFlags01;  // guess
    uint32_t uiFlags02;  // guess
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

class CombatUtilities
{
public:
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const TESObjectREFR* apOther);
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint);
};

class CombatAIFormulas
{
public:
    static void CalcEffectiveDistance(Actor* apActor, Actor* apTarget, float& arfEffectiveDistanceMin, float& arfEffectiveDistanceMax);
};

extern SettingT<GameSettingCollection> fCombatFlightEffectiveDistance;
extern SettingT<GameSettingCollection> fCombatEffectiveDistanceAnticipateTime;

template <class T> inline T Min(T a, T b) { return a < b ? a : b; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }

// src: PC_PDB_2019 0x14123ed60
void CombatAIFormulas::CalcEffectiveDistance(Actor* apActor, Actor* apTarget, float& arfEffectiveDistanceMin, float& arfEffectiveDistanceMax)
{
    arfEffectiveDistanceMin = 0.0f;
    arfEffectiveDistanceMax = 0.0f;

    if (apActor->IsFlyingNotHovering())
    {
        arfEffectiveDistanceMin = fCombatFlightEffectiveDistance.uValue.f;
        arfEffectiveDistanceMax = fCombatFlightEffectiveDistance.uValue.f;
    }
    else if (apTarget)
    {
        NiPoint3 actorAnticpatedLocation;
        NiPoint3 targetAnticipatedLocation;
        CombatUtilities::CalculateAnticipatedLocation(apActor, fCombatEffectiveDistanceAnticipateTime.uValue.f, actorAnticpatedLocation);
        CombatUtilities::CalculateAnticipatedLocation(apTarget, fCombatEffectiveDistanceAnticipateTime.uValue.f, targetAnticipatedLocation);

        float fCurrentDistSq = CombatUtilities::CalculateDistanceSquared(apActor, apTarget);
        float fToTargetFutureSq = CombatUtilities::CalculateDistanceSquared(apActor, targetAnticipatedLocation);
        float fDX = actorAnticpatedLocation.x - targetAnticipatedLocation.x;
        float fDY = actorAnticpatedLocation.y - targetAnticipatedLocation.y;
        float fDZ = actorAnticpatedLocation.z - targetAnticipatedLocation.z;
        float fBothFutureSq = fDX * fDX + fDY * fDY + fDZ * fDZ;

        float fMinSq = Min(fCurrentDistSq, Min(fToTargetFutureSq, fBothFutureSq));
        float fMaxSq = Max(fCurrentDistSq, Max(fToTargetFutureSq, fBothFutureSq));

        arfEffectiveDistanceMin = sqrtf(fMinSq);
        arfEffectiveDistanceMax = sqrtf(fMaxSq);
    }
}
}   // namespace f4m_14123ed60

// @f4 0x14123eee0
namespace f4m_14123eee0 {
extern float DAT_145ac7a08;

class AITimeStamp {
public:
  float fTime;
  float GetAge() const { return DAT_145ac7a08 - fTime; }
};
template <class T> class CombatBlackboardKey {
public:
  unsigned int uiKey;
};
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const;
};
class Actor;
class CombatState {
public:
  float GetUnreachableTargetDistance(Actor *apTarget) const;
};
class CombatInventory {
public:
  char inventoryState[0x1b4];
  float fMaximumRange;
};
class CombatController {
public:
  char controllerState[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  CombatBlackboard *pCombatBlackboard;
  bool IsTargetUnreachable() const { return pCombatState->GetUnreachableTargetDistance(0) > 0.0f; }
};
class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char actorState[0x328];
  CombatController *pCombatController;
};

class CombatRange {
public:
  float fMin;
  float fMax;
  void Set(float afMin, float afMax) {
    fMin = afMin;
    fMax = afMax;
  }
};

extern const CombatRange DAT_145a5cd90;
extern const CombatBlackboardKey<AITimeStamp> DAT_145ad8560;
extern float FUN_1410b83a0(Actor *apAttacker, TESObjectREFR *apTarget);

class CombatUtilities {
public:
  static bool IsActorUsingUnarmed(Actor *apActor);
  static float CalculateDistanceSquared(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2);
};

extern SettingT<GameSettingCollection> fCombatRangedDistance;
extern SettingT<GameSettingCollection> fCombatAcquireObjectMaximumDistance;
extern SettingT<GameSettingCollection> fCombatAcquireObjectRangedDistanceMin;
extern SettingT<GameSettingCollection> fCombatAcquireObjectRangedDistanceMax;
extern SettingT<GameSettingCollection> fCombatAcquireObjectCloseDistanceMin;
extern SettingT<GameSettingCollection> fCombatAcquireObjectCloseDistanceMax;
extern SettingT<GameSettingCollection> fCombatAcquireObjectUnarmedDistanceMin;
extern SettingT<GameSettingCollection> fCombatAcquireObjectUnarmedDistanceMax;
extern SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedDistanceMin;
extern SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedDistanceMax;
extern SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedTime;
extern SettingT<GameSettingCollection> fCombatAcquireObjectOptimalRangeOffset;

class CombatAIFormulas {
public:
  static void CalcAcquireObjectRanges(Actor *apActor, Actor *apTarget, CombatRange &arAcquireRange);
};

static inline bool IsUsingRangedWeapon(Actor *apActor) {
  float fRangedDistance = fCombatRangedDistance.uValue.f;
  return FUN_1410b83a0(apActor, 0) > fRangedDistance;
}
static inline bool IsRecentlyDisarmed(const Actor *apActor) {
  bool bDisarmed = false;
  if (apActor->pCombatController)
    bDisarmed = apActor->pCombatController->pCombatBlackboard->GetValue(DAT_145ad8560).GetAge() < fCombatAcquireObjectDisarmedTime.uValue.f;
  return bDisarmed;
}
static inline bool IsTargetUnreachable(const Actor *apActor) {
  bool bUnreachable = false;
  if (apActor->pCombatController)
    bUnreachable = apActor->pCombatController->IsTargetUnreachable();
  return bUnreachable;
}

// src: PC_PDB_2019 0x14123eee0
void CombatAIFormulas::CalcAcquireObjectRanges(Actor *apActor, Actor *apTarget, CombatRange &arAcquireRange) {
  arAcquireRange = DAT_145a5cd90;
  if (IsRecentlyDisarmed(apActor)) {
    arAcquireRange.Set(fCombatAcquireObjectDisarmedDistanceMin.uValue.f, fCombatAcquireObjectDisarmedDistanceMax.uValue.f);
  } else if (IsTargetUnreachable(apActor) || IsUsingRangedWeapon(apActor)) {
    arAcquireRange.Set(fCombatAcquireObjectRangedDistanceMin.uValue.f, fCombatAcquireObjectRangedDistanceMax.uValue.f);
  } else {
    bool bUnarmed = CombatUtilities::IsActorUsingUnarmed(apActor);
    arAcquireRange.Set(bUnarmed ? fCombatAcquireObjectUnarmedDistanceMin.uValue.f : fCombatAcquireObjectCloseDistanceMin.uValue.f,
                       bUnarmed ? fCombatAcquireObjectUnarmedDistanceMax.uValue.f : fCombatAcquireObjectCloseDistanceMax.uValue.f);
  }
  float fWeaponRange = 0.0f;
  if (apActor->pCombatController)
    fWeaponRange = apActor->pCombatController->pCombatInventory->fMaximumRange;
  fWeaponRange += fCombatAcquireObjectOptimalRangeOffset.uValue.f;
  float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(apActor, apTarget);
  if (fDistanceSquared > arAcquireRange.fMax * arAcquireRange.fMax && fDistanceSquared > fWeaponRange * fWeaponRange) {
    float fDistance = sqrtf(fDistanceSquared) - fWeaponRange;
    float fMaximum = fCombatAcquireObjectMaximumDistance.uValue.f;
    fDistance = fDistance < fMaximum ? fDistance : fMaximum;
    arAcquireRange.fMax = arAcquireRange.fMax > fDistance ? arAcquireRange.fMax : fDistance;
  }
}
}   // namespace f4m_14123eee0
