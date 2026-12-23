// src/f4staging/f4blk_141a60000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141a6c310
#pragma push_macro("hkSse_DP1")
#pragma push_macro("hkSse_DP2")
#pragma push_macro("hkSse_DP3")
#pragma push_macro("hkSse_cosCoeff0")
#pragma push_macro("hkSse_cosCoeff1")
#pragma push_macro("hkSse_cosCoeff2")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_fourOverPi")
#pragma push_macro("hkSse_intOne")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("hkSse_sinCoeff0")
#pragma push_macro("hkSse_sinCoeff1")
#pragma push_macro("hkSse_sinCoeff2")
namespace f4m_141a6c310 {
#define hkSse_signMask DAT_142db9e00
#define hkSse_fourOverPi DAT_142db9e40
#define hkSse_intOne DAT_142db9ec0
#define hkSse_DP1 DAT_142db9e50
#define hkSse_DP2 DAT_142db9e60
#define hkSse_DP3 DAT_142db9e70
#define hkSse_cosCoeff0 DAT_142db9dd0
#define hkSse_cosCoeff1 DAT_142db9de0
#define hkSse_cosCoeff2 DAT_142db9df0
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatOne DAT_142db9e80
#define hkSse_sinCoeff0 DAT_142db9da0
#define hkSse_sinCoeff1 DAT_142db9db0
#define hkSse_sinCoeff2 DAT_142db9dc0
class hknpShape;
class hknpWorld;
class hknpCharacterProxy;
template <class T> class hkSignal1 {
public:
  struct Slot;
  template <class C, class F> Slot *subscribe(C *, F, const char *);
};
class hknpWorld : public hkReferencedObject {
public:
  char worldData[0x590 - 16];
  hkSignal1<hknpWorld *> postSolve;
};
class hknpCharacterProxyInternals {
public:
  void addPhantom();
};
struct hknpCharacterProxyCinfo : hkReferencedObject {
  hkVector4f m_position;
  hkQuaternionf m_orientation;
  hkVector4f m_velocity;
  float m_dynamicFriction, m_staticFriction, m_keepContactTolerance;
  hkVector4f m_up;
  const hknpShape *m_shape;
  hkUlong m_userData;
  hknpWorld *m_world;
  unsigned m_collisionFilterInfo;
  float m_keepDistance, m_contactAngleSensitivity;
  unsigned m_userPlanes;
  float m_maxCharacterSpeedForSolver, m_characterStrength, m_characterMass;
  float m_maxSlope, m_penetrationRecoverySpeed;
  int m_maxCastIterations;
  hkBool m_refreshManifoldInCheckSupport, m_presenceInWorld;
};
class hknpCharacterProxy : public hkReferencedObject {
public:
  struct Contact {
    hkVector4f m_position, m_normal;
    float m_distance, m_fraction;
    unsigned m_bodyB, m_shapeKeyB;
    unsigned m_shapeKeyA, m_collisionFilterInfoB;
    hkDebugOnlyMember<hkBool> m_debugWasBodyBRemoved;
  };
  struct TriggerShape {
    unsigned m_bodyId, m_shapeKey;
    hkBool m_isOverlapping;
  };
  hkArray<Contact> m_manifold;
  const hknpShape *m_shape;
  hkUlong m_userData;
  unsigned m_bodyId, m_collisionFilterInfo;
  hknpWorld *m_world;
  hkTransformf m_transform;
  hkAabb m_aabb;
  hkVector4f m_velocity, m_lastDisplacement;
  float m_dynamicFriction, m_staticFriction;
  hkVector4f m_up;
  float m_keepDistance, m_keepContactTolerance, m_contactAngleSensitivity;
  int m_userPlanes;
  float m_maxCharacterSpeedForSolver, m_characterStrength, m_characterMass;
  hkArray<class hknpCharacterProxyListener *> m_listeners;
  hkArray<TriggerShape> m_overlappingTriggers;
  float m_maxSlopeCosine, m_penetrationRecoverySpeed;
  int m_maxCastIterations;
  hkBool m_refreshManifoldInCheckSupport;
  hknpCharacterProxy(const hknpCharacterProxyCinfo &);
  virtual ~hknpCharacterProxy();
  void onPostSolveSignal(hknpWorld *);
  void setShape(const hknpShape *);

protected:
  static hknpCharacterProxyInternals *getInternals(hknpCharacterProxy *);
};
// src: PC_PDB_2019 0x141a6c310
hknpCharacterProxy::hknpCharacterProxy(const hknpCharacterProxyCinfo &info)
    : m_shape(0), m_bodyId(0x7fffffff) {
  m_world = 0;
  if (info.m_world) {
    m_world = info.m_world;
    m_world->addReference();
    m_world->postSolve.subscribe(this, &hknpCharacterProxy::onPostSolveSignal,
                                 "hknpCharacterProxy");
  }
  m_userData = info.m_userData;
  m_collisionFilterInfo = info.m_collisionFilterInfo;
  m_transform.setRotation(info.m_orientation);
  m_transform.setTranslation(info.m_position);
  m_velocity = info.m_velocity;
  m_dynamicFriction = info.m_dynamicFriction;
  m_staticFriction = info.m_staticFriction;
  m_keepContactTolerance = info.m_keepContactTolerance;
  m_keepDistance = info.m_keepDistance;
  m_contactAngleSensitivity = info.m_contactAngleSensitivity;
  m_userPlanes = info.m_userPlanes;
  m_maxCharacterSpeedForSolver = info.m_maxCharacterSpeedForSolver;
  m_characterStrength = info.m_characterStrength;
  m_characterMass = info.m_characterMass;
  m_maxSlopeCosine = hkMath::cos(info.m_maxSlope);
  m_penetrationRecoverySpeed = info.m_penetrationRecoverySpeed;
  m_maxCastIterations = info.m_maxCastIterations;
  m_refreshManifoldInCheckSupport = info.m_refreshManifoldInCheckSupport;
  m_up = info.m_up;
  m_up.normalize<3>();
  m_lastDisplacement.setZero();
  setShape(info.m_shape);
  if (info.m_presenceInWorld && m_world)
    getInternals(this)->addPhantom();
}
}   // namespace f4m_141a6c310
#pragma pop_macro("hkSse_DP1")
#pragma pop_macro("hkSse_DP2")
#pragma pop_macro("hkSse_DP3")
#pragma pop_macro("hkSse_cosCoeff0")
#pragma pop_macro("hkSse_cosCoeff1")
#pragma pop_macro("hkSse_cosCoeff2")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_fourOverPi")
#pragma pop_macro("hkSse_intOne")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("hkSse_sinCoeff0")
#pragma pop_macro("hkSse_sinCoeff1")
#pragma pop_macro("hkSse_sinCoeff2")

// @f4 0x141a6c670
namespace f4m_141a6c670 {
class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkSignal {
public:
    void unsubscribeAll(void* object);
};

class hknpWorld : public hkReferencedObject {
public:
    uint8_t unk10[0x580];
    hkSignal m_signal;
};

class hknpCharacterProxyInternals {
public:
    void removePhantom();
};

struct hkManifold64 {
    uint8_t unk00[0x40];
};

struct hkBody12 {
    uint32_t unk00[3];
};

class hknpCharacterProxy : public hkReferencedObject {
protected:
    static hknpCharacterProxyInternals* getInternals(hknpCharacterProxy* proxy);
public:
    virtual ~hknpCharacterProxy();

    hkPodArray<hkManifold64> m_manifold;
    hkReferencedObject* m_shape;
    uint8_t unk28[0x10];
    hknpWorld* m_world;
    uint8_t unk40[0xc0];
    hkPodArray<hkReferencedObject*> m_listeners;
    hkPodArray<hkBody12> m_bodies;
};

// src: PC_PDB_2019 0x141a6c670
hknpCharacterProxy::~hknpCharacterProxy() {
    if (m_world) {
        m_world->m_signal.unsubscribeAll(this);
    }
    for (int i = 0; i < m_listeners.m_size; ++i) {
        m_listeners.m_data[i]->removeReference();
    }
    getInternals(this)->removePhantom();
    m_shape->removeReference();
    if (m_world) {
        m_world->removeReference();
    }
}
}   // namespace f4m_141a6c670
