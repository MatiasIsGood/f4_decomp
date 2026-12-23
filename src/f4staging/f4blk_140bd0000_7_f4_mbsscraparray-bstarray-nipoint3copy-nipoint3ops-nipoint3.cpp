// src/f4staging/f4blk_140bd0000_7_f4_mbsscraparray-bstarray-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <utility>
#include "Actor.h"
#include "NiPointer.h"
#include "Scaleform_GFx_Value.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSingletonSDM.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

// @f4 0x140bd78c0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140bd78c0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class TESAmmo;
class TESImageSpaceModifier;
class ImageSpaceModifierInstanceForm;

// Restore the previous thread memory context on exit.
struct MemoryContextScope {
  static unsigned GetContext() { return DAT_146a8c9c0; }
  static void SetContext(unsigned context) { DAT_146a8c9c0 = context; }
  explicit MemoryContextScope(unsigned auiContext) : uiPrevious(GetContext()) { SetContext(auiContext); }
  ~MemoryContextScope() { SetContext(uiPrevious); }
  unsigned uiPrevious;
};

template <class T> inline T NiMax(T a, T b) { return a > b ? a : b; }

class NiAVObject : public NiRefObject {
public:
  char pad10[0x70 - 0x10];
  const NiMatrix3& GetWorldRotate() const { return WorldRotate; }
  const NiPoint3& GetWorldTranslate() const { return WorldTranslate; }
  NiMatrix3 WorldRotate;   // 0x70 (world transform)
  NiPoint3 WorldTranslate; // 0xa0
};
template <class T> class NiTObjectArray {
public:
  virtual ~NiTObjectArray();
  T* m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
  const T& GetAt(unsigned index) const { return m_pBase[index]; }
  unsigned short GetSize() const { return m_usSize; }
};
class NiNode : public NiAVObject {
public:
  char padb0[0x120 - 0xb0];
  NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
  unsigned short GetChildCount() const { return m_kChildren.GetSize(); }
  NiAVObject* GetChildAt(unsigned index) const { return m_kChildren.GetAt(index); }
};
extern NiPointer<NiNode> DAT_145aa4358;

class ImageSpaceModifierInstance : public NiRefObject {
public:
  static void Stop(ImageSpaceModifierInstance* apInstance);
  void SetFlag(unsigned flag) { uiFlags |= flag; }
  float fStrength;                // 0x10
  NiPointer<NiAVObject> spTarget; // 0x18
  float fAge;                     // 0x20
  unsigned int uiFlags;           // 0x24
};
class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
  static ImageSpaceModifierInstanceForm* TriggerCrossFade(TESImageSpaceModifier* apMod, float afFadeDuration);
  static void StopCrossFade(float afDuration);
};
extern TESImageSpaceModifier* DAT_1459dc440;

template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Acquire(T* apPtr) { _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount)); }
  static void Release(T* apPtr) {
    if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
      delete apPtr;
  }
};
template <class T, template <class> class RefManager> class BSTSmartPointer {
public:
  BSTSmartPointer(T* apPtr) : pPtr(apPtr) {
    if (pPtr)
      RefManager<T>::Acquire(pPtr);
  }
  ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }
  void Reset() {
    if (pPtr) {
      T* pold = pPtr;
      pPtr = 0;
      RefManager<T>::Release(pold);
    }
  }
  T* get() const { return pPtr; }
  T* operator->() const { return get(); }
  T& operator*() const { return *get(); }
  T* pPtr;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
class TESObjectWEAP {
public:
  struct InstanceData : public TBO_InstanceData {
    char pad10[0x110 - 0x10];
    unsigned int uiFlags;                                    // 0x110
    bool IsAutomatic() const { return (uiFlags >> 15) & 1; } // flag 0x8000
  };
  char pad000[0x198];
  InstanceData WeaponData; // 0x198 (TESObjectWEAP::Data; flags at the same offset)
};
class BGSObjectInstance {
public:
  BGSObjectInstance(const BGSObjectInstance& arRhs);
  TESForm* pObject;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  T* GetObject() const { return reinterpret_cast<T*>(pObject); }
  // From the instance data when there is one, else from the form's own data.
  bool IsAutomatic() const {
    const typename T::InstanceData* pdata = static_cast<const typename T::InstanceData*>(spInstanceData.pPtr);
    return pdata ? pdata->IsAutomatic() : GetObject()->WeaponData.IsAutomatic();
  }
};

class BGSEquipIndex {
public:
  static const BGSEquipIndex& Default();
  unsigned int uiIndex;
};
extern BGSEquipIndex DAT_1458e2998;
inline const BGSEquipIndex& BGSEquipIndex::Default() { return DAT_1458e2998; }

// The by-value call uses the actor as the receiver and the second argument as the return buffer.
class ActorCalls {
public:
  BGSObjectInstanceT<TESObjectWEAP> FUN_140dffd00(BGSEquipIndex aEquipIndex) const; // Actor::GetCurrentWeapon
};
extern TESAmmo* FUN_140db4ea0(const Actor* self, BGSEquipIndex aEquipIndex); // Actor::GetCurrentAmmo
extern bool FUN_140e04f60(Actor* self, unsigned int auiAction, TESObjectREFR* apTarget); // Actor::PerformAction

struct PlayerCoverData {
  NiPoint3 CoverLocation;
  NiPoint3 PeekLocation;
  float fPeekTimer;
  float fUpdateTimer;
  float fBlockedTimer;
  int ePeekState; // 0x24
  bool IsPeeking() const { return ePeekState != 0; }
  bool bGunBlocked;
};
class PlayerCharacter;
extern NiPointer<PlayerCharacter> DAT_145aa4388;
class PlayerCharacter : public Actor {
public:
  static PlayerCharacter* GetSingleton() { return DAT_145aa4388; }
  const NiPoint3& GetPosition() const { return data.Location; }
  unsigned GetGunState() const { return nGunState; }
  TESAmmo* GetCurrentAmmo(BGSEquipIndex index) const { return FUN_140db4ea0(this, index); }
  bool PerformAction(unsigned action, TESObjectREFR* target) { return FUN_140e04f60(this, action, target); }
  const ActorCalls* Calls() const { return reinterpret_cast<const ActorCalls*>(this); }
  char pad490[0x698 - 0x490];
  const PlayerCoverData& GetCoverData() const { return CoverData; }
  PlayerCoverData CoverData; // 0x698
};

class PlayerCamera;
extern PlayerCamera* DAT_1458ceb28;
class PlayerCamera {
public:
  static PlayerCamera* GetSingleton() { return DAT_1458ceb28; }
  virtual ~PlayerCamera();
  virtual void SetCameraRoot(NiNode* apCameraRoot);
  virtual void SetEnabled(bool abEnabled);
  void Get1stPersonCameraPosition(NiPoint3& arPosition);
  void StartVATSMode();
  char pad008[0x168 - 8];
  float GetWorldFOV() const { return fWorldFOV; }
  float fWorldFOV; // 0x168
};

class TaskQueueInterface;
extern TaskQueueInterface* DAT_145ac64f0;
class TaskQueueInterface {
public:
  static TaskQueueInterface* GetSingleton() { return DAT_145ac64f0; }
  void QueueSetTimeSlowdown(float afTimeMult, float afPlayerMult);
  void QueueCullPlayerGeometry(bool abFirstPerson, bool abCull);
  void QueueVATSEffectDisable();
  void QueueShow1stPerson(bool abShow1stPerson);
};

enum UI_MESSAGE_TYPE { UI_MESSAGE_SHOW = 1, UI_MESSAGE_HIDE = 3 };
class UIMessageQueue;
extern UIMessageQueue* DAT_1458d0ac8;
class UIMessageQueue : public BSTSingletonSDM<UIMessageQueue, BSTSingletonSDMOpStaticBuffer> {
public:
  static UIMessageQueue* GetSingleton() { return DAT_1458d0ac8; }
  void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
};
namespace InterfaceStrings {
const BSFixedString& QVignetteMenu();
const BSFixedString& QVATSMenu();
}
namespace UIUtils {
void PlayMenuSound(const char* apSoundNameA);
}
namespace VANS {
void SetShowEffect(bool abShow);
}

namespace UserEvents {
enum INPUT_CONTEXT_ID { kVATS = 0xd, kVATSPlayback = 0xe };
}
class ControlMap;
extern ControlMap* DAT_1459da210;
class ControlMap {
public:
  static ControlMap* GetSingleton() { return DAT_1459da210; }
  bool PopInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
  void PushInputContext(UserEvents::INPUT_CONTEXT_ID aeNewActiveContext);
};

class BSInputEnableManager;
extern BSInputEnableManager* DAT_1458d0780;
// EnableUserEvent takes the manager first and the layer index second.
extern void FUN_141b21ea0(BSInputEnableManager* self, unsigned int auiLayer, unsigned int auiUserEventFlags,
                          bool abEnable, int aeSenderID);
class BSInputEnableLayer {
public:
  unsigned GetLayerIndex() const { return uiLayerIndex; }
  unsigned int uiLayerIndex;
};

class VATSCommand : public BSIntrusiveRefCounted {
public:
  VATSCommand();
  static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
  static void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }
  char pad004[0x108 - 4];
  float GetActionPointCost() const { return fActionPointCost; }
  void SetActionPointCost(float cost) { fActionPointCost = cost; }
  unsigned char GetFireShots() const { return ucFireShots; }
  void SetFireShots(unsigned char count) { ucFireShots = count; }
  void SetFakeShotFrequency(float frequency) { fFakeShotFrequency = frequency; }
  float fActionPointCost;         // 0x108
  float fMinActionTime;           // 0x10c
  float fActionExecuteDelay;      // 0x110
  float fFakeShotFrequency;       // 0x114
  float fDamageMult;              // 0x118
  unsigned int uiLoadedAmmoCount; // 0x11c
  unsigned char ucFireShots;      // 0x120
  char pad121[0x130 - 0x121];
};
template <> struct BSTSmartPointerIntrusiveRefCount<VATSCommand> {
  static void Acquire(VATSCommand* apPtr) {
    _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
  }
  static void Release(VATSCommand* apPtr);
};
typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> VATSCommandPtr;

class VATS;
extern VATS* DAT_1458e2a30;
class VATS {
public:
  static VATS* GetSingleton() { return DAT_1458e2a30; }
  enum VATS_MODE_ENUM { VATS_MODE_PLAYBACK = 1 };
  void ClearCommandList();
  void QueueAction(VATSCommand& arCommand);
  void DestroyVATSLight();
  void SetForce1stPerson(bool abForce1st);
  void SetMode(VATS_MODE_ENUM aeMode);
  static void AimActorAtObject(Actor& arActor, NiPointer<NiAVObject>& aspObject, bool abMelee);
};

class VATSCommandTargetEvent {
public:
  VATSCommandTargetEvent() : bHasTarget(false) {}
  ~VATSCommandTargetEvent() { bHasTarget = false; }
  unsigned int hTarget;
  bool bHasTarget;
};
class VATSForcedEnemyHealthPercentEvent {
public:
  VATSForcedEnemyHealthPercentEvent() : bHasPercent(false) {}
  ~VATSForcedEnemyHealthPercentEvent() { bHasPercent = false; }
  float fPercent;
  bool bHasPercent;
};
class BSTGlobalEvent;
extern BSTGlobalEvent* DAT_1458cec18;
class BSTGlobalEvent {
public:
  static BSTGlobalEvent* GetSingleton() { return DAT_1458cec18; }
  class KillSDMEventSource {};
  template <class T> class EventSource {
  public:
    EventSource(KillSDMEventSource* apKillSDM);
    char pad00[0x10];
    void* GetSource() { return Source; }
    char Source[0x58];
  };
  char pad00[0x10];
  KillSDMEventSource* GetKillSDMEventSource() { return &KillSDM; }
  KillSDMEventSource KillSDM;
};

extern BSTGlobalEvent::EventSource<VATSCommandTargetEvent>* DAT_145a64320;
extern char DAT_145a64630[];
// The two event sources initialize in place before the notification calls.
__forceinline BSTGlobalEvent::EventSource<VATSCommandTargetEvent>* GetVATSCommandTargetEventSource() {
  if (!DAT_145a64320)
    DAT_145a64320 = new (DAT_145a64630) BSTGlobalEvent::EventSource<VATSCommandTargetEvent>(
        BSTGlobalEvent::GetSingleton()->GetKillSDMEventSource());
  return DAT_145a64320;
}
extern BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>* DAT_145a64348;
extern char DAT_145a64860[];
__forceinline BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>*
GetVATSForcedEnemyHealthPercentEventSource() {
  if (!DAT_145a64348)
    DAT_145a64348 = new (DAT_145a64860) BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>(
        BSTGlobalEvent::GetSingleton()->GetKillSDMEventSource());
  return DAT_145a64348;
}
extern void FUN_140be7030(void* self, const VATSCommandTargetEvent& arEvent); // BSTEventSource::Notify
extern void FUN_140be7330(void* self,
                          const VATSForcedEnemyHealthPercentEvent& arEvent); // BSTEventSource::Notify

class ActionPoints {
public:
  enum Action {};
};
// The predicate accepts the action enum in the first argument.
extern bool FUN_140699520(ActionPoints::Action aeAction);

extern SettingT<INISettingCollection> fVATSWaitIntroDelay;
extern SettingT<INISettingCollection> fVATSTargetSelectSec;
extern SettingT<INISettingCollection> fVATSFreeLookFOVPercent;
extern SettingT<INISettingCollection> uVATSNumLongBurstShots;
extern SettingT<INISettingCollection> fVATSLongBurstFakeShotFreq;
extern int DAT_145a68fb8;

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  __forceinline explicit BSScrapArray(unsigned auiReserveSize) {
    this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiReserveSize, sizeof(T));
  }
  ~BSScrapArray() {
    if (this->QBuffer()) {
      this->Deallocate();
      this->size = 0;
    }
  }
  unsigned QSize() const { return this->size; }
  template <class Compare> void Sort(const Compare& arFunc);
  T* QData() { return static_cast<T*>(this->QBuffer()); }
  T& GetAt(unsigned index) { return QData()[index]; }
  T& operator[](unsigned index) { return GetAt(index); }
  unsigned AddUninitialized() {
    unsigned uiIndex;
    {
      unsigned capacity = this->QAllocSize();
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
      uiIndex = BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }
    return uiIndex;
  }
  unsigned Add(const T& arItem) {
    unsigned uiIndex = AddUninitialized();
    if (uiIndex != ~0u)
      new (QData() + uiIndex) T(arItem);
    return uiIndex;
  }
};

template <class T, int N> class BSTSmallArray {
public:
  T* QBuffer() { return (iLocal & 0x80000000) ? reinterpret_cast<T*>(&pHeap) : pHeap; }
  T* QData() { return QBuffer(); }
  T& GetAt(unsigned index) { return QData()[index]; }
  T& operator[](unsigned index) { return GetAt(index); }
  unsigned QSize() const { return size; }
  __forceinline void Clear() {
    if (QData()) {
      FUN_140be6580(this, 0, QSize());
      FUN_141b11be0(this);
      size = 0;
    }
  }
  unsigned iLocal;
  T* pHeap;
  char local[sizeof(T) * N - 8];
  unsigned size;
};
template <class T> class SimpleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T* QData() { return static_cast<T*>(data); }
  unsigned QSize() const { return size; }
  T& GetAt(unsigned index) { return QData()[index]; }
  T& operator[](unsigned index) { return GetAt(index); }
  // A signed counter walks the elements alongside the byte offset.
  template <class U> __forceinline unsigned Find(const U& arItem) {
    unsigned uiFound = ~0u;
    for (int i = 0; static_cast<unsigned>(i) < QSize() && uiFound == ~0u; ++i) {
      if (GetAt(i) == arItem)
        uiFound = i;
    }
    return uiFound;
  }
};

class BSInputEventUser {
public:
  virtual ~BSInputEventUser();
  bool bInputEventHandlingEnabled;
};
class WeaponFiredEvent;
struct TESContainerChangedEvent;
extern void FUN_1404354d0(BSTEventSink<TESContainerChangedEvent>* apSink);
extern void FUN_1404354a0(BSTEventSink<TESContainerChangedEvent>* apSink);
extern void FUN_14034a990(BSTEventSink<WeaponFiredEvent>* apSink);
extern void FUN_14034a970(BSTEventSink<WeaponFiredEvent>* apSink);

class BSGFxObject : public Scaleform::GFx::Value {
public:
  bool Invoke(const char* name, Scaleform::GFx::Value* presult);
};
class BSGFxDisplayObject : public BSGFxObject {
public:
  virtual ~BSGFxDisplayObject();
};
class BSGFxShaderFXTarget : public BSGFxDisplayObject {
public:
  char pad28[0xb0 - 0x28];
};
extern void FUN_140be28b0(void* arMovieClips,
                          float alpha); // BSGFxDisplayObjectScopedUpdate::SetAlpha<FXPartsA>

namespace VATSCamera {
struct __declspec(align(16)) StateOutput {
  StateOutput& operator=(const StateOutput& arRhs);
  const NiMatrix3& GetRotation() const { return Rotation; }
  NiPoint3& GetPosition() { return Position; }
  const NiPoint3& GetPosition() const { return Position; }
  NiMatrix3 Rotation; // 0x00
  NiPoint3 Position;  // 0x30
  float GetFOV() const { return fFOV; }
  float fFOV; // 0x3c
};
class BaseState {
public:
  virtual ~BaseState();
  virtual void Unused1();
  virtual void Unused2();
  virtual void End();
};
class LookAtCameraState : public BaseState {
public:
  struct Data {
    Data(const NiPointer<TESObjectREFR>& aspTarget, const StateOutput& arState);
    ~Data();
    NiPointer<TESObjectREFR> spTarget;
    void* pUnknown08;
    const StateOutput* pSavedState;
  };
};
class ActorLookCameraState : public BaseState {
public:
  struct Data {
    Data(const NiPointer<Actor>& aspActor, const StateOutput& arState)
        : pspActor(&aspActor), pState(&arState) {}
    const NiPointer<Actor>* pspActor;
    const StateOutput* pState;
  };
  void Activate(const Data& arData);
};
class Camera;
} // namespace VATSCamera
// The state lookup receives the camera and returns the actor look state.
extern VATSCamera::ActorLookCameraState* FUN_14083e170(VATSCamera::Camera* self);
namespace VATSCamera {
class BaseCamera {
public:
  void InitCameraRoot(const NiPointer<NiNode>& aspRoot, const NiPoint3& arInitialPosition,
                      const NiMatrix3& arInitialRotation, float afInitialFOV);
  BaseState* GetCurrentState() const { return pCurrentState; }
  void SetCurrentState(BaseState* apState, float afTransitionSec);
  StateOutput& GetOutput() { return Output; }
  const StateOutput& GetOutput() const { return Output; }
  StateOutput Output; // 0x00
  char pad40[0x80 - 0x40];
  BaseState* pCurrentState; // 0x80
  char pad88[0xa0 - 0x88];
  bool bUnknownA0; // 0xa0
};
class Camera : public BaseCamera {
public:
  template <class State, class StateData> void ActivateState(const StateData& arData, float afTransitionSec) {
    if (GetCurrentState())
      GetCurrentState()->End();
    State* pstate = GetState<State>();
    pstate->Activate(arData);
    SetCurrentState(pstate, afTransitionSec);
  }
  template <class State> State* GetState();
  char padb0[0xc0 - 0xb0];
};
template <> inline ActorLookCameraState* Camera::GetState<ActorLookCameraState>() {
  return FUN_14083e170(this);
}
template <>
void Camera::ActivateState<LookAtCameraState, LookAtCameraState::Data>(const LookAtCameraState::Data& arData,
                                                                       float afTransitionSec);
} // namespace VATSCamera

namespace VATSMenuPrivate {
enum MenuStateIndex {
  MS_NONE = 0,
  MS_WAIT_WEAPON_SIGHTED = 1,
  MS_ENTER = 2,
  MS_TARGET_SELECT = 3,
  MS_FREE_LOOK = 4,
  MS_PLAYBACK = 5,
  MS_EXIT_TO_PLAYBACK_END = 6,
  MS_RESTORE = 7,
  MS_EXIT = 8
};
// Each menu state occupies 24 bytes in the transition table.
struct MenuStateData {
  int eTimeMultType;
  MenuStateIndex eNextState;
  MenuStateIndex GetNextState() const { return eNextState; }
  bool IsTransition() const { return eTimeMultType == 1; }
  float GetDuration() const { return pDuration ? pDuration->uValue.f : 0.0f; }
  Setting* pTimeMult;
  Setting* pDuration;
};
extern MenuStateData DAT_142d273c0[];
// States without a multiplier keep the global time scale.
extern float DAT_1438457d0;
inline float GetStateTimeMult(MenuStateIndex aeState, float afDefault) {
  Setting* psetting = DAT_142d273c0[aeState].pTimeMult;
  return psetting ? psetting->uValue.f : afDefault;
}

class GameState {
public:
  void ChangeState(MenuStateIndex aeNewState);
  void Capture();
  float GetWorldFOV() const { return fWorldFOV; }
  float fWorldFOV;
  float fActionPointRestoreMult;
  bool bCullFirstPerson;
  bool bCullBloodSplatter;
};
unsigned GetNumVATSRoundsToFire(BGSObjectInstanceT<TESObjectWEAP> aWeapon);
void CollectPotentialTargets(bool abOnlyAccumulated);

struct TargetHeading {
  bool operator==(unsigned auiTargetIndex) const { return uiTargetIndex == auiTargetIndex; }
  unsigned uiTargetIndex;
  float fHeading;
};
struct ActionInfo {
  NiPointer<TESObjectREFR> spTarget;
  const void* pPart;
  NiPointer<NiAVObject> spAimObj;
  ActionPoints::Action GetAction() const { return eAction; }
  ActionPoints::Action eAction;
  unsigned uiNumRoundsToFire, uiLoadedAmmoCount;
  float fActionPointCost, fChanceToHit, fDamageMult;
  bool bAttackSuccess, bCritical;
};
typedef BSTSmallArray<ActionInfo, 3> ActionList;
typedef BSTSmallArray<ActionList, 16> ActionListArray;

class VatsMenuObj;
// The priority comparison captures the menu, camera position and direction.
struct TargetPriorityClosure {
  int operator()(unsigned a, unsigned b) const;
  TargetPriorityClosure(VatsMenuObj* menu, NiPoint3& position, NiPoint3& direction)
      : pThis(menu), pcamPos(&position), pcamVec(&direction) {}
  VatsMenuObj* pThis;
  NiPoint3* pcamPos;
  NiPoint3* pcamVec;
};
// The action visitor shares the initial aim object with the caller.
struct AimObjClosure {
  NiPointer<NiAVObject>* pspinitialAimObj;
};
struct ActionListFunctor {
  explicit ActionListFunctor(const AimObjClosure& fn) : pFunc(&fn) {}
  const AimObjClosure* pFunc;
};
} // namespace VATSMenuPrivate
// The comparison receives the closure followed by two target indices.
extern int FUN_140bde7b0(const VATSMenuPrivate::TargetPriorityClosure* self, unsigned auiA, unsigned auiB);
inline int VATSMenuPrivate::TargetPriorityClosure::operator()(unsigned a, unsigned b) const {
  return FUN_140bde7b0(this, a, b);
}
extern void FUN_140be09c0(BSScrapArray<unsigned>* self, const VATSMenuPrivate::TargetPriorityClosure& arFunc,
                          unsigned auiLow, unsigned auiHigh);
extern int FUN_140be1660(VATSMenuPrivate::ActionListArray* self,
                         const VATSMenuPrivate::ActionListFunctor& arFunctor);
extern void FUN_140be6580(VATSMenuPrivate::ActionListArray* self, unsigned aiStartIndex, unsigned aiCount);
extern void FUN_141b11be0(VATSMenuPrivate::ActionListArray* self); // BSTSmallArrayHeapAllocatorCore::Deallocate

template <class T, class Compare>
__forceinline unsigned ArrayPartitionRecursive(BSScrapArray<T>& arArray, const Compare& arFunc, unsigned auiLow,
                                               unsigned auiHigh) {
  const T& rpivot = arArray.GetAt(auiLow);
  unsigned i = auiLow;
  unsigned j = auiHigh;
  while (i < j) {
    while (i < j && arFunc(arArray[j], rpivot) > 0)
      --j;
    while (i < j && arFunc(arArray[i], rpivot) <= 0)
      ++i;
    if (i < j) {
      T* data = arArray.QData();
      T& left = data[i];
      T& right = data[j];
      std::swap(left, right);
    }
  }
  std::swap(arArray[auiLow], arArray[j]);
  return j;
}

// The first partition runs here. The recursive calls handle the two subranges.
__forceinline void SortTargets(BSScrapArray<unsigned>& arArray,
                               const VATSMenuPrivate::TargetPriorityClosure& arFunc, unsigned auiLow,
                               unsigned auiHigh) {
  if (auiLow < auiHigh) {
    unsigned j = ArrayPartitionRecursive(arArray, arFunc, auiLow, auiHigh);
    if (j > auiLow)
      FUN_140be09c0(&arArray, arFunc, auiLow, j - 1);
    if (j < arArray.QSize() - 1)
      FUN_140be09c0(&arArray, arFunc, j + 1, auiHigh);
  }
}

template <class T> template <class Compare> __forceinline void BSScrapArray<T>::Sort(const Compare& arFunc) {
  if (QSize() > 1)
    SortTargets(*this, arFunc, 0, QSize() - 1);
}

namespace VATSMenuPrivate {
class VatsMenuObj : public BSGFxShaderFXTarget,
                    public BSInputEventUser,
                    public BSTEventSink<WeaponFiredEvent>,
                    public BSTEventSink<TESContainerChangedEvent> {
public:
  const MenuStateData& GetStateData() const { return DAT_142d273c0[eStateIndex]; }
  float GetTransitionDuration() const { return fTransitionDurationSec; }
  void SetTransitionDuration(float duration) { fTransitionDurationSec = duration; }
  void SetMenuState(MenuStateIndex aeState);
  unsigned GetTargetCount() const { return TargetsA.size; }
  bool HasSelectedTarget() const { return uiHeadingTargetIndex != 0xffffffff; }
  MenuStateIndex GetMenuState() const { return eStateIndex; }

private:
  void CollectTargets();
  void SelectTarget(unsigned auiTargetIndex);
  VATSCamera::Camera& GetCamera() { return Camera; }
  VATSCamera::StateOutput& GetSavedCameraState() { return SavedCameraState; }
  bool IsMeleeAttacking() const { return bMeleeAttacking; }
  bool IsPlayerCoverPeeking() const { return bPlayerCoverPeeking; }
  ActionListArray& GetQueuedActions() { return QueuedActions; }
  GameState& GetGameState() { return GState; }
  BSInputEnableLayer* GetInputLayer() { return spInputLayer; }
  bool GetCurrentTarget(NiPointer<TESObjectREFR>& aspTarget);
  void InitializeVATSPlaybackCommand(VATSCommand& arCommand, const ActionInfo& arAction);
  void RefreshActions(bool abAddAttack);
  void RefreshActionPointMeter();

  Scaleform::GFx::Movie* spMovie;  // 0xd0
  Scaleform::GFx::Value ASCodeObj; // 0xd8
  GameState GState;                // 0xf8
  char pad108[0x120 - 0x108];
  VATSCamera::Camera Camera;                                          // 0x120
  VATSCamera::StateOutput SavedCameraState;                           // 0x1e0
  BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> TargetsA; // 0x220
  SimpleArray<TargetHeading> TargetsByHeadingA;                       // 0x238
  char pad250[0x280 - 0x250];
  char FXPartsA[0x310 - 0x280]; // 0x280 BSTSmallArray<std::unique_ptr<FXPartInfo>,16>
  char pad310[0x6a0 - 0x310];
  ActionListArray QueuedActions;                          // 0x6a0
  unsigned uiHeadingTargetIndex;                          // 0x1230
  unsigned uiSelectedPartIndex;                           // 0x1234
  MenuStateIndex eStateIndex;                             // 0x1238
  NiPointer<ImageSpaceModifierInstance> spMenuImagespace; // 0x1240
  char pad1248[0x1508 - 0x1248];
  BSInputEnableLayer* spInputLayer;     // 0x1508 BSTSmartPointer<BSInputEnableLayer>
  VATSCommand* spPredictionCommand;     // 0x1510
  VATSCommandPtr spPrevPlaybackCommand; // 0x1518
  char pad1520[0x1590 - 0x1520];
  float fTransitionDurationSec;   // 0x1590
  float fTransitionElapsedSec;    // 0x1594
  float fTransitionBeginTimeMult; // 0x1598
  float fTransitionEndTimeMult;   // 0x159c
  char pad15a0[0x15cc - 0x15a0];
  bool bWantFreeLook;        // 0x15cc
  bool bExitInputPressed;    // 0x15cd
  bool bCameraFocusedOnPart; // 0x15ce
  bool bMeleeAttacking;      // 0x15cf
  bool bPlayerCoverPeeking;  // 0x15d0
};

// src: PC_PDB_2019 0x140bd78c0
void VatsMenuObj::SetMenuState(MenuStateIndex aeState) {
  if (GetMenuState() == aeState)
    return;
  MemoryContextScope context(0x42);
  switch (GetMenuState()) {
  case MS_ENTER:
    GetGameState().ChangeState(MS_TARGET_SELECT);
    break;
  case MS_FREE_LOOK:
    VANS::SetShowEffect(false);
    // fall through
  case MS_TARGET_SELECT:
    bWantFreeLook = false;
    if (aeState != MS_TARGET_SELECT && aeState != MS_FREE_LOOK) {
      FUN_140be28b0(FXPartsA, 0.0f);
      TaskQueueInterface::GetSingleton()->QueueSetTimeSlowdown(0.0f, 0.0f);
      ImageSpaceModifierInstance::Stop(spMenuImagespace);
      ImageSpaceModifierInstanceForm::StopCrossFade(GetTransitionDuration());
    }
    break;
  }
  eStateIndex = aeState;
  const MenuStateData& rstateData = GetStateData();
  if (rstateData.IsTransition()) {
    fTransitionBeginTimeMult = DAT_1438457d0;
    fTransitionEndTimeMult = GetStateTimeMult(rstateData.GetNextState(), fTransitionBeginTimeMult);
  }
  SetTransitionDuration(rstateData.GetDuration());
  fTransitionElapsedSec = 0.0f;
  bCameraFocusedOnPart = false;
  if (static_cast<unsigned>(aeState - MS_ENTER) > MS_FREE_LOOK - MS_ENTER) {
    FUN_1404354d0(this);
    FUN_14034a990(this);
  } else {
    FUN_1404354a0(this);
    FUN_14034a970(this);
  }
  switch (GetMenuState()) {
  case MS_WAIT_WEAPON_SIGHTED:
    bPlayerCoverPeeking = PlayerCharacter::GetSingleton()->GetCoverData().IsPeeking();
    if ((PlayerCharacter::GetSingleton()->GetGunState() == 6 ||
         PlayerCharacter::GetSingleton()->GetGunState() == 8) &&
        !IsPlayerCoverPeeking())
      PlayerCharacter::GetSingleton()->PerformAction(0x6f, 0);
    else
      SetMenuState(MS_ENTER);
    break;
  case MS_ENTER: {
    spMenuImagespace = ImageSpaceModifierInstanceForm::TriggerCrossFade(DAT_1459dc440, GetTransitionDuration());
    if (spMenuImagespace)
      spMenuImagespace->SetFlag(8);
    const NiPointer<NiNode>& pcameraRoot = DAT_145aa4358;
    if (pcameraRoot->GetChildCount() > 0) {
      NiNode* pnode = static_cast<NiNode*>(pcameraRoot->GetChildAt(0));
      if (pnode) {
        NiPointer<NiNode> sproot(pnode);
        GetCamera().InitCameraRoot(sproot, pnode->GetWorldTranslate(), pnode->GetWorldRotate(),
                                   PlayerCamera::GetSingleton()->GetWorldFOV());
      }
    }
    GetSavedCameraState() = GetCamera().GetOutput();
    PlayerCamera::GetSingleton()->Get1stPersonCameraPosition(GetSavedCameraState().GetPosition());
    GetSavedCameraState().GetPosition() += PlayerCharacter::GetSingleton()->GetPosition();
    CollectTargets();
    if (GetTargetCount() && !HasSelectedTarget()) {
      const auto& forward = GetCamera().GetOutput().GetRotation().m_pEntry[1].v;
      NiPoint3 camVec(forward.x, forward.y, forward.z);
      NiPoint3 camPos(GetCamera().GetOutput().GetPosition());
      BSScrapArray<unsigned> prioritizedTargets(GetTargetCount());
      for (unsigned i = 0; i < prioritizedTargets.QAllocSize(); ++i)
        prioritizedTargets.Add(i);
      TargetPriorityClosure priority(this, camPos, camVec);
      prioritizedTargets.Sort(priority);
      SelectTarget(TargetsByHeadingA.Find(prioritizedTargets[0]));
    }
    GetGameState().Capture();
    GetGameState().ChangeState(MS_ENTER);
    UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QVignetteMenu(), UI_MESSAGE_SHOW);
    UIUtils::PlayMenuSound("UIVATSEnter");
    break;
  }
  case MS_TARGET_SELECT: {
    PlayerCamera::GetSingleton()->Get1stPersonCameraPosition(GetSavedCameraState().GetPosition());
    const NiPoint3& playerPosition = PlayerCharacter::GetSingleton()->GetPosition();
    GetSavedCameraState().GetPosition() += playerPosition;
    NiPointer<TESObjectREFR> sptarget;
    if (GetCurrentTarget(sptarget))
      GetCamera().ActivateState<VATSCamera::LookAtCameraState>(
          VATSCamera::LookAtCameraState::Data(sptarget, GetSavedCameraState()), fVATSTargetSelectSec.uValue.f);
    break;
  }
  case MS_FREE_LOOK: {
    VATSCamera::StateOutput freeLookState;
    freeLookState.Rotation = GetSavedCameraState().Rotation;
    freeLookState.Position = GetSavedCameraState().GetPosition();
    freeLookState.fFOV = NiMax(fVATSFreeLookFOVPercent.uValue.f * GetSavedCameraState().GetFOV(),
                               GetCamera().GetOutput().GetFOV());
    GetCamera().ActivateState<VATSCamera::ActorLookCameraState>(
        VATSCamera::ActorLookCameraState::Data(NiPointer<Actor>(PlayerCharacter::GetSingleton()),
                                               freeLookState),
        fVATSTargetSelectSec.uValue.f);
    if (!DAT_145a68fb8)
      CollectPotentialTargets(false);
    break;
  }
  case MS_PLAYBACK: {
    VATS::GetSingleton()->ClearCommandList();
    for (unsigned i = 0; i < GetQueuedActions().QSize(); ++i) {
      unsigned uiattack = 0xffffffff;
      ActionList& ractions = GetQueuedActions()[i];
      for (unsigned j = 0; j < ractions.QSize() && uiattack == 0xffffffff; ++j) {
        if (FUN_140699520(ractions[j].GetAction()))
          uiattack = j;
      }
      if (uiattack != 0xffffffff) {
        VATSCommandPtr spcommand(new VATSCommand);
        InitializeVATSPlaybackCommand(*spcommand, ractions[uiattack]);
        float fcostPerShot = spcommand->GetActionPointCost() / spcommand->GetFireShots();
        BGSObjectInstanceT<TESObjectWEAP> weapon(
            PlayerCharacter::GetSingleton()->Calls()->FUN_140dffd00(BGSEquipIndex::Default()));
        spcommand->SetFireShots(1);
        if (PlayerCharacter::GetSingleton()->GetCurrentAmmo(BGSEquipIndex::Default()) ||
            (IsMeleeAttacking() && weapon.GetObject() && weapon.IsAutomatic()))
          spcommand->SetFireShots(static_cast<unsigned char>(GetNumVATSRoundsToFire(weapon)));
        spcommand->SetFakeShotFrequency(spcommand->GetFireShots() == uVATSNumLongBurstShots.uValue.u
                                            ? fVATSLongBurstFakeShotFreq.uValue.f
                                            : 0.0f);
        spcommand->SetActionPointCost(spcommand->GetFireShots() * fcostPerShot);
        VATS::GetSingleton()->QueueAction(*spcommand);
      }
    }
    VATS::GetSingleton()->DestroyVATSLight();
    VATS::GetSingleton()->SetForce1stPerson(IsPlayerCoverPeeking());
    if (IsPlayerCoverPeeking())
      TaskQueueInterface::GetSingleton()->QueueCullPlayerGeometry(true, false);
    VATS::GetSingleton()->SetMode(VATS::VATS_MODE_PLAYBACK);
    ControlMap::GetSingleton()->PopInputContext(UserEvents::kVATS);
    ControlMap::GetSingleton()->PushInputContext(UserEvents::kVATSPlayback);
    NiPointer<NiAVObject> spinitialAimObj;
    AimObjClosure actionAimObjFunc = {&spinitialAimObj};
    ActionListFunctor functor(actionAimObjFunc);
    FUN_140be1660(&GetQueuedActions(), functor);
    VATS::AimActorAtObject(*PlayerCharacter::GetSingleton(), spinitialAimObj, false);
    GetQueuedActions().Clear();
    RefreshActions(false);
    Invoke("ShowPlaybackButtons", 0);
    TaskQueueInterface::GetSingleton()->QueueVATSEffectDisable();
    GetCamera().bUnknownA0 = false;
    PlayerCamera::GetSingleton()->SetEnabled(true);
    FUN_141b21ea0(DAT_1458d0780, GetInputLayer()->GetLayerIndex(), 2, false, 2);
    if (!IsPlayerCoverPeeking())
      PlayerCamera::GetSingleton()->StartVATSMode();
    break;
  }
  case MS_EXIT_TO_PLAYBACK_END:
  case MS_RESTORE:
    spPrevPlaybackCommand.Reset();
    RefreshActions(false);
    RefreshActionPointMeter();
    TaskQueueInterface::GetSingleton()->QueueVATSEffectDisable();
    TaskQueueInterface::GetSingleton()->QueueShow1stPerson(!GetGameState().bCullFirstPerson);
    UIUtils::PlayMenuSound("UIVATSExitSD");
    break;
  case MS_EXIT:
    GetCamera().SetCurrentState(0, 0.0f);
    GetGameState().ChangeState(MS_EXIT);
    FUN_140be7030(GetVATSCommandTargetEventSource()->GetSource(), VATSCommandTargetEvent());
    FUN_140be7330(GetVATSForcedEnemyHealthPercentEventSource()->GetSource(),
                  VATSForcedEnemyHealthPercentEvent());
    UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QVignetteMenu(), UI_MESSAGE_HIDE);
    UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QVATSMenu(), UI_MESSAGE_HIDE);
    TaskQueueInterface::GetSingleton()->QueueSetTimeSlowdown(0.0f, 0.0f);
    VANS::SetShowEffect(false);
    break;
  }
}
} // namespace VATSMenuPrivate
}   // namespace f4m_140bd78c0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
