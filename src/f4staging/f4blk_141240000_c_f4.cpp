// src/f4staging/f4blk_141240000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14124caa0
#pragma push_macro("g_vectorfConstants")
namespace f4m_14124caa0 {
#define g_vectorfConstants DAT_143828450


extern __declspec(thread) bool DAT_146a8d539; // thread is inside a physics step

class hknpThreadSafetyCheck {
public:
  void acquireWriteAccess() throw();
  void releaseWriteAccess() throw();
  void acquireReadAccess() throw();
  void releaseReadAccess() throw();
};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdTag> {
  hknpBodyId() {}
  explicit hknpBodyId(int v) : hkHandle(v) {}
};
struct hknpBodyCinfo;
struct hknpMotionId;
struct hknpMotionCinfo;
class hknpWorld : public hkReferencedObject {
public:
  char bodyManager[0x690 - sizeof(hkReferencedObject)];
  hknpThreadSafetyCheck check;
  enum AdditionMode { AddNow = 1 };
  enum AdditionFlagsEnum { NoFlags = 0 };
  hknpMotionId createMotion(const hknpMotionCinfo &) throw();
  hknpBodyId FUN_1414bd9d0(const hknpBodyCinfo &, AdditionMode,
                           unsigned char) throw();
  __forceinline hknpBodyId createBody(const hknpBodyCinfo &,
                                      const hknpMotionCinfo &) throw();
};
class hknpBSWorld : public hknpWorld {};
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
      world = 0;
      mode = None;
    }
  }
  WorldLock(hknpBSWorld *p) : mode(Write) {
    if (!DAT_146a8d539) {
      world = p;
      if (world)
        FUN_141d6d890(world);
    } else {
      world = 0;
      mode = None;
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

class hknpShape : public hkReferencedObject {
public:
  enum ScaleMode { SCALE_SURFACE, SCALE_VERTICES };
};
struct hknpBodyQualityIdDiscriminant;
struct hknpBodyQualityId
    : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant> {
  hknpBodyQualityId() {}
  explicit hknpBodyQualityId(int value)
      : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant>(value) {}
};
struct hknpMaterialIdDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> {
  hknpMaterialId() {}
  explicit hknpMaterialId(int value)
      : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>(value) {}
};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {
  hknpMotionId() {}
  explicit hknpMotionId(int value)
      : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
  static hknpMotionId invalid() { return hknpMotionId(InvalidValue); }
};

enum hknpBodyFlags { HKNP_BODY_FLAG_BOUND = 0x10 };

struct hknpBodyCinfo {
  hknpBodyCinfo() throw();

  const hknpShape *m_shape;
  hkUint32 m_reservedBodyId;
  hknpMotionId m_motionId;
  hknpBodyQualityId m_qualityId;
  hknpMaterialId m_materialId;
  hkUint32 m_collisionFilterInfo;
  hkFlags<hknpBodyFlags, hkUint32> m_flags;
  hkReal m_collisionLookAheadDistance;
  hkStringPtr m_name;
  hkUlong m_userData;
  hkVector4f m_position;
  hkVector4f m_orientation;
  hkUint8 m_spuFlags;
  hkRefPtr<hkReferencedObject> m_localFrame;
};

struct hknpMotionPropertiesId
    : hkHandle<hkUint16, 0xffff, struct MotionPropertiesTag> {
  explicit hknpMotionPropertiesId(int id)
      : hkHandle<hkUint16, 0xffff, MotionPropertiesTag>(id) {}
};
struct hknpMotionCinfo {
public:
  hknpMotionPropertiesId m_motionPropertiesId;
  hkBool m_enableDeactivation;
  float m_inverseMass, m_massFactor, m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  hkVector4f m_inverseInertiaLocal, m_centerOfMassWorld;
  hkQuaternionf m_orientation;
  hkVector4f m_linearVelocity, m_angularVelocity;
  hknpMotionCinfo() throw();
  void initializeWithMass(const hknpBodyCinfo *, int, float) throw();
};

class hknpSphereShape : public hknpShape {};
class TESObjectCELL;
class PlayerCamera;
extern bhkWorld *FUN_1403b49a0(TESObjectCELL *) throw();
extern void FUN_1414be860(hknpWorld *, const hknpBodyId *, int, int) throw();
extern hknpSphereShape *FUN_141578260(const hkVector4f &, float) throw();
extern void FUN_141723070(hknpMotionCinfo *, const hknpBodyCinfo *,
                          int) throw();

extern void FUN_1414b6050(hknpWorld *, hknpBodyId, bool) throw();
extern void FUN_141d6d330(hknpBSWorld *, hknpBodyId) throw();
extern void FUN_14124d000(PlayerCamera *) throw();
extern __m128 DAT_145adb0a0, DAT_142c49380;
class TESObjectREFR;
class Actor;
extern unsigned DAT_1438cce04;
template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(unsigned v = DAT_1438cce04) { this->value = v; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
  bool valid() const { return this->value != DAT_1438cce04; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> Handle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();

  char formFields[0x12];
  unsigned char formType;
  char remainingForm[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
class Actor : public TESObjectREFR {
public:
  char actorData[0xd0 - sizeof(TESObjectREFR)];
  __m128 location;
};
template <class T> class NiPointer;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  void Set(T *value) {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->release();
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out) {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
class PlayerCamera {
public:
  char states[0x64];
  Handle hCameraTarget;
  char remainingStates[0x148 - 0x68];
  hknpBodyId CameraBodyId;
  hkRefPtr<hknpShape> spCameraShape;
  hkRefPtr<hknpBSWorld> spPhysicsWorld;
  void MovePhysicsBodyToWorld(TESObjectCELL *, TESObjectCELL *);
};

inline hknpBodyId hknpWorld::createBody(const hknpBodyCinfo &body,
                                        const hknpMotionCinfo &motion) throw() {
  struct WriteAccess {
    hknpThreadSafetyCheck *check;
    WriteAccess(hknpWorld *w) : check(&w->check) {
      check->acquireWriteAccess();
    }
    ~WriteAccess() { check->releaseWriteAccess(); }
  } access(this);
  check.acquireReadAccess();
  check.releaseReadAccess();
  hknpBodyCinfo copy = body;
  copy.m_motionId = createMotion(motion);
  return FUN_1414bd9d0(copy, AddNow, NoFlags);
}
// src: PC_PDB_2019 0x14124caa0
void PlayerCamera::MovePhysicsBodyToWorld(TESObjectCELL *,
                                          TESObjectCELL *apNewCell) {
  if (!apNewCell)
    return;
  bhkWorld *world = FUN_1403b49a0(apNewCell);
  if (!world || spPhysicsWorld.val() == world->world)
    return;
  if (spPhysicsWorld.val() && CameraBodyId.value() != 0x7fffffff) {
    {
      WorldLock lock(spPhysicsWorld.val());
      FUN_1414be860(spPhysicsWorld.val(), &CameraBodyId, 1, 1);
    }
    CameraBodyId = hknpBodyId(0x7fffffff);
    spPhysicsWorld = static_cast<hknpBSWorld *>(0);
  }
  WorldLock lock(world);
  spPhysicsWorld = world->world;
  if (!spCameraShape.val())
    spCameraShape.setAndDontIncrementRefCount(
        FUN_141578260(hkVector4f::getZero(), 0.001f));
  hknpBodyCinfo bodyCinfo;
  bodyCinfo.m_shape = spCameraShape.val();
  hknpMotionCinfo motionCinfo;
  FUN_141723070(&motionCinfo, &bodyCinfo, 1);
  bodyCinfo.m_flags.orWith(static_cast<hknpBodyFlags>(0x04000000));
  bodyCinfo.m_collisionFilterInfo = 0x30024;
  NiPointer<Actor> sptarget;
  if (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
          hCameraTarget, sptarget) &&
      sptarget.ptr)
    bodyCinfo.m_position.m_quad = _mm_and_ps(
        _mm_mul_ps(sptarget.ptr->location, DAT_145adb0a0), DAT_142c49380);
  CameraBodyId = world->world->createBody(bodyCinfo, motionCinfo);
  FUN_1414b6050(spPhysicsWorld.val(), CameraBodyId, false);
  FUN_141d6d330(spPhysicsWorld.val(), CameraBodyId);
  FUN_14124d000(this);
}
}   // namespace f4m_14124caa0
#pragma pop_macro("g_vectorfConstants")
