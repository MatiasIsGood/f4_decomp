#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <math.h>

class BSHandleRefObject : public NiRefObject {
public:
    void ReleaseHandle() {
        long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
        if (!(count & 0x3ff)) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xc0 - 0x30];
    NiPoint3 angle;
    unsigned angleAlignment;
    NiPoint3 location;
    TESBoundObject *pObjectReference;
};
class TESBoundObject : public TESForm {};
struct ActorState;
struct ActorStateMethods {
    void (*stateQueries[36])();
    int (*GetState)(ActorState *);
};
struct ActorState { ActorStateMethods *methods; };
class Actor : public TESObjectREFR {
public:
    char actorData[0x128 - sizeof(TESObjectREFR)];
    ActorState state;
};
class TESPackage;
class BSPathingAvoidNodeArray;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  void release() {
    if (m_pObject)
      m_pObject->ReleaseHandle();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->ReleaseHandle();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> RefManager;
class AIProcess {
    char processData[0xbc];
    RefHandle hTarget;
    void ProcessUseIdleMarker_High(Actor *, TESObjectREFR *);
};
extern unsigned DAT_1438cce04;
extern float DAT_143794c9c, DAT_14371c2d8, DAT_143794ca0;
extern void FUN_14000a8a0(unsigned *, TESObjectREFR *);
extern void FUN_140e2a2a0(AIProcess *, Actor *, const unsigned *);
extern bool FUN_140e6fe70(AIProcess *self, class Actor * apActor);
extern bool FUN_140daf860(Actor const *self);
extern void FUN_140e2a800(AIProcess *self, class Actor * apActor, int ainumb);
extern bool FUN_140daf800(Actor const *self);
extern class TESPackage * FUN_140e2a710(AIProcess *self);
extern float FUN_14040f6f0(TESObjectREFR const *self, class TESObjectREFR const * apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight);
extern float FUN_14071e690(TESPackage *self, class Actor * apMobileObject, bool abSecondLoc);
extern int FUN_140e3bae0(AIProcess *self, class Actor * apActor, float afDistanceSq, float afShortDistSq, float afLongDistSq, bool balarmcombat, bool abpuretravel);
extern void FUN_140e3bc40(AIProcess *self, class Actor * apActor, int emovemode, bool abCheckAlwaysRun);
extern bool FUN_140daea10(Actor *self, float afTargetAngle, float afAngleTolerance);
extern void FUN_140e457c0(AIProcess *self, class Actor * apForActor);
extern bool FUN_140dae5e0(Actor *self, class TESObjectREFR * apReference, float afTargetRadius, float afAngleTolerance, class BSPathingAvoidNodeArray * apAvoidNodes);

// src: PC_PDB_2019 0x140e5d180
void AIProcess::ProcessUseIdleMarker_High(Actor *apActor, TESObjectREFR *apRef)
{
    NiPointer<TESObjectREFR> sptarget;
    RefManager::GetSmartPointer(hTarget, sptarget);
    if (apRef) {
        unsigned handle;
        if (!(apRef->m_uiRefCount & 0x3ff)) handle = DAT_1438cce04;
        else FUN_14000a8a0(&handle, apRef);
        FUN_140e2a2a0(this, apActor, &handle);
        RefManager::GetSmartPointer(hTarget, sptarget);
    } else if (!sptarget) {
        FUN_140e6fe70(this, apActor);
        RefManager::GetSmartPointer(hTarget, sptarget);
        if (!sptarget || !sptarget->pObjectReference || sptarget->pObjectReference->cFormType != 49)
            goto done;
    }
    if (FUN_140daf860(apActor)) {
        FUN_140e2a800(this, apActor, -1);
    } else if (FUN_140daf800(apActor)) {
        TESPackage *package = FUN_140e2a710(this);
        float distanceSq = FUN_14040f6f0(apActor, apRef, false, false, true);
        int mode = 65;
        bool moving = distanceSq > 4096.0f;
        if (moving) {
            float radius = FUN_14071e690(package, apActor, false);
            radius *= radius;
            mode = FUN_140e3bae0(this, apActor, distanceSq, radius, radius * 4.0f, false, false);
        }
        FUN_140e3bc40(this, apActor, mode, moving);
    } else {
        NiPoint3 delta = sptarget->location - apActor->location;
        if (delta.x * delta.x + delta.y * delta.y > 100.0f || fabsf(delta.z) > 100.0f) {
            FUN_140dae5e0(apActor, sptarget, 10.0f, DAT_143794ca0 * DAT_14371c2d8, 0);
        } else {
            if (sptarget && !FUN_140daf860(apActor) && !apActor->state.methods->GetState(&apActor->state)) {
                float heading = sptarget->angle.z;
                float turn = heading - apActor->angle.z;
                if (turn != 0.0f) {
                    if (turn < 0.0f) turn = turn > -3.14159265f ? -turn : turn + DAT_143794c9c;
                    else if (turn > 3.14159265f) turn = DAT_143794c9c - turn;
                }
                if (fabsf(turn) > 0.1f) {
                    FUN_140daea10(apActor, heading, DAT_143794ca0 * DAT_14371c2d8);
                    goto done;
                }
            }
            FUN_140e457c0(this, apActor);
        }
    }
done:
    sptarget.release();
}
