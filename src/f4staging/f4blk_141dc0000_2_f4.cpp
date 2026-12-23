// src/f4staging/f4blk_141dc0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dc2100
namespace f4m_141dc2100 {
// The thread's "physics world already locked by this thread" flag.
extern __declspec(thread) bool DAT_146a8d539;

class hknpWorld;

void FUN_141d6d890(hknpWorld* apWorld);  // read-lock the world
void FUN_141d6d8f0(hknpWorld* apWorld);  // release a write lock
void FUN_141d6d8b0(hknpWorld* apWorld);  // release a read lock

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// Holds read access to a thread-safety check for the lifetime of the scope.
struct hknpReadAccessScope
{
    hknpThreadSafetyCheck* m_check;

    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
};

struct hknpBodyId
{
    int m_serialAndIndex;

    __forceinline bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    __forceinline int value() const { return m_serialAndIndex; }
};

struct hknpCollisionFlags
{
    hkUint32 m_storage;
};

struct hknpBody
{
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    void* m_shape;
    hkUint32 m_id;
    hkUint32 m_nextAttachedBodyId;
    hkUint32 m_broadPhaseId;
    hkUint32 m_collisionLookAheadDistance;
    hkUint32 m_aabbMin;
    hkUint32 m_aabbMax;
    int m_motionId;  // hknpMotionId
    int m_indexIntoActiveListOrDeactivatedIslandId;
    hkUint8 m_tail[0x20];

    __forceinline hkBool32 isValid() const { return m_flags & 3; }
    __forceinline hkBool32 isAddedToWorld() const { return m_indexIntoActiveListOrDeactivatedIslandId + 1 != 0; }
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkHalf m_orientation[8];
    hkHalf m_inverseInertia[4];
    hkUint8 m_pad28[0x18];
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;

    __forceinline const hkSimdFloat32 getInverseMass() const
    {
        hkVector4f invInertia;
        invInertia.load<4>(m_inverseInertia);
        return invInertia.getComponent<3>();
    }

    void buildEffMassMatrixAt(const hkVector4f& position, hkMatrix3f& effMassMatrixOut) const;
    void getAngularVelocity(hkVector4f& angularVelocityOut) const;
    void getPointVelocity(const hkVector4f& position, hkVector4f& velocityOut) const;
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_DELAYED,
        REBUILD_NOW
    };

    hkUint8 m_pad0[0x20];
    hknpBody* m_bodies;
    int m_bodiesSize;
    int m_bodiesCapacityAndFlags;
    hkUint8 m_pad30[0xb0];
    hknpMotion* m_motions;
    hkUint8 m_padE8[0x5a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline hkBool32 isBodyValid(hknpBodyId id) const
    {
        hknpReadAccessScope access(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        const hkBool32 valid = id.isValid() && (hkUint32)id.value() < (hkUint32)(m_bodiesCapacityAndFlags & 0x3fffffff) &&
                               m_bodies[id.value()].isValid();
        return valid;
    }

    __forceinline hkBool32 isBodyAdded(hknpBodyId id) const
    {
        hknpReadAccessScope access(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        const hkBool32 added = isBodyValid(id) && m_bodies[id.value()].isAddedToWorld();
        return added;
    }

    __forceinline const hknpBody& getBody(hknpBodyId id) const
    {
        hknpReadAccessScope access(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        const hknpBody& body = m_bodies[id.value()];
        return body;
    }

    __forceinline const hknpMotion& getMotion(int motionId) const
    {
        hknpReadAccessScope access(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        const hknpMotion& motion = m_motions[motionId];
        return motion;
    }

    void computeHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation,
                             float deltaTime, hkVector4f& linearVelocityOut, hkVector4f& angularVelocityOut) const;
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity);
    void setBodyAngularVelocity(hknpBodyId bodyId, const hkVector4f& angularVelocity);
    void applyBodyLinearImpulse(hknpBodyId bodyId, const hkVector4f& impulse);
    void enableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags flags, RebuildCachesMode rebuildCaches);
};

// Holds the physics world locked for reading unless this thread already holds it.
class BSWorldReadLock
{
public:
    __forceinline BSWorldReadLock(hknpWorld* apWorld) : m_world(apWorld), m_type(1)
    {
        if (!DAT_146a8d539)
        {
            if (m_world)
                FUN_141d6d890(m_world);
        }
        else
        {
            m_world = nullptr;
            m_type = 2;
        }
    }

    __forceinline ~BSWorldReadLock()
    {
        if (m_world)
        {
            if (m_type == 0)
                FUN_141d6d8f0(m_world);
            else
                FUN_141d6d8b0(m_world);
        }
    }

    hknpWorld* m_world;
    int m_type;
};

class hknpBSMouseSpringAction : public hkReferencedObject  // src: PC_PDB_2019 0x141dc2100
{
public:
    hkUlong m_userData;
    hknpBodyId m_body;
    hkTransformf m_grabOffsetTransf;
    hkRotationf m_goalRotation;
    hkVector4f m_worldPosition;
    hkVector4f m_localPosition;
    hkVector4f m_previousDiff;
    float m_maxRelativeForce;
    float m_springElasticity;
    float m_springDamping;
    float m_objectDamping;
    hknpCollisionFlags m_collisionFlags;

protected:
    void applyAction(hknpWorld* apWorld, float aDeltaTime, bool aCacheDiff);
};

void hknpBSMouseSpringAction::applyAction(hknpWorld* apWorld, float aDeltaTime, bool aCacheDiff)  // src: PC_PDB_2019 0x141dc2100
{
    if (!m_body.isValid() || !apWorld->isBodyAdded(m_body))
        return;

    BSWorldReadLock lock(apWorld);

    const hknpBody& body = apWorld->getBody(m_body);

    const hkSimdFloat32 deltaTime = hkSimdFloat32::convert(_mm_set1_ps(aDeltaTime));
    hkSimdFloat32 invDeltaTime;
    invDeltaTime.m_real = hkMath::quadReciprocal(deltaTime.m_real);

    hkVector4f rbPos;
    rbPos.setTransformedPos(body.m_transform, m_localPosition);
    hkVector4f diff;
    diff.setSub(rbPos, m_worldPosition);

    hkVector4f goalAngVel;
    {
        hkQuaternionf rot;
        rot.set(m_goalRotation);
        rot.normalize();

        hkVector4f linVel;
        apWorld->computeHardKeyFrame(m_body, m_worldPosition, rot, aDeltaTime, linVel, goalAngVel);
    }

    if (body.m_flags & 8 || !diff.allEqual<3>(m_previousDiff, hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>()) ||
        !goalAngVel.allEqualZero<3>(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    {
        hkVector4f angularVelocity;
        hkVector4f impulse;
        hkMatrix3f effMassMatrix;
        hkVector4f linearVelocity;
        hkVector4f relVel;
        const hknpMotion& motion = apWorld->getMotion(body.m_motionId);
        motion.buildEffMassMatrixAt(rbPos, effMassMatrix);

        const hkSimdFloat32 objectDamping = hkSimdFloat32::fromFloat(m_objectDamping);
        linearVelocity.setMul(motion.m_linearVelocity, objectDamping);
        motion.getAngularVelocity(angularVelocity);
        angularVelocity.mul(objectDamping);
        apWorld->setBodyVelocity(m_body, linearVelocity, angularVelocity);

        motion.getPointVelocity(rbPos, relVel);

        hkVector4f springForce;
        springForce.setMul(hkSimdFloat32::fromFloat(m_springElasticity) * invDeltaTime, diff);
        springForce.addMul(hkSimdFloat32::fromFloat(m_springDamping), relVel);

        impulse._setRotatedDir(effMassMatrix, springForce);
        impulse.setNeg<4>(impulse);

        apWorld->setBodyAngularVelocity(m_body, goalAngVel);

        const hkSimdFloat32 impulseLengthSquared = impulse.lengthSquared<3>();
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_HIGH>(motion.getInverseMass());
        const hkSimdFloat32 maxImpulse = mass * deltaTime * hkSimdFloat32::fromFloat(m_maxRelativeForce);
        if (impulseLengthSquared > maxImpulse * maxImpulse)
        {
            impulse.mul(impulseLengthSquared.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>() * maxImpulse);
        }
        apWorld->applyBodyLinearImpulse(m_body, impulse);

        if (m_collisionFlags.m_storage)
            apWorld->enableBodyFlags(m_body, m_collisionFlags, hknpWorld::REBUILD_NOW);

        if (aCacheDiff)
            m_previousDiff = diff;
    }
}
}   // namespace f4m_141dc2100

// @f4 0x141dc2a90
namespace f4m_141dc2a90 {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
};

class hknpThreadSafetyCheck {
public:
  void acquireWriteAccess();
  void releaseWriteAccess();
};
class hknpBodyManager {
public:
  void clearAllPropertiesFromBody(hknpBodyId bodyId);
};
class hknpWorld {
public:
  char pad000[0x10];
  hknpBodyManager m_bodyManager;
  char pad011[0x690 - 0x11];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  __forceinline void clearAllPropertiesFromBody(hknpBodyId bodyId) {
    m_threadSafetyCheck.acquireWriteAccess();
    m_bodyManager.clearAllPropertiesFromBody(bodyId);
    m_threadSafetyCheck.releaseWriteAccess();
  }
};

class hknpCharacterProxyListener;
class hknpCharacterProxy {
public:
  void removeListener(hknpCharacterProxyListener *listener);
};
class hknpBSCharacterProxy : public hknpCharacterProxy {
public:
  void clearOverlappingTriggers();
};
class hknpCharacterProxyListener : public hkReferencedObject {
public:
  virtual ~hknpCharacterProxyListener() {}
};

class bhkCharacterController;
class bhkWorld {
public:
  bool UnregisterCharacterForNextUpdate(bhkCharacterController &arCon);
  char pad00[0x60];
  hknpWorld *pWorld;
};

class bhkCharacterController {
public:
  virtual ~bhkCharacterController();
  virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39(); virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46(); virtual void Unk47(); virtual void Unk48(); virtual void Unk49(); virtual void Unk50(); virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55(); virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59(); virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63();
  virtual bhkWorld *GetbhkWorldImpl() const;
  virtual hknpBodyId GetBodyIdImpl() const;
  bhkWorld *GetbhkWorld() const { return GetbhkWorldImpl(); }
  hknpBodyId GetBodyId() const { return GetBodyIdImpl(); }
  char pad08[0x448];
};

class bhkCharacterProxy {
public:
  virtual ~bhkCharacterProxy();
  char pad08[0x8];
  hknpBSCharacterProxy *pProxy;
  char pad18[0x440 - 0x18];
};

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
public:
  unsigned capacity : 31;
  unsigned isLocal : 1;
  union {
    void *heap;
    unsigned char local[Bytes];
  };
  void *GetData() { return isLocal ? local : heap; }
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *GetData() { return static_cast<T *>(Allocator::GetData()); }
  unsigned Find(const T &item) {
    unsigned index = -1;
    for (int i = 0; static_cast<unsigned>(i) < size && index == -1; ++i)
      if (GetData()[i] == item)
        index = i;
    return index;

  }
  void RemoveFast(unsigned index) {
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(T));
    --size;
  }
};

class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
  virtual ~bhkCharProxyController();
  hkVector4f CachedPredictedPosition;
  bhkCharacterProxy Proxy;
  unsigned NoSupportShapeKey;
  bool bNoStairFixup;
  void *pDeferredCommands;
};

extern BSSpinLock DAT_1465653f8;
extern BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<0xa0> > DAT_143855000;

// src: PC_PDB_2019 0x141dc2a90
bhkCharProxyController::~bhkCharProxyController() {
  {
    BSAutoLock<BSSpinLock> lock(DAT_1465653f8);
    bhkCharProxyController *self = this;
    unsigned index = DAT_143855000.Find(self);
    if (index != -1)
      DAT_143855000.RemoveFast(index);
  }
  Proxy.pProxy->clearOverlappingTriggers();
  bhkWorld *world = GetbhkWorld();
  if (world) {
    if (Proxy.pProxy)
      Proxy.pProxy->removeListener(this);
    world->UnregisterCharacterForNextUpdate(*this);
    hknpWorld *npWorld = world->pWorld;
    if (npWorld) {
      hknpBodyId bodyId = GetBodyId();
      npWorld->clearAllPropertiesFromBody(bodyId);
    }
  }
}
}   // namespace f4m_141dc2a90
