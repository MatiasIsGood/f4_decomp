// src/f4staging/f4blk_140880000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <float.h>
#include "Actor.h"

// @f4 0x1408874f0
namespace f4m_1408874f0 {
class Actor;
class CombatProjectileAimController;
class TESObjectWEAP;
extern float DAT_145ac7a08;

// src: reasoned layouts for the members accessed by the grenade behavior.
class AITimeStamp {
public:
    float GetElapsedTime() const { return DAT_145ac7a08 - fTime; }

private:
    float fTime;
};

template <class T>
class CombatBlackboardKey;

class CombatBlackboard {
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& key) const; // src: PC_PDB_2019 0x14088a390
};

class CombatState {
public:
    float GetUnreachableTargetDistance(Actor* target) const; // src: PC_PDB_2019 0x14108e920
};

class CombatGroup {
public:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    CombatBlackboard* blackboard;
};

class CombatController {
public:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    CombatGroup* group;
    CombatState* state;
};

class CombatBehaviorController {
public:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    CombatController* combatController;
};

class CombatBehaviorThread {
public:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    CombatBehaviorController* behaviorController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
extern CombatBlackboardKey<AITimeStamp> DAT_145a5c920;

// src: PC_PDB_2019 game setting symbols
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowDelay;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowGroupDelay;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowUnreachableDelay;

template <class T>
class NiPointer {
    T* ptr;
};

template <class T>
class BGSObjectInstanceT {
    T* object;
    void* instanceData;
};

struct BGSEquipIndex {
    uint32_t index;
};

template <class T>
class CombatBehaviorContext {};

class CombatSuppressiveFireRequest;

template <class Context, class Event>
class CombatBehaviorEventSink {};

// src: PC_PDB_2019 0x1408874f0
class CombatBehaviorContextGrenade
    : public CombatBehaviorContext<CombatBehaviorContextGrenade>,
      public CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest> {
public:
    bool CheckShouldThrow() const;

private:
    NiPointer<CombatProjectileAimController> spAimController;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    BGSEquipIndex EquipIndex;
    float fExplosionRadius;
    AITimeStamp fLastThrowTimeStamp;
};

// src: PC_PDB_2019 0x1408874f0
bool CombatBehaviorContextGrenade::CheckShouldThrow() const
{
    bool shouldThrow = false;
    const CombatController* controller = DAT_146a8c8f0->behaviorController->combatController;
    const CombatState* combatState = controller->state;
    const auto getUnreachableTargetDistance = &CombatState::GetUnreachableTargetDistance;
    float unreachableDistance = (combatState->*getUnreachableTargetDistance)(nullptr);
    float throwDelay = unreachableDistance > 0.0f ? fCombatRangedGrenadeThrowUnreachableDelay.uValue.f
                                                  : fCombatRangedGrenadeThrowDelay.uValue.f;

    AITimeStamp lastThrowTime = fLastThrowTimeStamp;
    if (lastThrowTime.GetElapsedTime() >= throwDelay)
    {
        float groupDelay = fCombatRangedGrenadeThrowGroupDelay.uValue.f;
        if (throwDelay >= groupDelay)
            throwDelay = groupDelay;

        const CombatBlackboard* blackboard = DAT_146a8c8f0->behaviorController->combatController->group->blackboard;
        if (blackboard->GetValue(DAT_145a5c920).GetElapsedTime() >= throwDelay)
            shouldThrow = true;
    }
    return shouldThrow;
}
}   // namespace f4m_1408874f0

// @f4 0x140887680
namespace f4m_140887680 {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
class Actor {
public:
  char objectData[0x20];
  HandleBase handle;
  char referenceAndActorState[0x134 - 0x30];
  unsigned actorFlags;
};

extern bool FUN_140023870(const unsigned &, Actor *&);

extern float DAT_145ac7a08;
struct AITimeStamp {
  float fTime;
  bool IsValid() const { return fTime > -FLT_MAX; }
  float GetElapsedTime() const { return DAT_145ac7a08 - fTime; }
};
struct CombatController {
  char behaviorState[0x68];
  unsigned hAttacker, hTarget;
  char timeState[0x88 - 0x70];
  AITimeStamp StartTimeStamp;
  char actorState[0x178 - 0x8c];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? DAT_1438cce04 : h) {}
};

struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      FUN_140023870(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultMin;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultMax;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultInitial;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultCover;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultSuppressing;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultLimited;

extern float FUN_141240a00(Actor *apActor);
class CombatTacticalUtilities {
public:
  static bool IsSuppressing(Actor *apActor);
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT {
public:
  void *pObject;
  void *spInstanceData;
};
extern bool FUN_140dfde80(Actor *self, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon);
extern float FUN_14123ba50(float afValue, float afInputRangeMin, float afInputRangeMax,
                           float afOutputRangeMin, float afOutputRangeMax);


class CombatProjectileAimController;
class CombatBehaviorContextGrenade {
public:
  void *vtable;
  CombatProjectileAimController *spAimController;
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  unsigned EquipIndex;
  float fExplosionRadius;
  AITimeStamp fLastThrowTimeStamp;
  float CalcThrowChance() const;
};

// src: PC_PDB_2019 0x140887680
float CombatBehaviorContextGrenade::CalcThrowChance() const {
  CombatController *state = DAT_146a8c8f0->pController->pCombatController;
  ActorRef spattacker(
      ActorSource(state->spCachedAttacker, ActorHandle(state->hAttacker)));
  Actor *retained = spattacker.held;
  Actor *attacker = spattacker.actor;
  float fBaseChance = FUN_141240a00(attacker);
  float fElapsed =
      fLastThrowTimeStamp.IsValid()
          ? fLastThrowTimeStamp.GetElapsedTime()
          : DAT_146a8c8f0->pController->pCombatController->StartTimeStamp
                .GetElapsedTime();
  float fChance = FUN_14123ba50(fElapsed,
                    fCombatRangedGrenadeThrowChanceMultTimeMin.uValue.f,
                    fCombatRangedGrenadeThrowChanceMultTimeMax.uValue.f,
                    fLastThrowTimeStamp.IsValid()
                        ? fCombatRangedGrenadeThrowChanceMultMin.uValue.f
                        : fCombatRangedGrenadeThrowChanceMultInitial.uValue.f,
                    fCombatRangedGrenadeThrowChanceMultMax.uValue.f) * fBaseChance;
  fChance *= ((attacker->actorFlags >> 11) & 7) - 2 <= 3 ? fCombatRangedGrenadeThrowChanceMultCover.uValue.f : 1.0f;
  fChance *= CombatTacticalUtilities::IsSuppressing(attacker) ? fCombatRangedGrenadeThrowChanceMultSuppressing.uValue.f : 1.0f;
  float fResult = (FUN_140dfde80(attacker, Weapon) ? fCombatRangedGrenadeThrowChanceMultLimited.uValue.f : 1.0f) * fChance;
  if (retained)
    retained->handle.release();
  return fResult;
}
}   // namespace f4m_140887680

// @f4 0x140887b70
namespace f4m_140887b70 {
extern "C" void FUN_14088de30(void* self);
extern "C" void FUN_14108bbf0(void* self, void* a);
extern "C" void FUN_1402f80c0(void* self, void* a);
extern "C" void FUN_1402abb20(void* self, void* a);
extern "C" void FUN_140d0a110(void* self, uint32_t count);
extern "C" void FUN_140e8f180(void* self, void* a);

struct Cls_140887b70 {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[0x10];
    uint8_t unk20[4];
    float unk24;
    uint8_t unk28[8];
};

struct Dst_140887b70 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_140887b70(Cls_140887b70* self, Dst_140887b70* dst)
{
    FUN_14088de30(self);
    FUN_14108bbf0(dst, self->unk08);
    FUN_1402f80c0(&self->unk10, dst);
    FUN_1402abb20(&self->unk20, dst);

    uint32_t idx = dst->size + 4;
    float f = self->unk24;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    FUN_140e8f180(&self->unk28, dst);
}
}   // namespace f4m_140887b70

// @f4 0x140887c10
namespace f4m_140887c10 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatProjectileAimController)
class CombatProjectileAimController : public CombatObject {
};

class TESForm;
class TESObjectWEAP;
class TBO_InstanceData;

// An object with its instance data.  src: PC_PDB_2019 BGSObjectInstance
class BGSObjectInstance {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

// An object instance of one form type.  src: PC_PDB_2019 BGSObjectInstanceT
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

// An equip slot index.  src: PC_PDB_2019 BGSEquipIndex
class BGSEquipIndex {
public:
    uint32_t uiIndex;
};

// A time on the combat AI clock.  src: PC_PDB_2019 AITimeStamp
class AITimeStamp {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTimeStamp;
};

// Reads a four-byte value from a save game.  src: f4decomp_symbols.json (LoadFourByteField)
void LoadFourByteField(uint32_t& arValue, BGSLoadGameBuffer* apLoadGameBuffer);

// src: PC_PDB_2019 (CombatBehaviorContextBase)
class CombatBehaviorContextBase {
};

// The static blackboard data of a behavior context.  src: PC_PDB_2019 CombatBehaviorStaticBlackboardBase
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase : public Base {
};

// A blackboard of static members.  src: PC_PDB_2019 CombatStaticBlackboard
template <class Base>
class CombatStaticBlackboard : public Base {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 CombatBehaviorStaticBlackboard
template <class Context, class Base>
class CombatBehaviorStaticBlackboard : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<Context, Base> > {
};

// The base of a behavior context.  src: PC_PDB_2019 CombatBehaviorContext
template <class Context>
class CombatBehaviorContext : public CombatBehaviorStaticBlackboard<Context, CombatBehaviorContextBase> {
};

// src: PC_PDB_2019 (CombatSuppressiveFireRequest)
class CombatSuppressiveFireRequest;

// The event-sink base of a behavior.  src: PC_PDB_2019 CombatBehaviorEventSink
template <class Behavior, class Event>
class CombatBehaviorEventSink {
};

// The context of the grenade behaviors.  src: PC_PDB_2019 CombatBehaviorContextGrenade
class CombatBehaviorContextGrenade : public CombatBehaviorContext<CombatBehaviorContextGrenade>, public CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatProjectileAimController> spAimController;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    BGSEquipIndex EquipIndex;
    float fExplosionRadius;
    AITimeStamp fLastThrowTimeStamp;
};

// Reads the blackboard, the aim controller, the grenade and its throw state from a save game.  src: PC_PDB_2019 0x140887c10
void CombatBehaviorContextGrenade::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorContext<CombatBehaviorContextGrenade>::LoadGame(apLoadGameBuffer);
    spAimController = static_cast<CombatProjectileAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    Weapon.LoadGame(apLoadGameBuffer);
    LoadFourByteField(EquipIndex.uiIndex, apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fExplosionRadius, sizeof(fExplosionRadius), sizeof(fExplosionRadius));
    fLastThrowTimeStamp.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_140887c10

// @f4 0x140887e30
namespace f4m_140887e30 {
// The weapon slot an attack state belongs to.  // src: PDB 1.10.155
struct BGSEquipIndex
{
    unsigned int uiIndex;
};

// src: PDB 1.10.155
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0x0,
    ATTACK_STATE_DRAW = 0x1,
    ATTACK_STATE_SWING = 0x2,
    ATTACK_STATE_HIT = 0x3,
    ATTACK_STATE_NEXT_ATTACK = 0x4,
    ATTACK_STATE_FOLLOW_THROUGH = 0x5,
    ATTACK_STATE_BASH = 0x6,
    ATTACK_STATE_BOW_DRAW = 0x8,
    ATTACK_STATE_BOW_ATTACHED = 0x9,
    ATTACK_STATE_BOW_DRAWN = 0xA,
    ATTACK_STATE_BOW_RELEASING = 0xB,
    ATTACK_STATE_BOW_RELEASED = 0xC,
    ATTACK_STATE_BOW_NEXT_ATTACK = 0xD,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 0xE,
    ATTACK_STATE_FIRE = 0xF,
    ATTACK_STATE_FIRING = 0x10,
    ATTACK_STATE_FIRED = 0x11,
    ATTACK_STATE_COUNT = 0x12
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// Combat handle with its cached smart pointer, raw pointer and original target.  // src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned int handleBits;
};

// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;     // 0x00
    unsigned int uiBufferSize;  // 0x08
    unsigned int uiSize;        // 0x0c
};

// The small-array allocator of the stack frame array.  // src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union BSTSmallArrayBuffer
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// BSTTuple<CombatBehaviorTreeNode const *, unsigned int>  // src: PDB 1.10.155
struct CombatBehaviorStackFrame
{
    const void* pNode;
    unsigned int uiOffset;
    unsigned int uiPad;
};

// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>  // src: PDB 1.10.155
struct CombatBehaviorStackFrameArray
{
    BSTSmallArrayHeapAllocatorCore Allocator;                                             // 0x000
    unsigned char InternalStorage[0x108 - sizeof(BSTSmallArrayHeapAllocatorCore)];
    unsigned int uiSize;                                                                   // 0x108
};

struct CombatBehaviorThread;
struct CombatBehaviorController;

// A behaviour thread together with the stack index it was captured at.  // src: PDB 1.10.155
struct CombatBehaviorObjectPtr
{
    CombatBehaviorThread* pThread;   // 0x00
    union
    {
        unsigned int uiStackIndex;              // 0x08
        unsigned long long uiStackIndexAndPad;  // 0x08: carried with its padding as one value
    };
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;                       // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;   // 0x010
    unsigned int uiStackPosition;                    // 0x120
    unsigned int uiReserved;                         // 0x124
    CombatBehaviorObjectPtr ContextPtr;              // 0x128
    const void* pCurrentNode;                        // 0x138
    const void* pPreviousNode;                       // 0x140
    unsigned int eStatus;                            // 0x148
    unsigned int eState;                             // 0x14c
    unsigned int uiFlags;                            // 0x150
    unsigned int uiThreadID;                         // 0x154
    CombatBehaviorController* pController;           // 0x158
};

// src: PDB 1.10.155
class CombatController
{
public:
    unsigned char pad000[0x68];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;   // 0x68
    unsigned char pad06c[0x178 - 0x6c];
    NiPointer<Actor> spCachedAttacker;                                 // 0x178
};

// src: PDB 1.10.155
struct CombatBehaviorController
{
    unsigned char pad00[0x68];
    CombatController* pCombatController;   // 0x68
};

// The grenade context a throw node keeps on the behaviour thread's stack.  // src: PDB 1.10.155
struct CombatBehaviorContextGrenade
{
    unsigned char pad00[0x20];
    BGSEquipIndex EquipIndex;   // 0x20
};

// Per-thread combat behaviour thread slot.  // src: PDB 1.10.155
extern "C" __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
// The null actor handle, used when the actor is known by pointer.  // src: PDB 1.10.155
extern "C" unsigned char DAT_1438cce04[];

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer  // src: PDB 1.10.155
extern "C" void FUN_140023870(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* ahHandle,
                              CombatHandlePtr* apResult);
// Actor::GetAttackState  // src: PDB 1.10.155
extern "C" ATTACK_STATE_ENUM FUN_140e007c0(Actor* apActor, BGSEquipIndex aEquipIndex);
// CombatBehaviorThread::Ascend  // src: PDB 1.10.155
extern "C" void FUN_1410c7be0(CombatBehaviorThread* apThread);
// CombatBehaviorThread::GetInitialUpdate  // src: PDB 1.10.155
extern "C" bool FUN_1410c7cf0(CombatBehaviorThread* apThread);

class CombatBehaviorGrenadeThrow
{
public:
    void Update();
};

// src: PC_PDB_2019 0x140887e30
void CombatBehaviorGrenadeThrow::Update()
{
    if (!FUN_1410c7cf0(DAT_146a8c8f0))
    {
        CombatController* controller = DAT_146a8c8f0->pController->pCombatController;

        unsigned int iBitsLocal = controller->hAttacker.iBits;
        Actor* attacker = controller->spCachedAttacker.m_pObject;

        unsigned int* selected = (unsigned int*)DAT_1438cce04;
        if (attacker == nullptr)
            selected = &iBitsLocal;
        unsigned int iBits = *selected;

        CombatHandlePtr attackerPtr;
        attackerPtr.savedAttacker = attacker;
        attackerPtr.spObject = nullptr;
        attackerPtr.handleBits = iBits;

        Actor* heldActor = nullptr;
        Actor* current = attacker;

        if (iBits != 0)
        {
            FUN_140023870((BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*)&attackerPtr.handleBits,
                          &attackerPtr);
            heldActor = attackerPtr.spObject;
            current = heldActor;
            attackerPtr.pObject = heldActor;
        }
        else
        {
            attackerPtr.pObject = current;
        }

        CombatBehaviorThread* contextThread = DAT_146a8c8f0->ContextPtr.pThread;
        CombatBehaviorStackFrame* frames =
            contextThread->StackFrameArray.Allocator.uiUsingInternalBuffer
                ? (CombatBehaviorStackFrame*)&contextThread->StackFrameArray.Allocator.Buffer
                : (CombatBehaviorStackFrame*)contextThread->StackFrameArray.Allocator.Buffer.pExternal;

        CombatBehaviorStackFrame& frame = frames[DAT_146a8c8f0->ContextPtr.uiStackIndex];

        // The frame's data is the grenade context the throw node pushed; its equip
        // index names the weapon slot whose attack state the throw waits for.
        if (FUN_140e007c0(current, ((CombatBehaviorContextGrenade*)
                (contextThread->Stack.pBuffer + frame.uiOffset))->EquipIndex)
            != ATTACK_STATE_FIRE)
            FUN_1410c7be0(DAT_146a8c8f0);

        if (heldActor != nullptr)
            heldActor->DecRefCount();
    }
}
}   // namespace f4m_140887e30
