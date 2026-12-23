#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiTransform.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
struct hknpBodyId {
  int value;
};
class hknpBody {
public:
  char transformAndShape[0x60];
  hknpBodyId m_id;
  char properties[0x2c];
};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
class hknpWorld {
public:
  char header[0x20];
  hknpBody *bodies;
  char simulation[0x690 - 0x28];
  hknpThreadSafetyCheck safety;
  struct ReadAccess {
    hknpThreadSafetyCheck &check;
    explicit ReadAccess(hknpThreadSafetyCheck &safetyCheck) : check(safetyCheck) {
      check.acquireReadAccess();
    }
    ~ReadAccess() { check.releaseReadAccess(); }
  };
  const hknpBody &getBody(hknpBodyId id) {
    ReadAccess access(safety);
    const hknpBody &body = bodies[id.value];
    return body;
  }
  const hkVector4f &getBodyLinearVelocity(hknpBodyId) const;
};
class hknpBSWorld : public hknpWorld {
public:
  void setBodyLinearVelocity(hknpBodyId, const hkVector4f &);
};
class bhkWorld {
public:
  char state[0x60];
  hkRefPtr<hknpBSWorld> spWorldNP;
};
class TESObjectCELL {
public:
  bhkWorld *GetbhkWorld() const;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class NiNode : public NiRefObject {
public:
  char state[0x70 - sizeof(NiRefObject)];
  NiTransform m_world;
};
template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

// The static lookup takes a handle and an output reference without a manager
// instance.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectHandle &aHandle,
                   NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    BSHandleRefObject *object = rEntry.spPointer;
    spSmartPointerOut = static_cast<TESObjectREFR *>(object);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class TESCamera {
public:
  bool GetCameraRoot(NiPointer<NiNode> &);
};
extern TESCamera *DAT_1458ceb28;
struct hknpBSMouseSpringAction {
  char action[24];
  hknpBodyId m_bodyId;
};
class bhkNPCollisionObject {
public:
  static bhkNPCollisionObject *Getbhk(const hknpBody &);
};
namespace TESHavokUtilities {
void SetPlayerGrabThrownObject(bhkNPCollisionObject *);
}
extern void FUN_141d6d890(const hknpBSWorld *);
extern void FUN_141d6d8b0(const hknpBSWorld *);
extern void FUN_141d6d8f0(const hknpBSWorld *);
extern __declspec(thread) bool DAT_146a8d539;
extern bool DAT_1437960d8;
extern float DAT_143796108, DAT_143796120, DAT_1437960f0, DAT_145ac7bec;
extern const NiPoint3 DAT_1438487b0, DAT_1438487c0;
struct WorldAccess {
  int mode;
  hknpBSWorld *world;
  WorldAccess(bhkWorld *p) : mode(1), world(0) {
    if (!DAT_146a8d539) {
      if (p) {
        world = p->spWorldNP.val();
        if (world)
          FUN_141d6d890(world);
      }
    } else {
      world = 0;
      mode = 2;
    }
  }
  ~WorldAccess() {
    if (world) {
      if (!mode)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};
typedef hkRefPtr<hknpBSMouseSpringAction> SpringPtr;
typedef BSTArray<SpringPtr, BSTArrayHeapAllocator> SpringArray;
struct SpringIterator {
  SpringPtr *p;
  SpringIterator(SpringPtr *ptr) : p(ptr) {}
  SpringPtr &operator*() const { return *p; }
  SpringIterator &operator++() {
    ++p;
    return *this;
  }
  bool operator!=(const SpringIterator &other) const { return p != other.p; }
};
inline SpringIterator begin(SpringArray &a) {
  SpringPtr *data = static_cast<SpringPtr *>(a.data);
  unsigned size = a.size;
  SpringPtr *p = 0;
  if (size)
    p = data;
  return p;
}
inline SpringIterator end(SpringArray &a) {
  return a.size ? static_cast<SpringPtr *>(a.data) + a.size : 0;
}
class PlayerCharacter : public Actor {
public:
  char playerState[0xb38 - sizeof(Actor)];
  BSTArray<SpringPtr, BSTArrayHeapAllocator> GrabSpringA;
  NiPoint3 GrabUserRotation;
  ObjectHandle hGrabbedObject;
  void DestroyMouseSprings();
  void ThrowGrabObject(float);
};
// src: PC_PDB_2019 0x140eadcd0
void PlayerCharacter::ThrowGrabObject(float aStrength) {
  ObjectHandle handle = hGrabbedObject;
  NiPointer<TESObjectREFR> spgrabObj;
  FUN_14000ac90(handle, spgrabObj);
  TESObjectREFR *grab = spgrabObj;
  if (!grab || !DAT_1437960d8)
    return;
  TESObjectCELL *cell = grab->pParentCell;
  bhkWorld *pphysicsWorld = cell ? cell->GetbhkWorld() : 0;
  WorldAccess access(pphysicsWorld);
  if (!pphysicsWorld)
    return;
  hknpBSWorld *world = pphysicsWorld->spWorldNP.val();
  if (world) {
    float speed = DAT_143796108 * aStrength;
    speed = (speed < DAT_143796120 ? speed : DAT_143796120) + DAT_1437960f0;
    NiPoint3 dir = DAT_1438487c0;
    NiPointer<NiNode> spcameraRoot;
    if (DAT_1458ceb28->GetCameraRoot(spcameraRoot)) {
      dir = spcameraRoot->m_world.m_Rotate * DAT_1438487b0;
    }
    hkVector4f throwLinVel;
    throwLinVel.m_quad.m128_f32[0] = dir.x * speed * DAT_145ac7bec;
    throwLinVel.m_quad.m128_f32[1] = dir.y * speed * DAT_145ac7bec;
    throwLinVel.m_quad.m128_f32[2] = dir.z * speed * DAT_145ac7bec;
    throwLinVel.m_quad.m128_f32[3] = 0;
    auto applyThrow = [&](const SpringPtr &spring) {
      const hknpBody &body = world->getBody(spring->m_bodyId);
      TESHavokUtilities::SetPlayerGrabThrownObject(
          bhkNPCollisionObject::Getbhk(body));
      hkVector4f velocity;
      velocity.setAdd(world->getBodyLinearVelocity(body.m_id), throwLinVel);
      world->setBodyLinearVelocity(body.m_id, velocity);
    };
    for (const SpringPtr &spring : GrabSpringA) {
      applyThrow(spring);
    }
    DestroyMouseSprings();
  }
}
