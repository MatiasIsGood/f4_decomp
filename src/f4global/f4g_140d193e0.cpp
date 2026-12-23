#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#define NIPOINT3A_SPECIAL_MEMBERS
#include "Actor.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <xmmintrin.h>

class TESObjectCELL;
class BipedAnim {
public:
  long refCount;
  ~BipedAnim();
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
class Actor;
class NiAVObject;
struct ActorMethods {
  void *before3D[140];
  NiAVObject *(*Get3D)(Actor *);
  void *beforeBiped[20];
  BipedAnim *const &(*GetBiped)(Actor *, bool);
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
template<class T> class NiPointer {
public:
    T* m_pObject;
};
template<> class NiPointer<Actor> {
public:
    Actor* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->BSHandleRefObject::DecRefCount();
    }
    NiPointer& operator=(Actor* actor) {
        Actor* previous = m_pObject;
        if (previous != actor) {
            if (actor) actor->BSHandleRefObject::IncRefCount();
            m_pObject = actor;
            if (previous) previous->BSHandleRefObject::DecRefCount();
        }
        return *this;
    }
    void Reset() {
        if (m_pObject) {
            NiPointer previous;
            previous.m_pObject = m_pObject;
            m_pObject = 0;
        }
    }
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// The handle resolver takes the handle by const reference and writes the smart pointer.
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle& handle, NiPointer<Actor>& smartPointerOut) {
    const unsigned bits = handle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        smartPointerOut = static_cast<Actor*>(entry.spPointer.m_pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (smartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
            smartPointerOut = 0;
    } else {
        smartPointerOut.Reset();
    }
    return smartPointerOut.m_pObject != 0;
}
class BGSFootstepSet;
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const { return current != other.current; }
};
struct FootstepArray : BSScrapArrayAllocator, BSTArrayBase {
  typedef BSTArrayIterator<BGSFootstepSet *> iterator;
  void Append(BGSFootstepSet *set) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> alloc(this);
    unsigned index = AddUninitialized(alloc, capacity, 8);
    if (index != -1)
      new (static_cast<BGSFootstepSet **>(data) + index) BGSFootstepSet *(set);
  }
};
class BGSDefaultObjectManager {
public:
  char defaultObjects[0xc8];
  BGSFootstepSet *footstepSet;
};
class BGSImpactDataSet;
class BGSImpactData : public TESForm {
public:
  char impactState[0x60];
  void *pSound2;
};
class BGSFootstep : public TESForm {
public:
  BSFixedString TagString;
  BGSImpactDataSet *pImpactSet;
  BGSImpactDataSet *GetImpactSet() const { return pImpactSet; }
};
class BGSMaterialType;
class TES;
extern TES *DAT_145aa4288;
extern Actor *DAT_145aa4388;
extern bool DAT_14378a828;
extern char DAT_145a73ab0;
class BGSImpactManager;
template <class T> class BSTEventSource;
struct BGSActorEvent {
  ActorHandle hActor;
};
struct BGSFootstepEvent : BGSActorEvent {
  BSFixedString Tag;
};
enum BSEventNotifyControl { kContinue };
class BGSImpactManager {
public:
  struct ImpactSoundData {
    const BGSImpactData &rImpactData;
    const NiPoint3 &rLocation;
    NiAVObject *object;
    void *sound1, *sound2;
    bool playSound1, playSound2, useNode;
    void *output;
  };
  struct ImpactSoundDebugData {};
  virtual BSEventNotifyControl ProcessEvent(const BGSFootstepEvent &,
                                            BSTEventSource<BGSFootstepEvent> *);
};
extern bool FUN_1400f73a0(TES *, TESObjectCELL *, bool);
extern void FUN_140d1bae0(const Actor &, unsigned &, NiPoint3 &);
extern BGSMaterialType *FUN_1404b3580(unsigned);
struct GatherFootsteps {
  FootstepArray *sets;
};
extern void FUN_140d1c3d0(BipedAnim *, const GatherFootsteps &);
extern BGSDefaultObjectManager &FUN_14006b2a0();
extern unsigned FUN_140d1ba00(const Actor &);
extern BGSFootstep *FUN_1404aa740(const BGSFootstepSet *, unsigned, const BSFixedString &);
extern BGSImpactData *FUN_1404acde0(BGSImpactDataSet *, const BGSMaterialType *);
extern bool FUN_140d19f20(BGSImpactManager *, BGSImpactManager::ImpactSoundData &,
                          const BGSImpactManager::ImpactSoundDebugData &);
extern void FUN_140d1b560(BGSImpactManager *, const BGSImpactData &, Actor &, const char *);
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);

// src: PC_PDB_2019 0x140d193e0
BSEventNotifyControl BGSImpactManager::ProcessEvent(const BGSFootstepEvent &aEvt,
                                                    BSTEventSource<BGSFootstepEvent> *) {
  NiPointer<Actor> spstepper;
  FUN_140023870(aEvt.hActor, spstepper);
  if (!spstepper.m_pObject)
    return kContinue;
  if (FUN_1400f73a0(DAT_145aa4288, spstepper.m_pObject->pParentCell, true)) {
    BipedAnim *biped = (*reinterpret_cast<ActorMethods **>(spstepper.m_pObject))->GetBiped(spstepper.m_pObject, false);
    if (biped)
      _InterlockedIncrement(&biped->refCount);
    __declspec(align(16)) NiPoint3A loc;
    loc = spstepper.m_pObject->data.Location;
    unsigned supportMatID = 0;
    FUN_140d1bae0(*spstepper.m_pObject, supportMatID, loc);
    BGSMaterialType *material = FUN_1404b3580(supportMatID);
    if (material && biped) {
      FootstepArray footstepSetA;
      FUN_141b10d00(&footstepSetA);
      GatherFootsteps gather = {&footstepSetA};
      FUN_140d1c3d0(biped, gather);
      if (!footstepSetA.size) {
        if (BGSFootstepSet *fallback = FUN_14006b2a0().footstepSet)
          footstepSetA.Append(fallback);
      }
      if (footstepSetA.size) {
        unsigned mode = FUN_140d1ba00(*spstepper.m_pObject);
        {
          typedef FootstepArray::iterator It;
          BGSFootstepSet **start = static_cast<BGSFootstepSet **>(footstepSetA.data);
          if (!footstepSetA.size)
            start = 0;
          It it(start);
          It end(!footstepSetA.size
                     ? 0
                     : static_cast<BGSFootstepSet **>(footstepSetA.data) + footstepSetA.size);
          for (; it != end; ++it) {
            BGSFootstepSet *footset = *it;
            BGSFootstep *foot = FUN_1404aa740(footset, mode, aEvt.Tag);
            BGSImpactDataSet *set = foot ? foot->GetImpactSet() : 0;
            if (!set)
              continue;
            BGSImpactData *impact = FUN_1404acde0(set, material);
            if (!impact)
              continue;
            if (DAT_14378a828) {
              bool player = spstepper.m_pObject == DAT_145aa4388;
              bool alternate = player && impact->pSound2;
              NiAVObject *node = player ? (*reinterpret_cast<ActorMethods **>(DAT_145aa4388))->Get3D(DAT_145aa4388) : 0;
              ImpactSoundData soundData = {
                  *impact, loc, node, 0, 0, !alternate, alternate, !player, player ? 0 : &DAT_145a73ab0};
              ImpactSoundDebugData debugData;
              FUN_140d19f20(this, soundData, debugData);
            }
            FUN_140d1b560(this, *impact, *spstepper.m_pObject, aEvt.Tag.QString());
          }
        }
      }
      if (footstepSetA.data) {
        footstepSetA.Deallocate();
        footstepSetA.size = 0;
      }
      FUN_141b10fc0(&footstepSetA);
    }
    if (biped && !_InterlockedDecrement(&biped->refCount)) {
      delete biped;
    }
  }
  return kContinue;
}
