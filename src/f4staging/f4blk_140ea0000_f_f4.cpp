// src/f4staging/f4blk_140ea0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x140eaff80
namespace f4m_140eaff80 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern __declspec(thread) bool DAT_146a8d539;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
struct hknpBodyId {
  unsigned value;
};
struct hknpCollisionFlags : hkFlags<void, int> {
  hknpCollisionFlags(int bits) : hkFlags<void, int>(bits) {}
};
class hknpAction : public hkReferencedObject {};
struct hknpBSMouseSpringAction : hknpAction {
  char actionState[8];
  hknpBodyId m_bodyId;
};
class hknpWorld {
public:
  enum RebuildCachesMode { RebuildCaches, KeepCaches };
  void disableBodyFlags(hknpBodyId, hknpCollisionFlags, RebuildCachesMode) throw();
};
class hknpBSWorld : public hknpWorld {};
class hknpActionManager {
public:
  hkResult removeAction(hknpAction *) throw();
};
struct bhkWorld {
  char state[96];
  hknpBSWorld *spWorldNP;
};
struct TESObjectCELL;
extern bhkWorld *FUN_1403b49a0(TESObjectCELL *);
extern void FUN_141d6d890(hknpBSWorld *) throw();
extern void FUN_141d6d8f0(hknpBSWorld *) throw();
extern void FUN_141d6d8b0(hknpBSWorld *) throw();
extern void FUN_141d6d330(hknpBSWorld *, hknpBodyId) throw();
extern hknpActionManager *FUN_141d6d880(hknpBSWorld *) throw();
struct WorldWriteLock {
  hknpBSWorld *world;
  int mode;
  WorldWriteLock(hknpBSWorld *active) : world(active), mode(1) {
    if (!DAT_146a8d539) {
      if (world)
        FUN_141d6d890(world);
    } else {
      world = 0;
      mode = 2;
    }
  }
  ~WorldWriteLock() {
    if (world) {
      if (mode == 0)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};
struct SpringArray : BSTArrayHeapAllocator, BSTArrayBase {
  hknpBSMouseSpringAction *&operator[](unsigned index) {
    return static_cast<hknpBSMouseSpringAction **>(data)[index];
  }
  __forceinline void clear() {
    hknpBSMouseSpringAction **springs = static_cast<hknpBSMouseSpringAction **>(data);
    if (springs) {
      unsigned n = size;
      if (n) {
        size_t remaining = n;
        do {
          if (*springs)
            (*springs)->removeReference();
          *springs++ = 0;
        } while (--remaining);
      }
      Deallocate();
      size = 0;
    }
  }
};
struct BSHandleRefObject : NiRefObject {
  void Release() {
    long n = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(n & 0x3ff))
      DeleteThis();
  }
};
struct TESObjectREFR {
  struct Interface {
    void *formMethods[51];
    void *(*IsReference)(TESObjectREFR *);
  } *functions;
  char formData[24];
  BSHandleRefObject refObject;
};
struct RefPtr {
  TESObjectREFR *ptr;
  RefPtr() : ptr(0) {}
  ~RefPtr() {
    if (ptr)
      ptr->refObject.Release();
  }
};
struct PlayerCharacter {
  char actorState[184];
  TESObjectCELL *parentCell;
  char playerState[0xb38 - 0xc0];
  SpringArray GrabSpringA;
  NiPoint3 GrabUserRotation;
  unsigned hGrabbedObject;
  float fGrabObjectWeight;
  char grabState[0xce8 - 0xb64];
  unsigned grabType;
  void DestroyMouseSprings();
};
struct PickRefStateChangedEvent {
  bool changed, success;
  PickRefStateChangedEvent(bool value) : changed(value), success(true) {}
};
struct EventSource {
  char globalState[16];
  char listeners;
};
struct GlobalEvents {
  char eventState[16];
  char shutdown;
};
extern GlobalEvents *DAT_1458cec18;
extern EventSource *DAT_1458d42c0;
extern EventSource DAT_1458d42d0;
extern unsigned DAT_1438cce04;
extern void FUN_140eb3540(PlayerCharacter *, int, TESObjectREFR *) throw();
extern bool FUN_14000ab60(const unsigned &, RefPtr &) throw();
extern void FUN_140435fb0(const RefPtr &, bool) throw();
extern EventSource *FUN_1401636d0(EventSource *, void *) throw();
extern void FUN_140164320(void *, const PickRefStateChangedEvent &) throw();
extern void FUN_140db7dd0(PlayerCharacter *) throw();

inline void NotifyPickChanged(const PickRefStateChangedEvent &event) {
  if (!DAT_1458d42c0)
    DAT_1458d42c0 = FUN_1401636d0(&DAT_1458d42d0, &DAT_1458cec18->shutdown);
  FUN_140164320(&DAT_1458d42c0->listeners, event);
}
// src: PC_PDB_2019 0x140eaff80
void PlayerCharacter::DestroyMouseSprings() {
  MemoryContext context(52);
  if (parentCell) {
    hknpBSWorld *world = FUN_1403b49a0(parentCell)->spWorldNP;
    WorldWriteLock lock(world);
    for (unsigned i = 0; i < GrabSpringA.size; ++i) {
      if (GrabSpringA[i] && GrabSpringA[i]->m_bodyId.value != 0x7fffffff) {
        FUN_141d6d330(world, GrabSpringA[i]->m_bodyId);
        hknpBSMouseSpringAction *spring = GrabSpringA[i];
        FUN_141d6d880(world)->removeAction(spring);
        world->disableBodyFlags(GrabSpringA[i]->m_bodyId, 0x08000000, hknpWorld::KeepCaches);
      }
    }
  }
  GrabSpringA.clear();
  FUN_140eb3540(this, 4, 0);
  grabType = 0;
  fGrabObjectWeight = 0;
  RefPtr spgrab;
  FUN_14000ab60(hGrabbedObject, spgrab);
  if (spgrab.ptr && spgrab.ptr->functions->IsReference(spgrab.ptr))
    FUN_140435fb0(spgrab, false);
  hGrabbedObject = DAT_1438cce04;
  NotifyPickChanged(PickRefStateChangedEvent(true));
  FUN_140db7dd0(this);
}
}   // namespace f4m_140eaff80
