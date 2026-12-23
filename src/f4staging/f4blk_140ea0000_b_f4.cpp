// src/f4staging/f4blk_140ea0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140eab920
namespace f4m_140eab920 {
class BGSLoadFormBuffer;
class ActorValueInfo;
class Actor;

class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(unsigned int formID);

private:
    unsigned char formData[0x20 - sizeof(void*)];
};

class TESPackage : public TESForm {};
class DialoguePackage : public TESPackage {};

class BGSSaveLoadGame {
public:
    unsigned int GetChangedFormID(unsigned int formID) const;
};

extern BGSSaveLoadGame* DAT_145a73360;
extern SettingT<GameSettingCollection> fMagicTelekinesisBaseDistance;
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;

class BGSEntryPoint {
public:
    enum ENTRY_POINT { kModTelekinesisDistance = 23 };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    unsigned char beforeTelekinesis[0x258];
    ActorValueInfo* telekinesis;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& actorValue) const;
};

class TESObjectREFRStorage : public TESForm, public BSHandleRefObject {
    unsigned char beforeActorValueOwner[0x58 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
};

class TESObjectREFR : public TESObjectREFRStorage, public ActorValueOwner {
    unsigned char remainingReferenceData[0x110 - 0x60];
};

template <class T>
class NiPointer {
public:
    NiPointer() : value(nullptr) {}
    ~NiPointer()
    {
        if (value)
            value->DecRefCount();
    }
    T* operator->() const { return value; }

private:
    T* value;
};

enum FLY_STATE { kHovering = 2 };

class Actor : public TESObjectREFR {
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* loadBuffer);
    bool GetMount(NiPointer<Actor>& mount) const;
    FLY_STATE GetFlyState() const { return static_cast<FLY_STATE>((stateFlags >> 14) & 7); }

private:
    unsigned char beforeStateFlags[0x130 - sizeof(TESObjectREFR)];
    unsigned int stateFlags;
};

union LoadedDialoguePackage {
    unsigned int formID;
    DialoguePackage* package;
};

class PlayerCharacter : public Actor {
public:
    void InitLoadGame(BGSLoadFormBuffer* loadBuffer) override;

private:
    unsigned char beforeDialoguePackages[0x9f8 - sizeof(Actor)];
    LoadedDialoguePackage dialoguePackage;
    LoadedDialoguePackage queuedDialoguePackage;
    unsigned char beforeTelekinesisDistance[0xcd4 - 0xa08];
    float telekinesisDistance;
    unsigned char beforePlayerFlags[0xe00 - 0xcd8];
    bool : 4;
    bool wasOnHoveringMount : 1;
};

// src: PC_PDB_2019 0x140eab920
void PlayerCharacter::InitLoadGame(BGSLoadFormBuffer* loadBuffer)
{
    Actor::InitLoadGame(loadBuffer);
    dialoguePackage.package = dynamic_cast<DialoguePackage*>(TESForm::GetFormByNumericID(
        DAT_145a73360->GetChangedFormID(dialoguePackage.formID)));
    queuedDialoguePackage.package = dynamic_cast<DialoguePackage*>(TESForm::GetFormByNumericID(
        DAT_145a73360->GetChangedFormID(queuedDialoguePackage.formID)));

    const ActorValueInfo& telekinesis = *ActorValue::QInstance().telekinesis;
    const ActorValueOwner& values = *this;
    if (values.GetActorValue(telekinesis) > 0.0f) {
        telekinesisDistance = fMagicTelekinesisBaseDistance.uValue.f;
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModTelekinesisDistance, this, &telekinesisDistance);
        telekinesisDistance *= fMagicUnitsPerFoot.uValue.f;
    } else {
        telekinesisDistance = 0.0f;
    }

    NiPointer<Actor> mount;
    wasOnHoveringMount = GetMount(mount) && mount->GetFlyState() == kHovering;
}
}   // namespace f4m_140eab920

// @f4 0x140eabaa0
namespace f4m_140eabaa0 {
class AIProcess;
class Actor;
class BGSInstancedQuestObjective;
class BGSLoadFormBuffer;
class BGSLocation;
class BSFixedString;
class BSSceneGraph;
class ExtraDataList;
class ExtraDismemberedLimbs;
class NiAVObject;
class NiCamera;
class NiPoint3;
class PlayerCamera;
class PlayerCharacter;
class TESObjectREFR;
class UIMessageQueue;
extern void FUN_140da0660(Actor *self,
                          class BGSLoadFormBuffer *apLoadGameBuffer);
extern void FUN_1403f85b0(TESObjectREFR *self, float afNewscale);
extern void FUN_140e9e4d0(PlayerCharacter *self);
extern bool FUN_14124e7f0(PlayerCamera const *self, unsigned int auiState);
extern void FUN_141249a10(PlayerCamera *self);
extern bool FUN_140eaea50(PlayerCharacter *self, class TESObjectREFR *apObject,
                          int aeGrabType, float afHoldDistance,
                          class NiAVObject *apFuzzyAVObject,
                          class NiPoint3 const &arPickContactPoint);
extern void FUN_140ea0b10(PlayerCharacter *self);
extern void FUN_140eb76e0(PlayerCharacter *self);
extern void FUN_1405684d0(BGSInstancedQuestObjective *self);
extern void FUN_140efbcc0(PlayerCharacter *self, float afDelta);
extern void FUN_140e74920(AIProcess *self, int aeFlag);
extern float FUN_140d7a290(Actor const *self);
extern void FUN_140c8e980(float afHealthPct);
extern bool FUN_140e0f2c0(Actor const *self, void *arspMount);
extern bool FUN_140e0f600(Actor *self, int aeExitType);
extern class BGSLocation *FUN_14040eff0(TESObjectREFR const *self);
extern void FUN_140db5e40(class Actor &arMount, class TESObjectREFR &arMarker);
extern float FUN_14124d1b0(PlayerCamera const *self);
extern void FUN_1428201f0(class BSSceneGraph *apSceneGraph, float afFOV,
                          bool abForce, class NiCamera *apCamera,
                          bool abSetLODMult);
extern class BSFixedString const &FUN_14204c1b0();
extern void FUN_14204cb90(UIMessageQueue *self,
                          class BSFixedString const &arMenu, int aeType);
extern void FUN_140cc1b90(bool abEnable, bool abPlayOnOffSound);
extern void FUN_140eb9410(PlayerCharacter *self, bool abShow,
                          bool abSkipEffects);
extern bool FUN_1409cc980(class Actor const &arActor);
extern void FUN_140ea7410(PlayerCharacter *self);
extern void FUN_140ec4a10();
extern void FUN_140eabf20(PlayerCharacter *self);
extern void FUN_140e3b0d0(AIProcess *self, int aeType);
extern class ExtraDismemberedLimbs *FUN_1400971c0(ExtraDataList *self);
extern void FUN_1400971d0(ExtraDataList *self);

class BGSLoadFormBuffer {
public:
  char pad[0x40];
  unsigned changeFlags;
  bool TestFlag(unsigned bit) const { return ((changeFlags >> bit) & 1) != 0; }
};
class TESQuest {
public:
  char pad[0x50];
  unsigned currentInstanceID;
};
struct BGSQuestObjective {
  void *text;
  TESQuest *pOwner;
};
class BGSInstancedQuestObjective {
public:
  BGSQuestObjective *Objective;
  unsigned InstanceID, eState;
};
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> Iterator;
  Iterator begin() const {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(data);
    return Iterator(first);
  }
  Iterator end() const {
    T *last;
    if (!size)
      last = nullptr;
    else
      last = static_cast<T *>(data) + size;
    return Iterator(last);
  }
};
typedef BSTArray<BGSInstancedQuestObjective> ObjectiveArray;
struct ActorMethods {
  void *pad[0x600 / 8];
  bool (*IsDead)(Actor *, bool);
  void *pad608[(0x8d8 - 0x608) / 8];
  void (*CheckTempModifiers)(Actor *);
};
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void DecRefCount() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char pad08[0x20 - 8];
  ActorMethods *Methods() { return *reinterpret_cast<ActorMethods **>(this); }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0x100 - 0x30];
  ExtraDataList *extraList;
  unsigned short usRefScale;
  char pad10a[0x110 - 0x10a];
};
class Actor : public TESObjectREFR {
public:
  char pad110[0x134 - 0x110];
  unsigned stateFlags;
  char pad138[0x300 - 0x138];
  AIProcess *pCurrentProcess;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &src) : ptr(src.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    RefrHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
class BGSLocation {
public:
  char pad[0x50];
  BGSLocation *parentLocation;
  char pad58[0x7c - 0x58];
  RefrHandle horseMarker;
};
extern unsigned DAT_1438cce04;
extern const float DAT_142c4b198, DAT_142c4b1f0;
extern float DAT_14372a770, DAT_143795a00, DAT_143795ca8;
extern bool DAT_143796168, DAT_145ac7bb7, DAT_145ac7baa, DAT_145ac7ba9;
extern NiPoint3 DAT_145c08da0;
extern BSSceneGraph *DAT_145aa4358;
extern UIMessageQueue *DAT_1458d0ac8;
extern PlayerCamera *DAT_1458ceb28;
struct SaveLoadState {
  char pad[0x360];
  unsigned flags;
  bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
extern SaveLoadState *DAT_145a73360;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class PlayerCharacter : public Actor {
public:
  char pad308[0x7d8 - 0x308];
  ObjectiveArray listObjectives;
  char pad7f0[0xb1c - 0x7f0];
  ActorHandle hActorDoingPlayerCommand;
  char padb20[0xb5c - 0xb20];
  RefrHandle hGrabbedObject;
  float fGrabObjectWeight, fGrabDistance;
  char padb68[0xc48 - 0xb68];
  float dropAngleMod, lastDropAngleMod;
  char padc50[0xcc0 - 0xc50];
  float drawSheatheSafetyTimer;
  char padcc4[0xce8 - 0xcc4];
  int grabType;
  char padcec[0xdfd - 0xcec];
  unsigned char forceQuestTargetRepath : 1;
  unsigned char : 1;
  unsigned char isSleeping : 1;
  unsigned char : 5;
  unsigned char : 4;
  unsigned char is3rdPersonModelShown : 1;
  void UpdateFreeCamera(float afDelta, bool abFreezeTime);
  Actor *GetActorDoingPlayerCommand() {
    NiPointer<Actor> actor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        hActorDoingPlayerCommand, actor);
    return actor.ptr;
  }
  virtual void FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
};

struct CameraState {
  char pad[0x20];
  unsigned id;
};
class PlayerCamera {
public:
  char pad[0x28];
  CameraState *currentState;
};
class AIProcess {
public:
  char pad[0x20];
  void *high;
};
extern PlayerCharacter *DAT_145aa4388;
extern void FUN_140e37930(AIProcess *, Actor *);
extern void FUN_140e2a670(AIProcess *, Actor &);
extern void *FUN_140e72bb0(AIProcess *);
extern void FUN_140e72c50(AIProcess *, Actor &);
extern void FUN_140ea1240(PlayerCharacter *);
extern void FUN_1403edee0(TESObjectREFR *, bool);
extern void FUN_140d7b020(Actor *, float);
extern void FUN_140e38070(AIProcess *);
extern void FUN_140e76a60(AIProcess *, Actor *, bool);
struct EquippedItemUpdate {
  float &delta;
  PlayerCharacter *player;
};
struct EquippedItemCallback {
  const EquippedItemUpdate &visit;
};
struct EquippedItemFilter {
  const EquippedItemCallback &callback;
};
extern void FUN_140ecf980(AIProcess *, unsigned char,
                          const EquippedItemFilter &);
inline void PlayerCharacter::UpdateFreeCamera(float afDelta,
                                              bool abFreezeTime) {
  MemoryContext context(0x66);
  lastDropAngleMod = dropAngleMod = 0.0f;
  FUN_141249a10(DAT_1458ceb28);
  if (!abFreezeTime) {
    if (DAT_1458ceb28->currentState && DAT_1458ceb28->currentState->id >= 8)
      FUN_140e37930(pCurrentProcess, this);
    if (DAT_145aa4388->pCurrentProcess->high)
      FUN_140e2a670(DAT_145aa4388->pCurrentProcess, *DAT_145aa4388);
    if (FUN_140e72bb0(DAT_145aa4388->pCurrentProcess))
      FUN_140e72c50(DAT_145aa4388->pCurrentProcess, *DAT_145aa4388);
    if (isSleeping)
      FUN_140ea1240(this);
    FUN_1403edee0(this, false);
    FUN_140d7b020(this, afDelta);
    EquippedItemUpdate visitor = {afDelta, this};
    EquippedItemCallback callback = {visitor};
    EquippedItemFilter filter = {callback};
    FUN_140ecf980(pCurrentProcess, 0x2b, filter);
    FUN_140e38070(pCurrentProcess);
    FUN_140e76a60(pCurrentProcess, this, false);
  }
}
// src: PC_PDB_2019 0x140eabaa0
void PlayerCharacter::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  FUN_140da0660(this, apLoadGameBuffer);
  if (apLoadGameBuffer->TestFlag(4))
    FUN_1403f85b0(this, usRefScale * DAT_142c4b198);
  FUN_140e9e4d0(this);
  if (FUN_14124e7f0(DAT_1458ceb28, 3)) {
    UpdateFreeCamera(0.0f, true);
  }
  NiPointer<TESObjectREFR> spgrab;
  BSPointerHandleManagerInterface<
      TESObjectREFR, HandleManager>::GetSmartPointer(hGrabbedObject, spgrab);
  if (spgrab.ptr && grabType != 2)
    FUN_140eaea50(this, spgrab.ptr, grabType, fGrabDistance, 0, DAT_145c08da0);
  FUN_140ea0b10(this);
  FUN_140eb76e0(this);
  for (auto &objective : listObjectives) {
    if (objective.Objective->pOwner->currentInstanceID ==
        objective.InstanceID) {
      FUN_1405684d0(&objective);
      objective.InstanceID = objective.Objective->pOwner->currentInstanceID;
    }
  }
  forceQuestTargetRepath = true;
  FUN_140efbcc0(this, 0.0f);
  Methods()->CheckTempModifiers(this);
  FUN_140e74920(pCurrentProcess, 1);
  float health = FUN_140d7a290(this);
  FUN_140c8e980(health);
  bool lowHealth = DAT_143796168 && !(health > DAT_14372a770);
  if (lowHealth != DAT_145ac7bb7) {
    DAT_145ac7bb7 = lowHealth;
    if (lowHealth)
      DAT_143795a00 = DAT_142c4b1f0;
  }
  unsigned state = (stateFlags >> 1) & 7;
  if (state == 2 || state == 5)
    drawSheatheSafetyTimer = DAT_143795ca8;
  if (DAT_145a73360->TestFlag(6)) {
    NiPointer<Actor> spmount;
    if (FUN_140e0f2c0(this, &spmount)) {
      FUN_140e0f600(this, 1);
      NiPointer<TESObjectREFR> spmountmarker;
      auto loc = FUN_14040eff0(this);
      while (loc && loc->horseMarker.value == DAT_1438cce04)
        loc = loc->parentLocation;
      if (loc) {
        const RefrHandle handle = loc->horseMarker;
        BSPointerHandleManagerInterface<
            TESObjectREFR, HandleManager>::GetSmartPointer(handle,
                                                           spmountmarker);
      }
      if (spmountmarker.ptr)
        FUN_140db5e40(*spmount.ptr, *spmountmarker.ptr);
    }
  }
  BSSceneGraph *graph = DAT_145aa4358;
  FUN_1428201f0(graph, FUN_14124d1b0(DAT_1458ceb28), true, 0, false);
  UIMessageQueue *queue = DAT_1458d0ac8;
  FUN_14204cb90(queue, FUN_14204c1b0(), 4);
  if (DAT_145ac7baa) {
    FUN_140cc1b90(true, false);
    DAT_145ac7baa = false;
  }
  if (DAT_145ac7ba9) {
    FUN_140eb9410(this, true, false);
    DAT_145ac7ba9 = false;
  }
  if (FUN_1409cc980(*this) && !is3rdPersonModelShown)
    FUN_140ea7410(this);
  FUN_140ec4a10();
  FUN_140eabf20(this);
  if (!GetActorDoingPlayerCommand())
    FUN_140e3b0d0(pCurrentProcess, 0);
  if (FUN_1400971c0(extraList) && !Methods()->IsDead(this, false))
    FUN_1400971d0(extraList);
}
}   // namespace f4m_140eabaa0
