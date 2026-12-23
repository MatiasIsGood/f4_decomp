#define NIPOINT3_SPECIAL_MEMBERS
#include "TESForm.h"
namespace BSStringPool {
class Entry;
}
class BSFixedString {
public:
  BSStringPool::Entry *pData;
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
};
#include "NiPoint3.h"
#include <intrin.h>
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
  uint32_t uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class H> class BSPointerHandle : public H {};

template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(const typename Interface::HandleType &aHandle) {
    Interface::GetSmartPointer(aHandle, *this);
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

class bhkWorld;
class TESObjectCELL;
class NiAVObject {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void slot14();
  virtual void slot15();
  virtual void slot16();
  virtual void slot17();
  virtual void slot18();
  virtual void slot19();
  virtual void slot20();
  virtual void slot21();
  virtual void slot22();
  virtual void slot23();
  virtual void slot24();
  virtual void slot25();
  virtual void slot26();
  virtual void slot27();
  virtual void slot28();
  virtual void slot29();
  virtual void slot30();
  virtual void slot31();
  virtual void slot32();
  virtual void slot33();
  virtual void slot34();
  virtual void slot35();
  virtual void slot36();
  virtual void slot37();
  virtual void slot38();
  virtual void slot39();
  virtual void slot40();
  virtual void slot41();
  virtual void slot42();
  virtual void slot43();
  virtual void slot44();
  virtual void slot45();
  virtual NiAVObject *GetObjectByName(const BSFixedString &);
};
class NiNode : public NiAVObject {};
class bhkNPCollisionObject {
public:
  char collisionData[16];
  NiAVObject *sceneObject;
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x48 - 0x30];
  IAnimationGraphManagerHolder graphManager;
  char cellState[0xb8 - 0x50];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  virtual unsigned GetType() const;
  long refCount;
};
class PathingRequestFlyAction : public BSPathingRequest {
public:
  char requestData[0x164 - 0x10];
  ObjectHandle hTarget;
  char actionData[0x194 - 0x168];
  unsigned uiTargetCollisionGroup;
};
struct RequestPtr {
  BSPathingRequest *pObject;
  RequestPtr() : pObject(0) {}
  ~RequestPtr() {
    BSPathingRequest *p = pObject;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class TaskQueueInterface;
extern TaskQueueInterface *DAT_145ac64f0;
extern const float DAT_142c4caf0, DAT_14379b864;
extern const NiPoint3 DAT_145c08da0;
extern const BSFixedString DAT_1458d52a8;
extern bool FUN_140dae8e0(Actor const *self, void *aspRetPathingSolution);
extern unsigned int FUN_1407932a0();
extern class NiAVObject *FUN_140405e50(TESObjectREFR const *self);
extern class bhkNPCollisionObject *FUN_141d7f370(class NiAVObject *apObj);
extern class bhkWorld *FUN_1403b49a0(TESObjectCELL const *self);
extern class NiNode *FUN_140d6fe20(Actor *self, int aeLimb);
extern class bhkNPCollisionObject *FUN_141d8ce70(class NiAVObject *apObject);
extern bool FUN_140e03ea0(Actor *self);
extern void FUN_140e03e80(Actor *self, bool abFromScript);
extern void FUN_140d78330(Actor *self, class Actor *apAttacker, float afDamage,
                          bool abSendEvent, bool abRagdollInstant);
extern bool FUN_14081d3c0(IAnimationGraphManagerHolder const *self,
                          class BSFixedString const &arVariable,
                          class NiPoint3 &arOut);
extern void FUN_140d5a9a0(TaskQueueInterface *self, int aiConstraintType,
                          class TESObjectREFR *apRefA,
                          class TESObjectREFR *apRefB,
                          class NiAVObject *apAttachObjectA,
                          class NiAVObject *apAttachObjectB,
                          class NiPoint3 const &arLocalOffsetA,
                          class NiPoint3 const &arLocalOffsetB,
                          unsigned int auiOriginalCollisionGroupB,
                          float afDynamicMassScaleB, bool abAdd);
namespace FlightActionHelper {
bool ConfigureConstraint(Actor &arActor, const BSFixedString &arPayload,
                         bool abAdd);
}
// src: PC_PDB_2019 0x140f704b0
bool FlightActionHelper::ConfigureConstraint(Actor &arActor,
                                             const BSFixedString &arPayload,
                                             bool abAdd) {
  RequestPtr sprequest;
  FUN_140dae8e0(&arActor, &sprequest);
  if (sprequest.pObject && sprequest.pObject->GetType() == FUN_1407932a0()) {
    PathingRequestFlyAction *request =
        static_cast<PathingRequestFlyAction *>(sprequest.pObject);
    BSPointerHandleSmartPointer<RefManager> sptarget(request->hTarget);
    TESObjectREFR *target = sptarget;
    if (target) {
      NiAVObject *rootA = FUN_140405e50(&arActor);
      NiAVObject *rootB = FUN_140405e50(target);
      NiAVObject *attachA =
          rootA ? rootA->GetObjectByName(BSFixedString(arPayload)) : 0;
      bhkNPCollisionObject *collisionA = attachA ? FUN_141d7f370(attachA) : 0;
      bhkWorld *world =
          arActor.parentCell ? FUN_1403b49a0(arActor.parentCell) : 0;
      Actor *actorB =
          target->cFormType == 0x41 ? static_cast<Actor *>(target) : 0;
      NiAVObject *attachB = actorB ? FUN_140d6fe20(actorB, 4) : 0;
      bhkNPCollisionObject *collisionB = attachB ? FUN_141d7f370(attachB) : 0;
      if (!collisionB) {
        collisionB = rootB ? FUN_141d8ce70(rootB) : 0;
        attachB = collisionB ? collisionB->sceneObject : 0;
      }
      if (attachA && attachB && collisionA && collisionB && world) {
        if (abAdd && actorB) {
          if (FUN_140e03ea0(actorB))
            FUN_140e03e80(actorB, false);
          FUN_140d78330(actorB, &arActor, 0.f, true, true);
        }
        NiPoint3 constraintOffsetA(DAT_145c08da0.x, DAT_145c08da0.y,
                                   DAT_145c08da0.z);
        NiPoint3 constraintOffsetB(DAT_145c08da0.x, DAT_145c08da0.y,
                                   DAT_145c08da0.z);
        FUN_14081d3c0(&arActor.graphManager, DAT_1458d52a8, constraintOffsetA);
        FUN_140d5a9a0(DAT_145ac64f0, 0, &arActor, target, attachA, attachB,
                      constraintOffsetA, constraintOffsetB,
                      request->uiTargetCollisionGroup,
                      abAdd ? DAT_142c4caf0 : DAT_14379b864, abAdd);
      }
    }
  }
  return true;
}
