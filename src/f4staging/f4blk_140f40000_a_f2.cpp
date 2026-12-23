// src/f4staging/f4blk_140f40000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <emmintrin.h>
#include <stdint.h>
#include "Setting.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x140f4a0c0
namespace f4m_140f4a0c0 {
struct Sub {
    uint8_t pad00[0x45];
    bool flag45;
};

struct Self {
    uint8_t pad00[0x10];
    Sub* sub;    // +0x10
    uint8_t pad18[0x10];
    bool flag28; // +0x28
};

struct Arg {
    uint8_t pad00[0x24];
    uint32_t state24; // +0x24
    uint8_t pad28[0x10];
    float f38;        // +0x38
    float f3C;        // +0x3C
};

void FUN_140f4a0c0(Self* self, Arg* arg) {
    bool flag = self->flag28;
    bool enter = (!flag && arg->f38 != 0.0f && arg->f3C == 0.0f);
    bool exit = (flag && arg->f38 == 0.0f && arg->f3C >= 0.0f);
    if (enter || exit) {
        self->flag28 = (arg->f38 != 0.0f && arg->f3C == 0.0f);
        self->sub->flag45 = !self->sub->flag45;
    }
    arg->state24 = 2;
}
}   // namespace f4m_140f4a0c0

// @f4 0x140f4a200
namespace f4m_140f4a200 {
extern uint64_t DAT_145aa4388;
extern void FUN_140d72510(uint64_t);
extern uint32_t FUN_140db8460(uint64_t);
extern uint32_t FUN_140df76c0(uint64_t);
extern void FUN_140eb9000(uint64_t);

void FUN_140f4a200(uint64_t argument1,int64_t argument2)
{
  char value1;

  if ((*(float *)(argument2 + 0x38) == 0.0) || (*(float *)(argument2 + 0x3c) != 0.0)) {
    *(uint32_t *)(argument2 + 0x24) = 2;
    return;
  }
  FUN_140d72510((uint64_t)(DAT_145aa4388));
  value1 = FUN_140db8460((uint64_t)(DAT_145aa4388));
  if (value1 == '\0') {
    value1 = FUN_140df76c0((uint64_t)(DAT_145aa4388));
    if (value1 != '\0') goto finish;
  }
  FUN_140eb9000((uint64_t)(DAT_145aa4388));
finish:
  *(uint32_t *)(argument2 + 0x24) = 2;
  return;
}
}   // namespace f4m_140f4a200

// @f4 0x140f4a270
namespace f4m_140f4a270 {
extern float DAT_14379a858;
extern float DAT_14379a870;
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void* DAT_1458d0780;
extern void* DAT_1458d0898;
extern void* DAT_145aa4388;

struct BSFixedString;

struct ButtonEvent
{
    unsigned char pad00[0x24];
    unsigned int eHandled;
    unsigned char pad28[0x10];
    float fValue;
    float fHeldDownSecs;
};

struct InputLayer
{
    unsigned int layerId;
};

struct PlayerData
{
    unsigned char pad00[0x46];
    bool bTogglePOV;
    bool bVanityModeEnabled;
};

// Embedded state object whose virtual table is consulted for the sit/sleep state.
struct ActorState
{
    virtual void unknown00();
    virtual void unknown01();
    virtual void unknown02();
    virtual void unknown03();
    virtual void unknown04();
    virtual void unknown05();
    virtual void unknown06();
    virtual void unknown07();
    virtual void unknown08();
    virtual void unknown09();
    virtual void unknown0a();
    virtual void unknown0b();
    virtual void unknown0c();
    virtual void unknown0d();
    virtual void unknown0e();
    virtual void unknown0f();
    virtual void unknown10();
    virtual void unknown11();
    virtual void unknown12();
    virtual void unknown13();
    virtual void unknown14();
    virtual void unknown15();
    virtual void unknown16();
    virtual void unknown17();
    virtual void unknown18();
    virtual void unknown19();
    virtual void unknown1a();
    virtual void unknown1b();
    virtual void unknown1c();
    virtual void unknown1d();
    virtual void unknown1e();
    virtual void unknown1f();
    virtual void unknown20();
    virtual void unknown21();
    virtual void unknown22();
    virtual void unknown23();
    virtual int GetSitSleepState();
};

struct PlayerCharacter
{
    unsigned char pad00[0x128];
    ActorState actorState;
    unsigned char pad34[4];
    unsigned int gunState;
};

struct TogglePOVHandler
{
    unsigned char pad00[0x10];
    PlayerData* rData;
    unsigned char pad18[0x10];
    InputLayer* spInputLayer;
    bool bPressRegistered;
    bool NearbyWorkshop;
};

extern void* FUN_1401ee670(unsigned char* status);
extern void* FUN_1401ee6f0(unsigned char* status);
extern float FUN_140db8820(void* actor);
extern bool FUN_140e05100(void* actor, int state);
extern void FUN_140ea38b0(void* player, bool first, bool second);
extern void FUN_1412b9d30();
extern void FUN_141b0f2e0(void* manager, void* block, bool immediate);
extern void FUN_141b0f450(unsigned char* buffer, unsigned* fence);
extern void FUN_141b20a70(void* manager, InputLayer** layer, const char* name);
extern bool FUN_141b20ce0(void* manager, unsigned event);
extern void FUN_141b21ea0(void* manager, unsigned layer, unsigned event, bool enable, int sender);
extern int FUN_141b22460(InputLayer* layer);
extern bool FUN_142042160(void* ui, const BSFixedString* name);
extern BSFixedString* FUN_14204c1b0();
extern BSFixedString* FUN_14204ca50();

void FUN_140f4a270(TogglePOVHandler* self, ButtonEvent* apEvent)
{
    if (apEvent->fValue != 0.0f && apEvent->fHeldDownSecs == 0.0f)
    {
        self->bPressRegistered = true;
        if (FUN_141b20ce0(DAT_1458d0780, 0x100u))
        {
            unsigned char status;
            void* nearby = FUN_1401ee670(&status);
            self->NearbyWorkshop = nearby != nullptr && status == 0;
        }
        unsigned int gunState = (((PlayerCharacter*)DAT_145aa4388)->gunState >> 14) & 0xF;
        if (((gunState - 6) & ~2u) == 0)
        {
            void* ui = DAT_1458d0898;
            if (FUN_142042160(ui, FUN_14204c1b0()))
                FUN_140e05100(DAT_145aa4388, 0);
        }
    }

    self->rData->bTogglePOV =
        self->bPressRegistered
        && apEvent->fValue != 0.0f
        && DAT_14379a858 <= apEvent->fHeldDownSecs
        && FUN_140db8820(DAT_145aa4388) == 0.0f;

    void* workshopUi = DAT_1458d0898;
    self->rData->bVanityModeEnabled =
        !FUN_142042160(workshopUi, FUN_14204ca50())
        && (!self->NearbyWorkshop
            || ((apEvent->fValue == 0.0f || DAT_14379a870 > apEvent->fHeldDownSecs)
                && apEvent->fValue == 0.0f
                && DAT_14379a858 <= apEvent->fHeldDownSecs));

    bool userEventEnabled = FUN_141b20ce0(DAT_1458d0780, 1u);
    if (self->bPressRegistered && userEventEnabled && self->NearbyWorkshop
        && apEvent->fValue != 0.0f && DAT_14379a870 <= apEvent->fHeldDownSecs)
    {
        if (((PlayerCharacter*)DAT_145aa4388)->actorState.GetSitSleepState() == 0)
        {
            FUN_1412b9d30();
            FUN_140ea38b0(DAT_145aa4388, false, false);
            unsigned char status;
            if (FUN_1401ee6f0(&status) != nullptr && status == 0)
                self->rData->bTogglePOV = false;
            self->NearbyWorkshop = false;
        }
    }

    bool wantLayer = self->rData->bTogglePOV;
    if (wantLayer && self->spInputLayer == nullptr)
    {
        FUN_141b20a70(DAT_1458d0780, &self->spInputLayer, "Toggle POV Input Layer");
        FUN_141b21ea0(DAT_1458d0780, self->spInputLayer->layerId, 0x100u, false, 2);
    }
    else if (!self->rData->bTogglePOV && self->spInputLayer != nullptr)
    {
        InputLayer* layer = self->spInputLayer;
        self->spInputLayer = nullptr;
        if (FUN_141b22460(layer) == 0)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, layer, false);
        }
    }

    if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
        self->bPressRegistered = false;
    apEvent->eHandled = 1;
}
}   // namespace f4m_140f4a270

// @f4 0x140f4a510
namespace f4m_140f4a510 {
__m128 FUN_140f4a510(uint64_t arg1, uint64_t arg2)
{
    const float value31 = *reinterpret_cast<const float*>(arg2 + 0x38);
    if (!(_mm_cvtss_f32(_mm_setzero_ps()) != value31)) {
        const float value91 = *reinterpret_cast<const float*>(arg2 + 0x3c);
        if (!(_mm_cvtss_f32(_mm_setzero_ps()) > value91)) {
            const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
            const uint8_t value191 = *reinterpret_cast<const uint8_t*>(value151 + 0x45);
            *reinterpret_cast<uint8_t*>(value151 + 0x45) = static_cast<uint8_t>(value191 == 0);
        }
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x24) = 2;
    return _mm_setzero_ps();
}
}   // namespace f4m_140f4a510

// @f4 0x140f4a540
namespace f4m_140f4a540 {
class TESObjectWEAP;
struct AttackBlockHandler;

// src: PC_PDB_2019
class BSFixedString {
public:
    __declspec(nothrow) BSFixedString(const char* text);
    __declspec(nothrow) BSFixedString(const BSFixedString& other);
    __declspec(nothrow) ~BSFixedString();

private:
    const char* data;
};

// src: PC_PDB_2019 for the event types and button fields; reasoned names for the predicates.
class IDEvent {
    std::aligned_storage<56, 8>::type eventData;
};

class ButtonEvent : public IDEvent {
public:
    bool IsDown() const { return IsPressed() && 0.0f == fHeldDownSecs; }
    bool IsUp() const { return 0.0f == fValue && !(fHeldDownSecs < 0.0f); }
    bool IsPressed() const { return 0.0f != fValue; }

    float fValue;
    float fHeldDownSecs;
};

// src: RTTI for TBO_InstanceData; reasoned intrusive reference layout.
class TBO_InstanceData {
public:
    struct VirtualFunctions {
        void* (*Delete)(TBO_InstanceData* instance, unsigned int flags);
    };

    void Release()
    {
        if (_InterlockedExchangeAdd(&refCount, -1) - 1 == 0) {
            virtualFunctions->Delete(this, 1);
        }
    }

private:
    const VirtualFunctions* virtualFunctions;
    long refCount;
};

// src: PC_PDB_2019 for the type names; reasoned names for the object instance fields.
template <class T>
class BGSObjectInstanceT {
public:
    ~BGSObjectInstanceT()
    {
        if (instanceData) {
            instanceData->Release();
        }
    }

    T* object;
    TBO_InstanceData* instanceData;
};

class BGSEquipIndex {
public:
    unsigned int index;
};

class TESObjectWEAP {
public:
    enum WEAPON_TYPE : unsigned char { kGun = 9 };

    std::aligned_storage<0x2cf, 1>::type weaponData;
    WEAPON_TYPE weaponType;
};

// src: PC_PDB_2019 for the type and function names; reasoned names for the state flags.
enum GUN_STATE {
    kGunReady = 0,
    kIronSights = 6,
    kIronSightsTransition = 8
};

namespace MagicSystem {
enum CastingSource { kLeftHand };
}

class IAnimationGraphManagerHolder {
    void* vtable;
};

bool FUN_14081d3f0(IAnimationGraphManagerHolder* holder, const BSFixedString& variable, int value);
extern BSFixedString DAT_1458d5228;
extern BGSEquipIndex DAT_1458e2998;

enum WEAPON_STATE { kWeaponDrawn = 3 };

class Actor;

struct ActorVirtualFunctions {
    std::aligned_storage<0x648, 8>::type inheritedFunctions;
    bool (*SetWeaponMagicDrawn)(Actor* actor, bool drawn);
};

class Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex index) const;
    bool HasCastableSpell(MagicSystem::CastingSource source) const;
    bool ChangeGunState(GUN_STATE state);
    bool IsMeleeAttacking() const;

    const ActorVirtualFunctions* virtualFunctions;
    std::aligned_storage<0x40, 8>::type referenceData;
    IAnimationGraphManagerHolder animationGraph;
    std::aligned_storage<0xe4, 4>::type actorData;
    unsigned int actorStateFlags;

    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>((actorStateFlags >> 1) & 7); }
    bool IsBlocking() const { return ((actorStateFlags >> 4) & 1) != 0; }
    GUN_STATE GetGunState() const { return static_cast<GUN_STATE>((actorStateFlags >> 14) & 15); }
};

class PlayerCharacter : public Actor {
public:
    bool CanEnterIronSights();
};

extern PlayerCharacter* DAT_145aa4388;

// src: PC_PDB_2019 for the types and methods; reasoned names for the event payload and action values.
class TutorialEvent {
public:
    TutorialEvent(const BSFixedString& eventName, void* argument) : name(eventName), context(argument) {}

    BSFixedString name;
    void* context;
};

template <class Event>
class BSTEventSource {
public:
    __declspec(nothrow) void Notify(const Event& event);
};

class UI {
public:
    std::aligned_storage<0x120, 8>::type uiData;
    BSTEventSource<TutorialEvent> tutorialEvents;
};

enum DEFAULT_OBJECT { kLeftReleaseAction = 0x23 };

namespace ActionInput {
enum ACTIONPRIORITY { kReleasePriority = 2 };
}

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT action, ActionInput::ACTIONPRIORITY priority);
};

extern UI* DAT_1458d0898;
extern PlayerControls* DAT_1459da218;

// src: Reasoned capture types and order for the pressed-input handler.
class PlayerControlsActionHandler {
public:
    bool& gunWeapon;
    AttackBlockHandler* handler;

    void operator()();
};

// src: PC_PDB_2019 for the attack handler, state fields and original local names.
class HeldStateHandler {
    std::aligned_storage<0x28, 8>::type handlerData;
};

struct AttackBlockHandler : HeldStateHandler {
protected:
    enum POWER_ATTACK_STATE { kPowerAttackInactive, kPowerAttackPending };

    uint64_t uiDualAttackStartTime;
    BSFixedString strDebounceEvent;
    POWER_ATTACK_STATE eCheckForPowerAttack;
    unsigned int uiNumPowerAttacks;
    SettingT<INISettingCollection>* pInitialDelay;
    SettingT<INISettingCollection>* pSubsequentDelay;
    float fAttackTimer;
    uint64_t uiRightAttackTimestamp;
    float fRightAttackHeldSeconds;
    float fRightAttackLastHeldSeconds;
    float fRightAttackLatchEngage;
    float fRightAttackLatchRelease;
    bool bDebounce;
    bool bCastAttemptMade;
    bool bLeftAttackButtonHeld;
    bool bRightAttackButtonHeld;
    bool bRightAttackQueued;
    bool bRightAttackPrevFrame;
    bool bSetAttackTimer;
    bool bCheckPostMeleeActions;
    bool bCheckPostThrowActions;

    void HandleLeftAttackEvent(const ButtonEvent& arEvent);
    void HandleMagicEvent(const ButtonEvent& arEvent, MagicSystem::CastingSource source);
    void HandlePowerAttacks(float heldSeconds);

public:
    bool IsPlayerThrowingWeapon();
};

// src: PC_PDB_2019 0x140f4a540
void AttackBlockHandler::HandleLeftAttackEvent(const ButtonEvent& arEvent)
{
    TESObjectWEAP* weapon;
    {
        BGSObjectInstanceT<TESObjectWEAP> currentWeapon = DAT_145aa4388->GetCurrentWeapon(DAT_1458e2998);
        weapon = currentWeapon.object;
    }
    bool bgunWeapon = weapon && weapon->weaponType == TESObjectWEAP::kGun;
    PlayerControlsActionHandler handlePressedInput = {bgunWeapon, this};

    if (bgunWeapon && arEvent.IsDown() && DAT_145aa4388->CanEnterIronSights()) {
        FUN_14081d3f0(&DAT_145aa4388->animationGraph, DAT_1458d5228, 1);
    } else if (arEvent.IsUp()) {
        FUN_14081d3f0(&DAT_145aa4388->animationGraph, DAT_1458d5228, 0);
    }

    if (DAT_145aa4388->GetWeaponState() < kWeaponDrawn && arEvent.IsDown()) {
        DAT_145aa4388->virtualFunctions->SetWeaponMagicDrawn(DAT_145aa4388, true);
        return;
    }

    if (DAT_145aa4388->HasCastableSpell(MagicSystem::kLeftHand) && !DAT_145aa4388->IsBlocking()) {
        HandleMagicEvent(arEvent, MagicSystem::kLeftHand);
        return;
    }

    if (arEvent.fValue != 0.0f && 0.0f == arEvent.fHeldDownSecs) {
        handlePressedInput();
        return;
    }

    if (eCheckForPowerAttack == kPowerAttackPending && (arEvent.fValue != 0.0f)) {
        const float heldSeconds = arEvent.fHeldDownSecs;
        if (heldSeconds >= 0.0f) {
            HandlePowerAttacks(heldSeconds);
            return;
        }
    }

    if (arEvent.fValue == 0.0f && !(arEvent.fHeldDownSecs < 0.0f)) {
        const GUN_STATE gunState = DAT_145aa4388->GetGunState();
        // The transition differs from the aiming state by one bit after normalization.
        const int sightState = gunState - kIronSights;
        const int transitionBit = kIronSightsTransition - kIronSights;
        if ((sightState & ~transitionBit) == 0) {
            if (DAT_145aa4388->ChangeGunState(kGunReady)) {
                DAT_1458d0898->tutorialEvents.Notify(TutorialEvent(BSFixedString("IronSightsExited"), nullptr));
            }
        } else {
            DAT_1459da218->DoAction(kLeftReleaseAction, ActionInput::kReleasePriority);
        }
        if (eCheckForPowerAttack == kPowerAttackPending) {
            eCheckForPowerAttack = kPowerAttackInactive;
            uiNumPowerAttacks = 0;
        }
    } else if ((arEvent.fValue != 0.0f) && !(arEvent.fHeldDownSecs < 0.0f) &&
               ((bCheckPostMeleeActions && !DAT_145aa4388->IsMeleeAttacking()) ||
                (bCheckPostThrowActions && !IsPlayerThrowingWeapon()))) {
        handlePressedInput();
    }
}
}   // namespace f4m_140f4a540

// @f4 0x140f4a7b0
namespace f4m_140f4a7b0 {
struct Arg1;
struct Object;
struct Type_145aa4388;
struct Local10;
struct Result1;
struct Type5_28;

struct Arg1
{
	char pad00[0x24];
	unsigned int u24;
	char pad28[0x10];
	float f38;
	float f3c;
};

struct Object
{
	char pad00[0x28];
	Type5_28* p28;
	char pad30[0x4];
	unsigned char u34;
};

struct Type_145aa4388
{
	char pad00[0xa5c];
	unsigned int ua5c;
};

struct Local10
{
	char pad00[0x8];
};

struct Result1
{
	unsigned int u0;
};

struct Type5_28
{
	unsigned int u0;
};

extern unsigned __int64 DAT_1459da218;
extern unsigned __int64 DAT_1458e2b30;
extern Type_145aa4388* DAT_145aa4388;
extern unsigned __int64 DAT_1458d0780;
extern unsigned int DAT_1438cce04;
extern char DAT_142d49c08[];
void FUN_140f42fe0(unsigned __int64, unsigned int, unsigned int);
Result1* FUN_1409dddf0(unsigned __int64, void*);
void FUN_141b20a70(unsigned __int64, void*, void*);
void FUN_141b21ea0(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int);
void FUN_140f4c230(Object*);

void FUN_140f4a7b0(Object* apThis, Arg1* apArg1)
{
	Local10 kLocal10;
	if (0.0f != apArg1->f38)
	{
	if (0.0f == apArg1->f3c)
	{
	FUN_140f42fe0(DAT_1459da218, 0x176, 2);
	apThis->u34 = 1;
	Type_145aa4388* v0 = (Type_145aa4388*)DAT_145aa4388;
	Result1* r1 = FUN_1409dddf0(DAT_1458e2b30, &kLocal10);
	v0->ua5c = r1->u0;
	apArg1->u24 = 2;
	if (!apThis->p28)
	{
	FUN_141b20a70(DAT_1458d0780, &apThis->p28, DAT_142d49c08);
	Type5_28* v1 = (Type5_28*)apThis->p28;
	if (v1)
	{
	FUN_141b21ea0(DAT_1458d0780, v1->u0, 0x100, 0, 2);
	}
	}
	}
	}
	if (0.0f == apArg1->f38)
	{
	if (0.0f <= apArg1->f3c)
	{
	FUN_140f42fe0(DAT_1459da218, 0x177, 2);
	apThis->u34 = 0;
	DAT_145aa4388->ua5c = DAT_1438cce04;
	apArg1->u24 = 2;
	FUN_140f4c230(apThis);
	}
	}
}
}   // namespace f4m_140f4a7b0

// @f4 0x140f4a8d0
namespace f4m_140f4a8d0 {
namespace MagicSystem {
enum CastingSource { LEFT_HAND, RIGHT_HAND, OTHER, INSTANT };
}

class MagicItem {
public:
  virtual void MagicItemVirtual0();
  virtual void MagicItemVirtual1();
  virtual void MagicItemVirtual2();
  virtual void MagicItemVirtual3();
  virtual void MagicItemVirtual4();
  virtual void MagicItemVirtual5();
  virtual void MagicItemVirtual6();
  virtual void MagicItemVirtual7();
  virtual void MagicItemVirtual8();
  virtual void MagicItemVirtual9();
  virtual void MagicItemVirtual10();
  virtual void MagicItemVirtual11();
  virtual void MagicItemVirtual12();
  virtual void MagicItemVirtual13();
  virtual void MagicItemVirtual14();
  virtual void MagicItemVirtual15();
  virtual void MagicItemVirtual16();
  virtual void MagicItemVirtual17();
  virtual void MagicItemVirtual18();
  virtual void MagicItemVirtual19();
  virtual void MagicItemVirtual20();
  virtual void MagicItemVirtual21();
  virtual void MagicItemVirtual22();
  virtual void MagicItemVirtual23();
  virtual void MagicItemVirtual24();
  virtual void MagicItemVirtual25();
  virtual void MagicItemVirtual26();
  virtual void MagicItemVirtual27();
  virtual void MagicItemVirtual28();
  virtual void MagicItemVirtual29();
  virtual void MagicItemVirtual30();
  virtual void MagicItemVirtual31();
  virtual void MagicItemVirtual32();
  virtual void MagicItemVirtual33();
  virtual void MagicItemVirtual34();
  virtual void MagicItemVirtual35();
  virtual void MagicItemVirtual36();
  virtual void MagicItemVirtual37();
  virtual void MagicItemVirtual38();
  virtual void MagicItemVirtual39();
  virtual void MagicItemVirtual40();
  virtual void MagicItemVirtual41();
  virtual void MagicItemVirtual42();
  virtual void MagicItemVirtual43();
  virtual void MagicItemVirtual44();
  virtual void MagicItemVirtual45();
  virtual void MagicItemVirtual46();
  virtual void MagicItemVirtual47();
  virtual void MagicItemVirtual48();
  virtual void MagicItemVirtual49();
  virtual void MagicItemVirtual50();
  virtual void MagicItemVirtual51();
  virtual void MagicItemVirtual52();
  virtual void MagicItemVirtual53();
  virtual void MagicItemVirtual54();
  virtual void MagicItemVirtual55();
  virtual void MagicItemVirtual56();
  virtual void MagicItemVirtual57();
  virtual void MagicItemVirtual58();
  virtual void MagicItemVirtual59();
  virtual void MagicItemVirtual60();
  virtual void MagicItemVirtual61();
  virtual void MagicItemVirtual62();
  virtual void MagicItemVirtual63();
  virtual void MagicItemVirtual64();
  virtual void MagicItemVirtual65();
  virtual void MagicItemVirtual66();
  virtual void MagicItemVirtual67();
  virtual void MagicItemVirtual68();
  virtual void MagicItemVirtual69();
  virtual void MagicItemVirtual70();
  virtual void MagicItemVirtual71();
  virtual void MagicItemVirtual72();
  virtual void MagicItemVirtual73();
  virtual void MagicItemVirtual74();
  virtual void MagicItemVirtual75();
  virtual void MagicItemVirtual76();
  virtual void MagicItemVirtual77();
  virtual void MagicItemVirtual78();
  virtual void MagicItemVirtual79();
  virtual void MagicItemVirtual80();
  virtual void MagicItemVirtual81();
  virtual void MagicItemVirtual82();
  virtual void MagicItemVirtual83();
  virtual void MagicItemVirtual84();
  virtual void MagicItemVirtual85();
  virtual void MagicItemVirtual86();
  virtual void MagicItemVirtual87();
  virtual void MagicItemVirtual88();
  virtual void MagicItemVirtual89();
  virtual void MagicItemVirtual90();
  virtual void MagicItemVirtual91();
  virtual void MagicItemVirtual92();
  virtual void MagicItemVirtual93();
  virtual void MagicItemVirtual94();
  virtual void MagicItemVirtual95();
  virtual void MagicItemVirtual96();
  virtual void MagicItemVirtual97();
  virtual void MagicItemVirtual98();
  virtual void MagicItemVirtual99();
  virtual void MagicItemVirtual100();
  virtual void MagicItemVirtual101();
  virtual void MagicItemVirtual102();
  virtual void MagicItemVirtual103();
  virtual void MagicItemVirtual104();
  virtual int GetCastingType() const;
  virtual void MagicItemVirtual106();
  virtual void MagicItemVirtual107();
  virtual void MagicItemVirtual108();
  virtual float GetChargeTime() const;
  virtual void MagicItemVirtual110();
  virtual void MagicItemVirtual111();
  virtual void MagicItemVirtual112();
  virtual void MagicItemVirtual113();
  virtual void MagicItemVirtual114();
  virtual void MagicItemVirtual115();
  virtual void MagicItemVirtual116();
  virtual void MagicItemVirtual117();
  virtual void MagicItemVirtual118();
  virtual void MagicItemVirtual119();
  virtual void MagicItemVirtual120();
  virtual void MagicItemVirtual121();
  virtual void MagicItemVirtual122();
  virtual bool IsTwoHanded() const;
};

class MagicCaster {
public:
  enum State {
    kNone,
    kUnk1,
    kUnk2,
    kUnk3,
    kUnk4,
    kUnk5,
    kUnk6
  };
  virtual ~MagicCaster();
  char pad08[0x20];
  MagicItem *currentSpell;
  State state;
};
class ActorMagicCaster : public MagicCaster {};
class TESObjectREFR;

class Actor {
public:
  virtual void ActorVirtual0();
  virtual void ActorVirtual1();
  virtual void ActorVirtual2();
  virtual void ActorVirtual3();
  virtual void ActorVirtual4();
  virtual void ActorVirtual5();
  virtual void ActorVirtual6();
  virtual void ActorVirtual7();
  virtual void ActorVirtual8();
  virtual void ActorVirtual9();
  virtual void ActorVirtual10();
  virtual void ActorVirtual11();
  virtual void ActorVirtual12();
  virtual void ActorVirtual13();
  virtual void ActorVirtual14();
  virtual void ActorVirtual15();
  virtual void ActorVirtual16();
  virtual void ActorVirtual17();
  virtual void ActorVirtual18();
  virtual void ActorVirtual19();
  virtual void ActorVirtual20();
  virtual void ActorVirtual21();
  virtual void ActorVirtual22();
  virtual void ActorVirtual23();
  virtual void ActorVirtual24();
  virtual void ActorVirtual25();
  virtual void ActorVirtual26();
  virtual void ActorVirtual27();
  virtual void ActorVirtual28();
  virtual void ActorVirtual29();
  virtual void ActorVirtual30();
  virtual void ActorVirtual31();
  virtual void ActorVirtual32();
  virtual void ActorVirtual33();
  virtual void ActorVirtual34();
  virtual void ActorVirtual35();
  virtual void ActorVirtual36();
  virtual void ActorVirtual37();
  virtual void ActorVirtual38();
  virtual void ActorVirtual39();
  virtual void ActorVirtual40();
  virtual void ActorVirtual41();
  virtual void ActorVirtual42();
  virtual void ActorVirtual43();
  virtual void ActorVirtual44();
  virtual void ActorVirtual45();
  virtual void ActorVirtual46();
  virtual void ActorVirtual47();
  virtual void ActorVirtual48();
  virtual void ActorVirtual49();
  virtual void ActorVirtual50();
  virtual void ActorVirtual51();
  virtual void ActorVirtual52();
  virtual void ActorVirtual53();
  virtual void ActorVirtual54();
  virtual void ActorVirtual55();
  virtual void ActorVirtual56();
  virtual void ActorVirtual57();
  virtual void ActorVirtual58();
  virtual void ActorVirtual59();
  virtual void ActorVirtual60();
  virtual void ActorVirtual61();
  virtual void ActorVirtual62();
  virtual void ActorVirtual63();
  virtual void ActorVirtual64();
  virtual void ActorVirtual65();
  virtual void ActorVirtual66();
  virtual void ActorVirtual67();
  virtual void ActorVirtual68();
  virtual void ActorVirtual69();
  virtual void ActorVirtual70();
  virtual void ActorVirtual71();
  virtual void ActorVirtual72();
  virtual void ActorVirtual73();
  virtual void ActorVirtual74();
  virtual void ActorVirtual75();
  virtual void ActorVirtual76();
  virtual void ActorVirtual77();
  virtual void ActorVirtual78();
  virtual void ActorVirtual79();
  virtual void ActorVirtual80();
  virtual void ActorVirtual81();
  virtual void ActorVirtual82();
  virtual void ActorVirtual83();
  virtual void ActorVirtual84();
  virtual void ActorVirtual85();
  virtual void ActorVirtual86();
  virtual void ActorVirtual87();
  virtual void ActorVirtual88();
  virtual void ActorVirtual89();
  virtual void ActorVirtual90();
  virtual void ActorVirtual91();
  virtual void ActorVirtual92();
  virtual void ActorVirtual93();
  virtual void ActorVirtual94();
  virtual void ActorVirtual95();
  virtual void ActorVirtual96();
  virtual void ActorVirtual97();
  virtual void ActorVirtual98();
  virtual void ActorVirtual99();
  virtual void ActorVirtual100();
  virtual void ActorVirtual101();
  virtual void ActorVirtual102();
  virtual void ActorVirtual103();
  virtual void ActorVirtual104();
  virtual void ActorVirtual105();
  virtual void ActorVirtual106();
  virtual void ActorVirtual107();
  virtual void ActorVirtual108();
  virtual void ActorVirtual109();
  virtual void ActorVirtual110();
  virtual void ActorVirtual111();
  virtual void ActorVirtual112();
  virtual void ActorVirtual113();
  virtual void ActorVirtual114();
  virtual void ActorVirtual115();
  virtual void ActorVirtual116();
  virtual void ActorVirtual117();
  virtual void ActorVirtual118();
  virtual void ActorVirtual119();
  virtual void ActorVirtual120();
  virtual void ActorVirtual121();
  virtual void ActorVirtual122();
  virtual void ActorVirtual123();
  virtual ActorMagicCaster *GetMagicCaster(MagicSystem::CastingSource aeSource);
  char pad08[0x3e0];
  MagicItem *selectedSpell[4];
};
class PlayerCharacter : public Actor {};
class VATS;

class ButtonEvent {
public:
  virtual ~ButtonEvent();
  char pad08[0x30];
  float value;
  float heldDownSecs;
  bool QJustPressed() const { return value != 0.0f && heldDownSecs == 0.0f; }
  bool QReleased() const { return value == 0.0f && heldDownSecs >= 0.0f; }
  bool QHeldDown(float afSeconds) const {
    return value != 0.0f && heldDownSecs >= afSeconds;
  }
};

namespace SpellAttack {
struct Event {
  MagicItem *spell;
};
}
template <class T> class BSTEventSource;

extern bool FUN_140e13a10(Actor const *self) throw();
extern void FUN_140c63910(MagicCaster *self, bool abRefund) throw();
extern void FUN_140c66c10(MagicCaster *self) throw();
extern void FUN_140fe15b0(VATS *self, ActorMagicCaster &arCaster) throw();
extern void FUN_140eb3400(PlayerCharacter *self, int aeAction,
                          TESObjectREFR *apActObject) throw();
extern BSTEventSource<SpellAttack::Event> &FUN_140f45d10() throw();
extern void FUN_140f4b4f0(BSTEventSource<SpellAttack::Event> *self,
                          SpellAttack::Event const &arEvent) throw();

extern PlayerCharacter *DAT_145aa4388;
extern VATS *DAT_1458e2a30;

class HeldStateHandler {
public:
  virtual ~HeldStateHandler();
  char pad08[0x20];
};

class AttackBlockHandler : public HeldStateHandler {
public:
  unsigned __int64 uiDualAttackStartTime;
  const char *strDebounceEvent;
  int eCheckForPowerAttack;
  unsigned uiNumPowerAttacks;
  void *pInitialDelay;
  void *pSubsequentDelay;
  float fAttackTimer;
  unsigned __int64 uiRightAttackTimestamp;
  float fRightAttackHeldSeconds;
  float fRightAttackLastHeldSeconds;
  float fRightAttackLatchEngage;
  float fRightAttackLatchRelease;
  bool bDebounce;
  bool bCastAttemptMade;
  bool bLeftAttackButtonHeld;
  bool bRightAttackButtonHeld;
  bool bRightAttackQueued;
  bool bRightAttackPrevFrame;
  bool bSetAttackTimer;
  bool bCheckPostMeleeActions;
  bool bCheckPostThrowActions;

protected:
  void CastSpell(ActorMagicCaster *apCaster, bool abDual) throw();
  void HandleMagicEvent(const ButtonEvent &arEvent,
                        MagicSystem::CastingSource aeHand);
};

// src: PC_PDB_2019 0x140f4a8d0
void AttackBlockHandler::HandleMagicEvent(const ButtonEvent &arEvent,
                                          MagicSystem::CastingSource aeHand) {
  if (FUN_140e13a10(DAT_145aa4388) ||
      DAT_145aa4388->selectedSpell[aeHand]->IsTwoHanded())
    aeHand = MagicSystem::LEFT_HAND;
  ActorMagicCaster *caster = DAT_145aa4388->GetMagicCaster(aeHand);
  if (arEvent.QReleased())
    bCastAttemptMade = false;
  if (caster) {
    if (caster->currentSpell) {
      switch (caster->state) {
      case MagicCaster::kUnk1:
      case MagicCaster::kUnk2:
        if (arEvent.QReleased())
          FUN_140c63910(caster, true);
        break;
      case MagicCaster::kUnk3:
        if (arEvent.QReleased()) {
          FUN_140c66c10(caster);
          FUN_140fe15b0(DAT_1458e2a30, *caster);
        }
        break;
      case MagicCaster::kUnk4:
        if (arEvent.QJustPressed()) {
          FUN_140c63910(caster, true);
          break;
        }
      case MagicCaster::kUnk5: {
        FUN_140eb3400(DAT_145aa4388, 2, 0);
        SpellAttack::Event event = {caster->currentSpell};
        FUN_140f4b4f0(&FUN_140f45d10(), event);
      }
      case MagicCaster::kUnk6:
        if (arEvent.QReleased() && caster->currentSpell->GetCastingType() == 2 &&
            caster->currentSpell->GetChargeTime() <= 0.0f)
          FUN_140c63910(caster, false);
        break;
      }
    } else if (!FUN_140e13a10(DAT_145aa4388)) {
      if (arEvent.QJustPressed() ||
          (!bCastAttemptMade && arEvent.QHeldDown(1.5f)))
        CastSpell(caster, false);
    }
  }
}
}   // namespace f4m_140f4a8d0
