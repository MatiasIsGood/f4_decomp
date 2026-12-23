// src/f4staging/f4blk_140630000_7_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "hkPlanarPrelude.h"

// @f4 0x140637ef0
#pragma push_macro("FOUR_SLOTS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("SIXTEEN_SLOTS")
namespace f4m_140637ef0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  char shapeAndMotion[0x48];
};
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &owner;
  Accessor(hknpThreadSafetyCheck &check) : owner(check) {
    owner.acquireReadAccess();
  }
  ~Accessor() { owner.releaseReadAccess(); }
};
struct hknpBodyManager {
  void *m_world;
  void *m_motionManager;
  hkArray<hknpBody> m_bodies;
  char managerState[0xa8];
  const hknpBody &getBody(hknpBodyId id) const {
    return m_bodies[int(id.value())];
  }
};
class hknpWorld {
public:
  const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.getBody(id);
    return body;
  }
  void getBodyAabb(hknpBodyId, hkAabb &) const;
  char worldHeader[16];
  hknpBodyManager m_bodyManager;
  char worldState[0x5b8];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};
class hknpBSWorld : public hknpWorld {};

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

class TESObjectCELL : public TESForm {
public:
  bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {};
#define FOUR_SLOTS(n) virtual void n##A(); virtual void n##B(); virtual void n##C(); virtual void n##D();
#define SIXTEEN_SLOTS(n) FOUR_SLOTS(n##A) FOUR_SLOTS(n##B) FOUR_SLOTS(n##C) FOUR_SLOTS(n##D)
class TESObjectREFR : public TESForm {
public:
  SIXTEEN_SLOTS(slot74)
  SIXTEEN_SLOTS(slot90) SIXTEEN_SLOTS(slot106) SIXTEEN_SLOTS(slot122)
      SIXTEEN_SLOTS(slot138) SIXTEEN_SLOTS(slot154) SIXTEEN_SLOTS(slot170)
          SIXTEEN_SLOTS(slot186) virtual void SetPosition(const NiPoint3 &,
                                                          bool);

  char handleAndEvents[0x98];
  TESObjectCELL *pParentCell;
  NiPoint3A angle, location;
};
class bhkCharacterController {
public:
  char controllerState[0x300];
  unsigned iFlags;
};
class Actor : public TESObjectREFR {
public:
  bhkCharacterController *GetCharController() const;
};
namespace TESHavokUtilities {
TESObjectREFR *FindBodyIdRef(const hknpBSWorld &, hknpBodyId);
}
class LoadedAreaBound : public NiRefObject {
protected:
  bool WarpPhysicsBody(const hknpBSWorld &, hknpBodyId,
                       hkLocalArray<hknpBodyId> &);
  void FindWarpLocation(TESObjectREFR *, const NiPoint3 &, NiPoint3 &,
                        const hkAabb &);
  void WarpBody(hknpBodyId &, hkArray<hknpBodyId> &);
};

// src: PC_PDB_2019 0x140637ef0
bool LoadedAreaBound::WarpPhysicsBody(
    const hknpBSWorld &arWorld, hknpBodyId aBodyId,
    hkLocalArray<hknpBodyId> &arWarpedBodiesA) {
  bool warped = false;
  const hknpBody &body = arWorld.getBody(aBodyId);
  if ((body.m_collisionFilterInfo & 0x7f) == 30) {
    TESObjectREFR *ref = TESHavokUtilities::FindBodyIdRef(arWorld, aBodyId);
    if (ref) {
      Actor *actor = ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0;
      if (actor && (!actor->pParentCell || !actor->pParentCell->TestFlag(13))) {
        hkAabb bodyAabb;
        arWorld.getBodyAabb(aBodyId, bodyAabb);
        NiPoint3 warpLocation;
        FindWarpLocation(actor, actor->location, warpLocation, bodyAabb);
        actor->SetPosition(warpLocation, true);
        if (actor->GetCharController())
          actor->GetCharController()->iFlags &= ~32u;
        arWarpedBodiesA.pushBack(aBodyId);
        warped = true;
      }
    }
  } else if (!(body.m_flags & 5)) {
    hkLocalArray<hknpBodyId> warpedBodyIDs(50);
    WarpBody(aBodyId, warpedBodyIDs);
    arWarpedBodiesA.append(warpedBodyIDs.begin(), warpedBodyIDs.getSize());
    warped = true;
  }
  return warped;
}
}   // namespace f4m_140637ef0
#pragma pop_macro("FOUR_SLOTS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("SIXTEEN_SLOTS")
