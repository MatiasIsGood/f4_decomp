// src/f4staging/f4blk_140630000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "hkPlanarPrelude.h"

// @f4 0x140637bd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_140637bd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};

struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags;
  char collisionAndShape[0x28];
  unsigned m_broadPhaseId;
  char properties[0x20];
};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
class bhkWorld;
class hknpWorld {
public:
  char header[0x10];
  struct BodyManager {
    void *m_world;
    void *m_motionManager;
    hkArray<hknpBody> m_bodies;
    char tables[0x40];
    int m_peakBodyIndex;
    struct BodyIterator {
      const hknpWorld &world;
      int index;
      BodyIterator(const hknpWorld &w) : world(w), index(0) { next(); }
      void next() {
        while (++index <= world.m_bodyManager.m_peakBodyIndex) {
          if (world.m_bodyManager.m_bodies[index].m_flags & 3)
            return;
        }
        index = -1;
      }
    };
  } m_bodyManager;
  char simulationState[0x690 - 0x78];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  BodyManager::BodyIterator getBodyIterator() {
    struct ReadAccess {
      hknpThreadSafetyCheck &check;
      ReadAccess(hknpThreadSafetyCheck &c) : check(c) {
        check.acquireReadAccess();
      }
      ~ReadAccess() { check.releaseReadAccess(); }
    } guard(m_threadSafetyCheck);
    return BodyManager::BodyIterator(*this);
  }
  void getBodyAabb(hknpBodyId, hkAabb &) const;
};
class hknpBSWorld : public hknpWorld {
public:
  char worldState[0x6d0 - 0x698];
  bhkWorld *m_userData;
};
extern __declspec(thread) bool DAT_146a8d539;
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *world;
};

extern void FUN_141d6d890(hknpBSWorld const *self);
extern void FUN_141d6d8f0(hknpBSWorld const *self);
extern void FUN_141d6d8b0(hknpBSWorld const *self);

struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) : mode(Write) {
    if (!DAT_146a8d539) {
      world = owner ? owner->world : 0;
      if (world)
        FUN_141d6d890(world);
    } else {
      mode = None;
      world = 0;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};

template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline explicit hkLocalArray(int capacity)
      : m_initialCapacity(capacity) {
    this->m_data = hkAllocateStack<T>(capacity);
    m_localMemory = this->m_data;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
  T *m_localMemory;
  int m_initialCapacity;
};

class NiAVObject;
class TESObjectCELL;
namespace bhkUtilFunctions {
NiAVObject *GetAVObjectFromBodyID(const hknpBSWorld &, hknpBodyId);
}
class LoadedAreaBound : public NiRefObject {
protected:
  hkAabb LoadedBounds;
  TESObjectCELL *pCurrentCell;
  hknpBSWorld *pWorld;
  bool bRecomputeBounds;
  bool WarpPhysicsBody(const hknpBSWorld &, hknpBodyId,
                       hkLocalArray<hknpBodyId> &);
  void WarpBodiesNotOverlappingBound(const hkAabb &boundAABB) throw();
};
// src: PC_PDB_2019 0x140637bd0
void LoadedAreaBound::WarpBodiesNotOverlappingBound(
    const hkAabb &boundAABB) throw() {
  WorldLock lock(pWorld ? pWorld->m_userData : 0);
  hkLocalArray<hknpBodyId> warpedBodiesA(50);
  for (hknpWorld::BodyManager::BodyIterator it = pWorld->getBodyIterator();
       it.index != -1; it.next()) {
    const int index = it.index;
    hknpBodyId id;
    id.m_value = index;
    if (it.world.m_bodyManager.m_bodies[index].m_broadPhaseId + 1u != 0 &&
        warpedBodiesA.indexOf(id) == -1) {
      hkAabb bodyAabb;
      pWorld->getBodyAabb(id, bodyAabb);
      if (!boundAABB.contains(bodyAabb) && !boundAABB.overlaps(bodyAabb) &&
          bhkUtilFunctions::GetAVObjectFromBodyID(*pWorld, id))
        WarpPhysicsBody(*pWorld, id, warpedBodiesA);
    }
  }
}
}   // namespace f4m_140637bd0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
