// src/f4staging/f4blk_1418e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <type_traits>

// @f4 0x1418eb0a0
namespace f4m_1418eb0a0 {
// src: PC_PDB_2019 0x1418eb0a0

class hkAabb
{
public:
    float m_min[4];
    float m_max[4];
};

class hknpQueryAabbNmpUtil
{
protected:
    static void clearNmp(hkAabb* nmp);
    friend struct hknpCompositeCompositeCollisionCache;
};

struct hknpCompositeCollisionCache
{
    uint64_t m_vtableOrHeader;      // +0x00
    uint32_t m_typeAndSize;         // +0x08
    uint32_t m_flags;               // +0x0c
    uint32_t m_childCount;          // +0x10
    uint8_t m_isActive;             // +0x14
    uint8_t m_unused15;             // +0x15
    uint16_t m_unused16;            // +0x16
    uint8_t m_isDirty;              // +0x18
    uint8_t m_unused19;             // +0x19
    uint16_t m_unused1a;            // +0x1a
    uint32_t m_unused1c;            // +0x1c
    uint64_t m_childCaches;         // +0x20
    uint32_t m_capacity;            // +0x28
    uint32_t m_numHits;             // +0x2c
    hkAabb m_nmp;                   // +0x30
};

struct hknpCompositeCompositeCollisionCache : public hknpCompositeCollisionCache
{
    void init();
};

void hknpCompositeCompositeCollisionCache::init()
{    const uint32_t zero = 0;
    m_typeAndSize = 0x504;
    m_flags = zero;
    hknpQueryAabbNmpUtil::clearNmp(&m_nmp);
    m_isActive = zero;
    m_childCount = zero;
    m_childCaches = zero;
    m_numHits = zero;
    m_isDirty = zero;
}
}   // namespace f4m_1418eb0a0

// @f4 0x1418eb0e0
namespace f4m_1418eb0e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0x3];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* m20; // +0x20
    uint8_t pad28[0x4];
    int m2c; // +0x2c
    unsigned char m30; // +0x30
};

void FUN_1417c4670(void*);

int FUN_1418eb0e0(Object* apArg1)
{
    FUN_1417c4670(&apArg1->m30);
    apArg1->m14 = 0;
    apArg1->m10 = 0;
    apArg1->m20 = 0;
    apArg1->m2c = 0;
    apArg1->m18 = 0;
    return 0;
}
}   // namespace f4m_1418eb0e0

// @f4 0x1418eb170
namespace f4m_1418eb170 {
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  enum FlagsEnum {};
  hkFlags<FlagsEnum, hkUint16> m_flags;
  unsigned char m_numShapeKeyBits;
  unsigned char m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  class hkRefCountedProperties *m_properties;
  virtual int getType() const;
};

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};

struct hknpMaterialId : hkHandle<hkUint16, 65535, struct hknpMaterialIdBaseDiscriminant> {};

struct hknpBodyQualityId : hkHandle<hkUint8, 255, struct hknpBodyQualityIdBaseDiscriminant> {};

struct hknpCollisionFlags : hkFlags<void, int> {};

class hknpBody {
public:
  hkTransformf m_transform;
  hknpCollisionFlags m_flags;
  unsigned m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
  char m_motionInfo[12];
  hknpMaterialId m_materialId;
  hknpBodyQualityId m_qualityId;
  hkUint8 m_timAngle;
  hkUint16 m_maxTimDistance, m_maxContactDistance;
};

struct hknpBodyQuality {
  int m_priority;
  enum FlagsEnum {};
  hkFlags<FlagsEnum, hkUint32> m_supportedFlags, m_requestedFlags;
  float m_contactCachingRelativeMovementThreshold;
};

struct hknpBodyQualityLibrary {
  char m_header[32];
  hknpBodyQuality m_qualities[32];
};

class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
  template <int Mode> struct Accessor {
    hknpThreadSafetyCheck &m_owner;
    __forceinline explicit Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
      m_owner.acquireReadAccess();
    }
    __forceinline ~Accessor() { m_owner.releaseReadAccess(); }
  };
};

struct hknpMaterial {
  char m_properties[12];
  hknpCollisionFlags m_flags;
  char m_response[40];
  hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
  char m_rest[22];
};

struct hknpMaterialLibrary {
  char m_header[40];
  hknpMaterial *m_entries;
};

class hknpWorld {
public:
  char m_simulation[0x330];
  hknpSolverInfo m_solverInfo;
  char m_managers[0x158];
  hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
  void *m_motionPropertiesLibrary;
  hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
  char m_systems[0xb0];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  __forceinline const hknpBodyQualityLibrary &getBodyQualityLibrary() const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    return *m_qualityLibrary;
  }
  __forceinline const hknpMaterialLibrary &getMaterialLibrary() const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    return *m_materialLibrary;
  }
};

extern void *FUN_14175e7b0(void *self);
extern const __m128 DAT_143828470;

class hknpCollisionCacheWriter {
public:
  void *m_blockStream;
  struct Block {
    hkUint8 m_header[32];
    hkUint8 m_data[4064];
  };
  Block *m_currentBlock;
  int m_currentByteLocation, m_currentBlockNumElems;
  __forceinline void *reserve(int size) {
    if (m_currentByteLocation + size <= 4064)
      return &m_currentBlock->m_data[m_currentByteLocation];
    return FUN_14175e7b0(this);
  }
};

struct hknpSignedDistanceFieldCollisionCache {
  static void construct(const hknpWorld &, const hknpBody &, const hknpBody &,
                        hknpCollisionCacheWriter *);
};

struct hknpCollisionCache {
  hknpBodyId m_bodyA, m_bodyB;
  hkUint8 m_type, m_sizeDiv16;
  struct {
    hkUint8 m_scratchByte, m_propertyOffsetDiv16;
  } m_scratch;
  hkUint16 m_linearTim;
  hkFlags<hknpBodyQuality::FlagsEnum, hkUint16> m_qualityFlagsOrTriggerFlags;
};

struct hkcdGsk {
  struct Cache {
    hkUint8 m_vertexIds[4];
    hkUint8 m_dimAb;
  };
};

struct hknpGskCollisionCache : hknpCollisionCache {
  hkcdGsk::Cache m_gskCache;
  hkUint8 m_propertyKeysUsed;
  hknpMaterialId m_shapeBmaterialId;
  hkUint32 m_propertyOffsets, m_separatingNormal;
  static void construct(const hknpWorld &, const hknpBody &, const hknpBody &,
                        hknpCollisionCacheWriter *);
};

// src: PC_PDB_2019 0x1418eb170
void hknpGskCollisionCache::construct(
    const hknpWorld &world, const hknpBody &bodyA, const hknpBody &bodyB,
    hknpCollisionCacheWriter *cacheWriterInOut) {
  if (bodyA.m_shape->getType() == 3 && bodyB.m_shape->getType() == 3) {
    if (bodyA.m_shape->m_convexRadius < bodyB.m_shape->m_convexRadius)
      hknpSignedDistanceFieldCollisionCache::construct(world, bodyA, bodyB,
                                                       cacheWriterInOut);
    else
      hknpSignedDistanceFieldCollisionCache::construct(world, bodyB, bodyA,
                                                       cacheWriterInOut);
    return;
  }

  const hknpBodyQuality &qualityA =
      world.getBodyQualityLibrary().m_qualities[bodyA.m_qualityId.value()];
  const hknpBodyQuality &qualityB =
      world.getBodyQualityLibrary().m_qualities[bodyB.m_qualityId.value()];
  const hknpMaterial &materialA =
      world.getMaterialLibrary().m_entries[bodyA.m_materialId.value()];
  const hknpMaterial &materialB =
      world.getMaterialLibrary().m_entries[bodyB.m_materialId.value()];

  hknpGskCollisionCache *__restrict cache = static_cast<hknpGskCollisionCache *>(
      cacheWriterInOut->reserve(sizeof(hknpGskCollisionCache)));
  const hknpShape *shapeB = bodyB.m_shape;
  const hknpShape *shapeA = bodyA.m_shape;
  hkString::memSet16(cache, &DAT_143828470, sizeof(*cache) / 16);
  cache->m_qualityFlagsOrTriggerFlags.clear();
  cache->m_linearTim = 0;
  cache->m_scratch.m_propertyOffsetDiv16 = 0;
  cache->m_scratch.m_scratchByte = 0;
  cache->m_sizeDiv16 = sizeof(*cache) / 16;
  cache->m_type = 1;

  hkcdGsk::Cache &simplex = cache->m_gskCache;
  for (int i = 0; i < 4; ++i)
    simplex.m_vertexIds[i] = 0;
  simplex.m_dimAb = 0x41;
  cache->m_propertyOffsets = 0;
  cache->m_bodyA = bodyA.m_id;
  cache->m_bodyB = bodyB.m_id;

  hkFlags<hknpBodyQuality::FlagsEnum, hkUint32> flags =
      qualityA.m_priority >= qualityB.m_priority
          ? qualityB.m_supportedFlags.get() & qualityA.m_requestedFlags.get()
          : qualityB.m_requestedFlags.get() & qualityA.m_supportedFlags.get();
  if (((shapeA->m_flags.get() | shapeB->m_flags.get()) & 16) |
      ((materialA.m_flags.get() | materialB.m_flags.get()) & 0x200000))
    flags.orWith(4);
  cache->m_qualityFlagsOrTriggerFlags.setAll(hkUint16(flags.get()));

  if (bodyA.m_flags.get() & bodyB.m_flags.get() & 0x800) {
    hkSimdFloat32 distanceA, distanceB, thresholdA, thresholdB;
    distanceA.setFromUint16(bodyA.m_maxContactDistance);
    distanceB.setFromUint16(bodyB.m_maxContactDistance);
    thresholdA.setFromHalf(materialA.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance);
    thresholdB.setFromHalf(materialB.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance);
    hkSimdFloat32 tolerance;
    tolerance.setMax(thresholdA, thresholdB);
    hkSimdFloat32 value =
        tolerance * world.m_solverInfo.m_distanceToLinearTim + (distanceB + distanceA);
    value.storeSaturateUint16(&cache->m_linearTim);
  }

  cacheWriterInOut->m_currentByteLocation += sizeof(hknpGskCollisionCache);
  ++cacheWriterInOut->m_currentBlockNumElems;
}
}   // namespace f4m_1418eb170

// @f4 0x1418eb400
namespace f4m_1418eb400 {
class hknpMaterial {
public:
    enum CombinePolicy {
        COMBINE_GEOMETRIC_MEAN = 0,
        COMBINE_MIN = 1,
        COMBINE_MAX = 2,
    };

    const char* m_name;
    unsigned int m_isExclusive;
    unsigned int m_flags;
    unsigned char m_triggerType;
    unsigned char m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    hkHalf m_restitution;
    hkEnum<CombinePolicy, unsigned char> m_frictionCombinePolicy;
    hkEnum<CombinePolicy, unsigned char> m_restitutionCombinePolicy;
};

struct hknpGskCollisionCache {
    uint64_t m_gskState0;
    uint64_t m_gskState1;
    uint64_t m_gskState2;
    uint64_t m_gskState3;
};

struct hknpManifoldCollisionCache : hknpGskCollisionCache {
    uint32_t m_manifoldSolverInfo;
    uint32_t m_collisionFlags;
    void* m_contactJacobianBlock;
    uint16_t m_contactJacobianOffset;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_restitution;
    void setFrictionAndRestitution(const hknpMaterial& x, const hknpMaterial& y);
};

static inline hkSimdReal combineMaterialValues(
    hknpMaterial::CombinePolicy policy, hkSimdRealParameter valueA, hkSimdRealParameter valueB)
{
    hkSimdReal result;
    if (policy == hknpMaterial::COMBINE_GEOMETRIC_MEAN) {
        result = (valueA * valueB).sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    } else if (policy == hknpMaterial::COMBINE_MIN) {
        result.setMin(valueA, valueB);
    } else {
        result.setMax(valueA, valueB);
    }
    return result;
}

// src: PC_PDB_2019 0x1418eb400
void hknpManifoldCollisionCache::setFrictionAndRestitution(const hknpMaterial& x, const hknpMaterial& y)
{
    hkSimdReal staticFrictionX;
    hkSimdReal staticFrictionY;
    staticFrictionX.load<1>(&x.m_staticFriction);
    staticFrictionY.load<1>(&y.m_staticFriction);
    hkSimdReal staticFriction;
    staticFriction.setMax(staticFrictionX, staticFrictionY);

    hknpMaterial::CombinePolicy frictionPolicy =
        hkMath::max2(x.m_frictionCombinePolicy, y.m_frictionCombinePolicy);
    hkSimdReal dynamicFrictionX;
    hkSimdReal dynamicFrictionY;
    dynamicFrictionX.load<1>(&x.m_dynamicFriction);
    dynamicFrictionY.load<1>(&y.m_dynamicFriction);
    hkSimdReal dynamicFriction = combineMaterialValues(frictionPolicy, dynamicFrictionX, dynamicFrictionY);

    hkSimdReal staticFrictionExtra;
    staticFrictionExtra.setMax(staticFriction - dynamicFriction, hkSimdReal::getConstant<HK_QUADREAL_0>());

    hknpMaterial::CombinePolicy restitutionPolicy =
        hkMath::max2(x.m_restitutionCombinePolicy, y.m_restitutionCombinePolicy);
    hkSimdReal restitutionX;
    hkSimdReal restitutionY;
    restitutionX.load<1>(&x.m_restitution);
    restitutionY.load<1>(&y.m_restitution);
    hkSimdReal restitution = combineMaterialValues(restitutionPolicy, restitutionX, restitutionY);

    restitution.store<1>(&m_restitution);
    dynamicFriction.store<1>(&m_friction);
    staticFrictionExtra.store<1>(&m_staticFrictionExtra);
}
}   // namespace f4m_1418eb400

// @f4 0x1418eb550
namespace f4m_1418eb550 {
struct hknpCdBodyBase;
class hknpManifoldCollisionCache;
class hknpModifierSharedData;
class hknpSimulationThreadContext;
namespace hknpCollisionCacheDestructReason {
enum Enum {};
}
class hknpManifoldCollisionCache {
public:
    void fireManifoldDestroyed(hknpSimulationThreadContext const & tl, hknpModifierSharedData const & sharedData, hknpCdBodyBase const & cdBodyA, hknpCdBodyBase const & cdBodyB, hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x1418eb550
void hknpManifoldCollisionCache::fireManifoldDestroyed(hknpSimulationThreadContext const & tl, hknpModifierSharedData const & sharedData, hknpCdBodyBase const & cdBodyA, hknpCdBodyBase const & cdBodyB, hknpCollisionCacheDestructReason::Enum reason)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&tl;
    uint8_t * a2 = (uint8_t *)&sharedData;
    uint8_t * a3 = (uint8_t *)&cdBodyA;
    uint8_t * a4 = (uint8_t *)&cdBodyB;
    uint32_t a5 = (uint32_t)reason;
    struct { uint32_t v; } w_v1;
    uint32_t *v2;
    int64_t *v3;
    uint32_t *v4;
    int v5;

    v2 = *(uint32_t **)(a1 + 0x30);
    w_v1.v = *(uint32_t *)(self + 0x24);
    if ((*v2 & w_v1.v) != 0) {
        v5 = 0;
        v4 = v2;
        do {
            if ((v4[2] & w_v1.v) != 0) {
                v3 = *(int64_t **)(v4 + 4);
                (*(void (**)(int64_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint32_t))(*v3 + 0x20))(v3,a1,a2,a3,a4,self,a5);
            }
            v5 = v5 + 1;
            v4 = v4 + 4;
        } while (v5 < (int)v2[1]);
    }
    return;
}
}   // namespace f4m_1418eb550

// @f4 0x1418eb610
namespace f4m_1418eb610 {
struct hknpGskCollisionCache
{
    char pad0[8];
    unsigned char m_type;           // 0x08
    char pad9[0x20 - 9];
};

struct hknpManifoldCollisionCache : hknpGskCollisionCache
{
    char pad20[0x3b - 0x20];
    unsigned char m_numContactPoints;   // 0x3b
    char pad3c[0x50 - 0x3c];
    void getPointIds(unsigned int* idsOut) const;
};

struct hknpConvexConvexManifoldCollisionCache : hknpManifoldCollisionCache
{
    unsigned short m_manifoldCollisionCacheIds[1];  // 0x50
    void getPointIds(unsigned int* idsOut) const;
};

// src: PC_PDB_2019 0x1418eb610
void hknpManifoldCollisionCache::getPointIds(unsigned int* idsOut) const
{
    if (m_type == 5)
    {
        const hknpConvexConvexManifoldCollisionCache* cc = (const hknpConvexConvexManifoldCollisionCache*)this;
        for (int i = 0; i < m_numContactPoints; i++)
            idsOut[i] = cc->m_manifoldCollisionCacheIds[i];
    }
    else
    {
        ((const hknpConvexConvexManifoldCollisionCache*)this)->getPointIds(idsOut);
    }
}
}   // namespace f4m_1418eb610

// @f4 0x1418eb650
namespace f4m_1418eb650 {
class hknpContactPointSolverProperties {
public:
    void relocate(int shiftInBytes, int numContactPoints);
};
struct hknpCollisionCache {
  unsigned m_bodyA, m_bodyB;
  unsigned char m_type, m_sizeDiv16;
  struct {
    unsigned char m_scratchByte, m_propertyOffsetDiv16;
  } m_scratch;
  unsigned short m_linearTim, m_qualityFlagsOrTriggerFlags;
};
struct hknpGskCollisionCache : hknpCollisionCache {
  struct {
    unsigned char m_vertexIds[4], m_dimAb;
  } m_gskCache;
  unsigned char m_propertyKeysUsed;
  unsigned short m_shapeBmaterialId;
  unsigned m_propertyOffsets, m_separatingNormal;
  int propertyAreaOffset() const { return m_scratch.m_propertyOffsetDiv16 * 16; }
  int propertyBytes() const {
    int hasProperty = m_propertyKeysUsed & 1;
    int otherBytes = ((m_propertyOffsets & 15) * 4 + 15) & ~15;
    return (1 - hasProperty) * otherBytes + hasProperty * 64;
  }
  int solverPropertiesOffset() const { return propertyAreaOffset() + propertyBytes(); }
};
struct hknpManifoldCollisionCache : hknpGskCollisionCache {
  unsigned m_manifoldSolverInfo, m_collisionFlags;
  const void *m_contactJacobianBlock;
  unsigned short m_contactJacobianOffset;
  hkHalf m_friction, m_staticFrictionExtra, m_restitution, m_maxImpulse;
  unsigned char m_fractionOfClippedImpulseToApply, m_numContactPoints;
  unsigned m_scratch2;
  hkVector4f m_integratedFrictionRhs;


  enum PropertyKey : int;
  void *allocateProperty(PropertyKey key, unsigned sizeRequested, unsigned alignment);
};

// src: PC_PDB_2019 0x1418eb650
void *hknpManifoldCollisionCache::allocateProperty(PropertyKey key, unsigned sizeRequested,
                                                    unsigned alignment) {
  unsigned index = static_cast<hkUint8>(key);
  if (m_propertyKeysUsed & (1 << index))
    return 0;
  unsigned start = ((m_propertyOffsets & 15) * 4 + alignment - 1) & ~(alignment - 1);
  unsigned end = start + ((static_cast<hkUint8>(sizeRequested) + 3) & ~3);
  int propertySize = (end + 15) & ~15;
  if (propertySize > 64)
    return 0;

  m_propertyKeysUsed |= 1 << key;
  unsigned shift = index * 4;
  m_propertyOffsets = (m_propertyOffsets & ~(15u << shift)) | ((start >> 2) << shift);
  unsigned oldSize = m_sizeDiv16 * 16;
  unsigned newSize = propertyAreaOffset() + propertySize + ((m_numContactPoints + 3) & ~3) * 12;
  if (oldSize < newSize) {
    hknpContactPointSolverProperties *properties =
        reinterpret_cast<hknpContactPointSolverProperties *>(hkAddByteOffset(this, solverPropertiesOffset()));
    properties->relocate(newSize - oldSize, m_numContactPoints);
    m_sizeDiv16 = static_cast<hkUint8>(newSize / 16);
  }
  m_propertyOffsets = (m_propertyOffsets & ~15u) | (end >> 2);
  if (propertySize == 64)
    m_propertyKeysUsed |= 1;
  return hkAddByteOffset(reinterpret_cast<hkUint8 *>(this), unsigned(propertyAreaOffset()) + start);
}
}   // namespace f4m_1418eb650

// @f4 0x1418eb7b0
namespace f4m_1418eb7b0 {
class hknpConvexConvexManifoldCollisionCache;
class hknpConvexConvexManifoldCollisionCache {
public:
    void getPointIds(unsigned int * idsOut) const;
};

// src: PC_PDB_2019 0x1418eb7b0
void hknpConvexConvexManifoldCollisionCache::getPointIds(unsigned int * idsOut) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t v1;
    int v2;
    uint8_t *v3;
    uint32_t v4;

    if (*(uint16_t *)(self + 0x56) != 0xfefe) {
        v4 = (uint32_t)*(uint16_t *)(self + 0x56) << 0x10;
    }
    else {
        v4 = *(int *)(self + 0x70) * 0x4b ^ *(int *)(self + 0x74) * 0xd;
    }
    v2 = 0;
    if (self[0x3b] > 0) {
        v3 = self + 0x58;
        do {
            v1 = *v3;
            v2 = v2 + 1;
            *idsOut = (uint8_t)v1 ^ v4;
            v3 = v3 + 1;
            idsOut = idsOut + 1;
        } while (v2 < (int)(uint32_t)(uint8_t)self[0x3b]);
    }
    return;
}
}   // namespace f4m_1418eb7b0

// @f4 0x1418eb820
namespace f4m_1418eb820 {
struct SolverPropertyQuad {
    hkQuadFloat32 m_values;
};

struct hknpContactPointSolverProperties {
    void relocate(int offset, int numContactPoints);
};

// src: PC_PDB_2019 0x1418eb820
void hknpContactPointSolverProperties::relocate(int offset, int numContactPoints)
{
    const int pointsPerQuad = 4;
    const int paddedPointCount = (numContactPoints + pointsPerQuad - 1) & ~(pointsPerQuad - 1);
    const int propertiesPerPoint = 3;
    const int propertyBytes = propertiesPerPoint * static_cast<int>(sizeof(hkReal)) * paddedPointCount;
    const int numQuads = propertyBytes >> 4;
    const SolverPropertyQuad* source = reinterpret_cast<const SolverPropertyQuad*>(this);
    SolverPropertyQuad* destination = reinterpret_cast<SolverPropertyQuad*>(hkAddByteOffset(this, offset));

    // The new property storage can overlap the old storage at a higher address.
    for (int i = numQuads - 1; i >= 0; --i)
        destination[i] = source[i];
}
}   // namespace f4m_1418eb820

// @f4 0x1418eb870
namespace f4m_1418eb870 {
// FUN_1418eb870: adds a byte offset to a buffer pointer.
char* FUN_1418eb870(char* a, size_t b) {
    return a + b;
}
}   // namespace f4m_1418eb870

// @f4 0x1418eb880
namespace f4m_1418eb880 {
struct Obj_1418eb880
{
    void FUN_1418eb880();
};

void Obj_1418eb880::FUN_1418eb880()
{
}
}   // namespace f4m_1418eb880

// @f4 0x1418eb890
namespace f4m_1418eb890 {
class hknpSurfaceVelocity;

// src: PC_PDB_2019 0x1418eb890 (material layout)
class hknpMaterial
{
public:
    static hkSimdFloat32 getCombinedRestitution(const hknpMaterial& matA, const hknpMaterial& matB);

private:
    enum TriggerType : int;

    // src: reasoned from the restitution operations
    enum CombinePolicy
    {
        COMBINE_GEOMETRIC_MEAN,
        COMBINE_MIN,
        COMBINE_MAX
    };

    hkStringPtr m_name;
    hkUint32 m_isExclusive;
    hkUint32 m_flags;
    hkEnum<TriggerType, hkUint8> m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    hkHalf m_restitution;
    hkEnum<CombinePolicy, hkUint8> m_frictionCombinePolicy;
    hkEnum<CombinePolicy, hkUint8> m_restitutionCombinePolicy;
    hkHalf m_weldingTolerance;
    float m_maxContactImpulse;
    float m_fractionOfClippedImpulseToApply;
    enum MassChangerCategory : int;
    hkEnum<MassChangerCategory, hkUint8> m_massChangerCategory;
    hkHalf m_massChangerHeavyObjectFactor;
    hkHalf m_softContactForceFactor;
    hkHalf m_softContactDampFactor;
    hkUFloat8 m_softContactSeperationVelocity;
    hknpSurfaceVelocity* m_surfaceVelocity;
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
    hkUint64 m_userData;
    hkBool m_isShared;
};

// src: PC_PDB_2019 0x1418eb890
hkSimdFloat32 hknpMaterial::getCombinedRestitution(const hknpMaterial& matA, const hknpMaterial& matB)
{
    // src: reasoned from the policy precedence and the two material coefficients
    const CombinePolicy policy = hkMath::max2(matA.m_restitutionCombinePolicy, matB.m_restitutionCombinePolicy);
    hkSimdFloat32 restitutionA;
    hkSimdFloat32 restitutionB;
    restitutionA.load<1>(&matA.m_restitution);
    restitutionB.load<1>(&matB.m_restitution);

    hkSimdFloat32 result;
    if (policy == COMBINE_GEOMETRIC_MEAN)
    {
        result = (restitutionA * restitutionB).sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    }
    else if (policy == COMBINE_MIN)
    {
        result.setMin(restitutionA, restitutionB);
    }
    else
    {
        result.setMax(restitutionA, restitutionB);
    }
    return result;
}
}   // namespace f4m_1418eb890

// @f4 0x1418eb910
namespace f4m_1418eb910 {
struct hkSimdFloat32 { __m128 lanes; };

struct hknpMaterial {
    unsigned char pad00[0x14];  // +0x00 .. +0x13
    short m_staticFriction;     // +0x14 (hkHalf)
};

static __forceinline __m128 halfToSimd(short h)
{
    __m128 v = _mm_castsi128_ps(_mm_cvtsi32_si128(((int)h) << 16));
    return _mm_shuffle_ps(v, v, 0);
}

// src: PC_PDB_2019 0x1418eb910
hkSimdFloat32 FUN_1418eb910(const hknpMaterial* matA, const hknpMaterial* matB)
{
    __m128 a = halfToSimd(matA->m_staticFriction);
    __m128 b = halfToSimd(matB->m_staticFriction);
    hkSimdFloat32 result;
    result.lanes = _mm_max_ps(a, b);
    return result;
}
}   // namespace f4m_1418eb910

// @f4 0x1418eb940
namespace f4m_1418eb940 {
// src: PC_PDB_2019 (hknpManifoldCollisionCache, 0x50 bytes; byte 0xb counts the 16-byte blocks in front of the
// modifier properties)
class hknpManifoldCollisionCache {
public:
    int getModifierPropertiesOffset() const;

    uint8_t unk00[0xb];
    uint8_t m_propertyBufferOffsetDiv16;   // 0b
    uint8_t unk0c[0x44];
};

// Byte offset of the modifier properties: the stored count of 16-byte blocks times 16.
// src: PC_PDB_2019 0x1418eb940
int hknpManifoldCollisionCache::getModifierPropertiesOffset() const
{
    return m_propertyBufferOffsetDiv16 << 4;
}
}   // namespace f4m_1418eb940

// @f4 0x1418eb950
namespace f4m_1418eb950 {
class hknpManifoldCollisionCache {
public:
    uint8_t unk00[0x3b];
    uint8_t m_numContactPoints; // +0x3B
    uint8_t unk3C[0x50 - 0x3c];
};

class hknpSignedDistanceFieldChildCollisionCache : public hknpManifoldCollisionCache {
public:
    void getPointIds(unsigned int* idsOut) const;

    unsigned short m_vertexIds[4]; // +0x50
    unsigned short m_shapeTag;     // +0x58
    unsigned char m_padding4[6];   // +0x5A
};

// Writes the vertex id of every contact point, widened to 32 bits.
void hknpSignedDistanceFieldChildCollisionCache::getPointIds(unsigned int* idsOut) const
// src: PC_PDB_2019 0x1418eb950
{
    for (int i = 0; i < m_numContactPoints; i++) {
        idsOut[i] = m_vertexIds[i];
    }
}
}   // namespace f4m_1418eb950

// @f4 0x1418eb980
namespace f4m_1418eb980 {
struct __declspec(align(16)) Entry_1418eb980 {
    uint64_t unk00;
    uint64_t unk08;
};

void FUN_1418eb980(Entry_1418eb980* dest, Entry_1418eb980* src, int count)
{
    for (int index = count - 1; index >= 0; --index)
        dest[index] = src[index];
}
}   // namespace f4m_1418eb980

// @f4 0x1418eb9c0
namespace f4m_1418eb9c0 {
struct Field_1418eb9c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t value;   
};

void FUN_1418eb9c0(Field_1418eb9c0* self, uint8_t index, uint32_t data)
{
    uint32_t shift = (uint32_t)index * 4;
    uint32_t mask = ~(0xFu << shift);
    self->value = (self->value & mask) | ((data >> 2) << shift);
}
}   // namespace f4m_1418eb9c0

// @f4 0x1418eb9f0
namespace f4m_1418eb9f0 {
// hknpSignedDistanceFieldCollisionCache::construct: takes one 0x50-byte cache from the collision-cache block stream,
// clears it with five 16-byte zero stores, stores the body ids and the cache header, and advances the stream writer.

// The 16-byte zero vector (hkVector4f::getZero()'s storage).
extern const __m128 DAT_143828470;

class hknpWorld;
class hknpSignedDistanceFieldCollisionCache;

// hkTransformf (64 bytes) comes from the shared hkPlanarPrelude.h.

struct hknpBodyId
{
    unsigned int m_value;
};

struct hknpBody
{
    hkTransformf m_transform;              // 0x00
    unsigned int m_flags;                  // 0x40 hknpCollisionFlags
    unsigned int m_collisionFilterInfo;    // 0x44
    const void* m_shape;                   // 0x48 const hknpShape*
    hkAabb16 m_aabb;                       // 0x50
    hknpBodyId m_id;                       // 0x60
};

namespace hkBlockStreamBase
{
class Writer
{
public:
    void* m_blockAllocator;        // 0x00
    void* m_currentBlock;          // 0x08 Block*
    int m_currentBlockOffset;      // 0x10
    int m_currentBlockEntryCount;  // 0x14

protected:
    void* allocateAndAccessNewBlock();
    friend class hknpSignedDistanceFieldCollisionCache;
};
}

struct hknpCollisionCacheWriter
{
    hkBlockStreamBase::Writer m_writer;
};

class hknpSignedDistanceFieldCollisionCache
{
public:
    static void construct(hknpWorld const& world, hknpBody const& bodyA, hknpBody const& bodyB, hknpCollisionCacheWriter* cacheWriterInOut);
};

// src: PC_PDB_2019 0x1418eb9f0
void hknpSignedDistanceFieldCollisionCache::construct(hknpWorld const& world, hknpBody const& bodyA, hknpBody const& bodyB, hknpCollisionCacheWriter* cacheWriterInOut)
{
    hkBlockStreamBase::Writer* writer = &cacheWriterInOut->m_writer;
    int offset = writer->m_currentBlockOffset;
    int nextOffset = offset + 0x50;
    void* __restrict dst;
    if (nextOffset <= 0xfe0)
        dst = (unsigned char*)writer->m_currentBlock + 0x20 + offset;
    else
        dst = writer->allocateAndAccessNewBlock();

    __m128 zero = DAT_143828470;
    _mm_store_ps((float*)dst, zero);
    _mm_store_ps((float*)((unsigned char*)dst + 0x10), zero);
    _mm_store_ps((float*)((unsigned char*)dst + 0x20), zero);
    _mm_store_ps((float*)((unsigned char*)dst + 0x30), zero);
    _mm_store_ps((float*)((unsigned char*)dst + 0x40), zero);
    *(unsigned int*)dst = bodyA.m_id.m_value;
    *(unsigned int*)((unsigned char*)dst + 8) = 0x505;
    *(unsigned int*)((unsigned char*)dst + 0xc) = 0;
    unsigned int idB = bodyB.m_id.m_value;
    writer->m_currentBlockOffset += 0x50;
    ++writer->m_currentBlockEntryCount;
    unsigned int* pB = (unsigned int*)dst + 1;
    *pB = idB;
    *(void**)((unsigned char*)dst + 0x20) = 0;
    *(unsigned int*)((unsigned char*)dst + 0x2c) = 0;
}
}   // namespace f4m_1418eb9f0

// @f4 0x1418eba90
namespace f4m_1418eba90 {
// Append a trigger pair to the collision cache being built for this step. The writer keeps the
// in-progress block and the byte offset within it, so the pair is written straight into the block
// when the block still has room for a full entry, and a fresh block is taken from the stream
// otherwise. The entry records the two body ids together with the flags that mark the pair as a
// trigger contact, and the writer's offset and item count are advanced by one entry.
// src: PC_PDB_2019 0x1418eba90

class hknpWorld;
class hknpShape;

class hkTransformf {
public:
    __m128 m_packed[4];
};

class hknpCollisionFlags {
public:
    unsigned int m_packed;
};

class hkAabb16 {
public:
    __m128 m_packed;
};

class hknpBody {
public:
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    int m_id;
};

class hkBlockStreamBase {
public:
    class Writer {
    public:
        void* m_pAllocator;
        void* m_pBlock;
        int m_iOffset;
        int m_numItems;
        void* unk18;
        void* unk20;

    protected:
        void* allocateAndAccessNewBlock();

    public:
        friend class hknpTriggerCollisionCache;
    };
};

template<class T>
class hkBlockStream {
public:
    class Writer : public hkBlockStreamBase::Writer {
    };
};

class hknpCollisionCache {
public:
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    unsigned __int64 m_flags;
};

class hknpCollisionCacheWriter : public hkBlockStream<hknpCollisionCache>::Writer {
};

class hknpTriggerCollisionCache : public hknpCollisionCache {
public:
    static void construct(const hknpWorld& arWorld, const hknpBody& arBodyA, const hknpBody& arBodyB, hknpCollisionCacheWriter* pCacheWriter);
};

void hknpTriggerCollisionCache::construct(const hknpWorld& arWorld, const hknpBody& arBodyA, const hknpBody& arBodyB, hknpCollisionCacheWriter* pCacheWriter) {
    hknpCollisionCache* pItem;

    if (pCacheWriter->m_iOffset + 0x10 <= 0xfe0) {
        pItem = (hknpCollisionCache*)((char*)pCacheWriter->m_pBlock + 0x20 + pCacheWriter->m_iOffset);
    } else {
        pItem = (hknpCollisionCache*)pCacheWriter->allocateAndAccessNewBlock();
    }

    pItem->m_bodyIdA = arBodyA.m_id;
    pItem->m_flags = 0x100;
    const unsigned int iIdB = arBodyB.m_id;

    pCacheWriter->m_iOffset += 0x10;
    pCacheWriter->m_numItems++;
    pItem->m_bodyIdB = iIdB;
}
}   // namespace f4m_1418eba90

// @f4 0x1418ebb00
namespace f4m_1418ebb00 {
// src: PC_PDB_2019 0x1418ebb00

// hknpCollisionQueryType carries the collision query type enum used by
// Havok tag codecs.
class hknpCollisionQueryType
{
public:
    enum Enum
    {
        QI_QUERY = 0,
        QI_RAY,
        QI_SPHERE,
        QI_CAP,
        QI_BOX,
        QI_CONVEX,
        QI_TRIANGLE,
        QI_TRIANGLE_MESHER,
        QI_TRIANGLE_SOFTWARE,
        QI_TRIANGLE_HARDWARE,
        QI_NUM
    };
};

// Minimal stand-ins for the Havok types named in the signature.
class hknpBody;
class hknpShape;
struct hknpQueryFilterData;

class hknpShapeTagCodec
{
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType,
                                           const hknpBody* body,
                                           const hknpShape* rootShape,
                                           hknpQueryFilterData* filterDataOut) const;
};

// The body is empty: this codec does not override the initial filter data.
void hknpShapeTagCodec::overrideInitialFilterData(hknpCollisionQueryType::Enum queryType,
                                                  const hknpBody* body,
                                                  const hknpShape* rootShape,
                                                  hknpQueryFilterData* filterDataOut) const
{
}
}   // namespace f4m_1418ebb00

// @f4 0x1418ebb10
namespace f4m_1418ebb10 {
int FUN_1418ebb10(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_1418ebb10

// @f4 0x1418ebb20
namespace f4m_1418ebb20 {
// src: PC_PDB_2019 0x1418ebb20

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    union
    {
        struct
        {
            unsigned short m_memSizeAndFlags;
            short m_referenceCount;
        };
        unsigned int m_sizeAndCount;
    };

    inline hkReferencedObject() throw()
        : m_sizeAndCount(0xffff0001)
    {
    }

    virtual ~hkReferencedObject() {}

    inline void addReference() const
    {
        if (m_referenceCount != 0)
        {
            long oldVal, newVal;
            do
            {
                oldVal = m_sizeAndCount;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&m_sizeAndCount, newVal, oldVal) != oldVal);
        }
    }
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type
    {
        TYPE_PAIR = 3
    };

    unsigned char m_type;
    char m_pad[7];

    inline hknpCollisionFilter(Type type) throw()
        : m_type((unsigned char)type)
    {
    }

    virtual ~hknpCollisionFilter() {}
};

template <typename Key, typename Value, typename Ops = void, typename Alloc = void>
class hkMap
{
public:
    void* m_table;
    int m_numElems;
    int m_hashMod;

    inline hkMap() throw()
        : m_table(0), m_numElems(0), m_hashMod(-1)
    {
    }
};

template <typename T>
class hkRefPtr
{
public:
    T* m_pntr;

    inline hkRefPtr(T* p) throw()
    {
        if (p)
        {
            p->addReference();
        }
        m_pntr = p;
    }
};

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    struct Key {};
    struct MapOperations {};

    hkMap<Key, unsigned int, MapOperations> m_disabledPairs;
    hkRefPtr<const hknpCollisionFilter> m_childFilter;

    hknpPairCollisionFilter(const hknpCollisionFilter* childFilter);
    virtual ~hknpPairCollisionFilter();
};

// src: PC_PDB_2019 0x1418ebb20
hknpPairCollisionFilter::hknpPairCollisionFilter(const hknpCollisionFilter* childFilter)
    : hknpCollisionFilter(TYPE_PAIR),
      m_disabledPairs(),
      m_childFilter(childFilter)
{
}
}   // namespace f4m_1418ebb20

// @f4 0x1418ebb90
namespace f4m_1418ebb90 {
// src: PC_PDB_2019 0x1418ebb90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();

    uint8_t pad08[0x10];
};

struct hkMap_hknpPairCollisionFilter_Key_unsigned_int_h_335d
{
    hkMap_hknpPairCollisionFilter_Key_unsigned_int_h_335d() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    hknpPairCollisionFilter(hkFinishLoadedObjectFlag);

    hkMap_hknpPairCollisionFilter_Key_unsigned_int_h_335d m_disabledPairs;   // 18 hkMap<hknpPairCollisionFilter::Key,unsigned int,hknpPairCollisionFilter::MapOperations,hkContainerHeapAllocator>
    uint8_t m_childFilter[0x8];   // 28 hkRefPtr<hknpCollisionFilter const >
};

hknpPairCollisionFilter::hknpPairCollisionFilter(hkFinishLoadedObjectFlag flag)
    : m_disabledPairs()
{
}
}   // namespace f4m_1418ebb90

// @f4 0x1418ebbc0
namespace f4m_1418ebbc0 {
// src: PC_PDB_2019 0x1418ebbc0

// Body ids are handles around a 32-bit value.
struct hknpBodyId
{
    unsigned int m_value;               // +0x00
};

// The heap allocator interface; only the address of the global instance is used here.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern "C" hkMemoryAllocator DAT_14382a4d0;

// A growable array whose subscript takes a signed index (Havok's hkArray).
template <typename T>
class hkArray
{
public:
    T& operator[](int index) { return m_data[index]; }

    T* m_data;                          // +0x00
    int m_size;                         // +0x08
    int m_capacityAndFlags;             // +0x0c
};

// The pair filter's base: a reference-counted object.
class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();

    unsigned short m_refCount;          // +0x08
    unsigned short m_memSize;           // +0x0a
    unsigned int m_filterFlags;         // +0x0c
    unsigned __int64 m_userData;        // +0x10
};

// A body as stored in the world's body array; only the fields this function reads are named.
class hknpBody
{
public:
    hknpBodyId m_id;                    // +0x00
    unsigned int m_flags;               // +0x04
    unsigned char m_motionState[0x38];  // +0x08
    unsigned char m_cacheFlags;         // +0x40
    unsigned char m_shapeState[0x3b];   // +0x41
    short m_cachedPriority;             // +0x7c
    unsigned char m_trailingState[0x12];// +0x7e
};

class hknpBodyManager
{
public:
    unsigned char m_pad00[0x10];        // +0x00
    hkArray<hknpBody> m_bodies;         // +0x10
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld
{
public:
    virtual ~hknpWorld();

    unsigned int m_referenceCount;              // +0x08
    unsigned int m_referenceFlags;              // +0x0c
    hknpBodyManager m_bodyManager;              // +0x10
    unsigned char m_otherState[0x690 - 0x30];   // +0x30
    hknpThreadSafetyCheck m_threadSafetyCheck;  // +0x690

    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
};

// The map's base: only the two lookups this function performs are declared.
template <typename KEY, typename VALUE, typename OPS>
class hkMapBase
{
public:
    VALUE getWithDefault(KEY key, VALUE defaultValue) const;
    VALUE insert(hkMemoryAllocator& allocator, KEY key, VALUE value);
};

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    struct Key
    {
        Key(hknpBodyId bodyA, hknpBodyId bodyB)
        {
            if (bodyA.m_value < bodyB.m_value)
            {
                m_bodyA = bodyA;
                m_bodyB = bodyB;
            }
            else
            {
                m_bodyA = bodyB;
                m_bodyB = bodyA;
            }
        }

        hknpBodyId m_bodyA;             // +0x00
        hknpBodyId m_bodyB;             // +0x04
    };

    struct MapOperations
    {
    };

    int disableCollisionsBetween(hknpWorld* world, hknpBodyId bodyIdA, hknpBodyId bodyIdB);

    hkMapBase<Key, unsigned int, MapOperations> m_disabledPairs;   // +0x18
};

// Two body priorities compared through their bit patterns, which keep the same order.
union BodyPriority
{
    int m_bits;
    float m_value;
};

int hknpPairCollisionFilter::disableCollisionsBetween(hknpWorld* world, hknpBodyId bodyIdA, hknpBodyId bodyIdB)
{
    Key key(bodyIdA, bodyIdB);

    unsigned __int64 count = m_disabledPairs.getWithDefault(key, 0);
    m_disabledPairs.insert(DAT_14382a4d0, key, (unsigned int)count + 1);

    int indexA = bodyIdA.m_value;
    world->m_threadSafetyCheck.acquireReadAccess();
    hknpBody* bodyA = &world->m_bodyManager.m_bodies[indexA];
    world->m_threadSafetyCheck.releaseReadAccess();

    int indexB = bodyIdB.m_value;
    world->m_threadSafetyCheck.acquireReadAccess();
    hknpBody* bodyB = &world->m_bodyManager.m_bodies[indexB];
    world->m_threadSafetyCheck.releaseReadAccess();

    hknpBodyId rebuiltId;
    if ((bodyA->m_cacheFlags & 2) == 0)
    {
        rebuiltId = bodyIdB;
    }
    else
    {
        rebuiltId = bodyIdA;
        if (bodyB->m_cacheFlags & 2)
        {
            BodyPriority priorityA;
            BodyPriority priorityB;
            priorityB.m_bits = bodyB->m_cachedPriority << 16;
            priorityA.m_bits = bodyA->m_cachedPriority << 16;
            if (priorityA.m_value > priorityB.m_value)
                rebuiltId = bodyIdB;
        }
    }

    world->rebuildBodyCollisionCaches(rebuiltId);
    return (int)count + 1;
}
}   // namespace f4m_1418ebbc0

// @f4 0x1418ebcd0
namespace f4m_1418ebcd0 {
class hknpWorld;

// src: PC_PDB_2019, hknpBodyId base and invalid value
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    int getIndex() const { return static_cast<int>(m_value); }
};

// src: PC_PDB_2019, forceBodyPairCollisions parameter
struct hknpBodyIdPair
{
    hknpBodyIdPair(const hknpBodyId& bodyIdA, const hknpBodyId& bodyIdB) :
        m_bodyIdA(bodyIdA), m_bodyIdB(bodyIdB)
    {
    }

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
};

// src: reasoned names for the body transform and allocation flags
class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1,
        IS_DYNAMIC = 2
    };

    hkTransform m_transform;
    hkFlags<FlagsEnum, hkUint32> m_flags;
    std::aligned_storage<76, 4>::type m_collisionData;
};

class hknpBodyManager
{
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        const int index = bodyId.getIndex();
        return bodyId.isValid() &&
               static_cast<hkUint32>(index) < static_cast<hkUint32>(m_bodies.getCapacity()) &&
               m_bodies[index].m_flags.anyIsSet(hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC);
    }

private:
    // src: reasoned names for body storage and bookkeeping
    std::aligned_storage<16, 8>::type m_storageAllocator;
    hkArray<hknpBody> m_bodies;
    std::aligned_storage<168, 8>::type m_bodyBookkeeping;
};

// src: PC_PDB_2019 0x1414b2500, 0x1414b2640
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // src: reasoned name for a scoped read-access guard
    class ReadAccess
    {
    public:
        explicit __forceinline ReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        __forceinline ~ReadAccess()
        {
            m_check.releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    std::aligned_storage<64, 8>::type m_state;
};

class hkBlockStreamAllocator;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpActionManager;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpConstraintAtomSolver;
class hknpContactConstraintSolver;
class hknpDeactivationManager;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpMaterialLibrary;
class hknpModifierManager;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSpaceSplitter;

class hknpSolverVelocity;
class hknpSolverSumVelocity;

// src: PC_PDB_2019, hknpWorld member layout
class hknpWorld : public hkReferencedObject
{
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    void forceBodyPairCollisions(hknpBodyIdPair* pairs, int numPairs);

private:
    hknpBodyManager m_bodyManager;
    std::aligned_storage<72, 8>::type m_motionManager;
    std::aligned_storage<48, 8>::type m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    std::aligned_storage<96, 16>::type m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    std::aligned_storage<256, 8>::type m_lastFrameContactData;
    std::aligned_storage<4, 4>::type m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    std::aligned_storage<320, 16>::type m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    std::aligned_storage<232, 8>::type m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned __int64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    std::aligned_storage<24, 8>::type m_dirtyMaterials;
    std::aligned_storage<24, 8>::type m_dirtyQualities;
    std::aligned_storage<40, 8>::type m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    std::aligned_storage<4, 4>::type m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    std::aligned_storage<1, 1>::type m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    std::aligned_storage<1, 1>::type m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

};

// src: PC_PDB_2019, hknpPairCollisionFilter base
class hknpCollisionFilter : public hkReferencedObject
{
protected:
    // src: reasoned name for the enabled collision query mask
    hkUint32 m_enabledQueries;
};

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    int enableCollisionsBetween(hknpWorld* world, hknpBodyId bodyIdA, hknpBodyId bodyIdB);

private:
    // src: PC_PDB_2019, disabled-pair map key and operations
    struct Key
    {
        hknpBodyId m_bodyIdA;
        hknpBodyId m_bodyIdB;

        Key(const hknpBodyId& bodyIdA, const hknpBodyId& bodyIdB)
        {
            if (bodyIdA < bodyIdB)
            {
                m_bodyIdA = bodyIdA;
                m_bodyIdB = bodyIdB;
            }
            else
            {
                m_bodyIdA = bodyIdB;
                m_bodyIdB = bodyIdA;
            }
        }
    };

    struct MapOperations;

    hkMap<Key, hkUint32, MapOperations> m_disabledPairs;
    hkRefPtr<const hknpCollisionFilter> m_childFilter;
};

// src: PC_PDB_2019 0x1418ebcd0
int hknpPairCollisionFilter::enableCollisionsBetween(hknpWorld* world, hknpBodyId bodyIdA, hknpBodyId bodyIdB)
{
    Key key(bodyIdA, bodyIdB);
    hkUint32 count = m_disabledPairs.getWithDefault(key, 0);
    if (count == 0)
    {
        return 0;
    }

    --count;
    if (count != 0)
    {
        m_disabledPairs.insert(key, count);
    }
    else
    {
        m_disabledPairs.remove(key);
        if (world->isBodyValid(bodyIdA) && world->isBodyValid(bodyIdB))
        {
            hknpBodyIdPair bodyPair(bodyIdA, bodyIdB);
            world->forceBodyPairCollisions(&bodyPair, 1);
        }
    }
    return static_cast<int>(count);
}
}   // namespace f4m_1418ebcd0

// @f4 0x1418ebe40
namespace f4m_1418ebe40 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_1418ec320(void*);

void FUN_1418ebe40(Object* apArg1)
{
    FUN_1418ec320(&apArg1->m18);
}
}   // namespace f4m_1418ebe40

// @f4 0x1418ebf00
namespace f4m_1418ebf00 {
namespace hknpCollisionQueryType
{
	enum Enum
	{
		kDefault = 0
	};
}

class hknpCollisionFilter
{
public:
	virtual void VirtualSlot0();
	virtual void VirtualSlot1();
	virtual void VirtualSlot2();
	virtual void VirtualSlot3();
	virtual void VirtualSlot4();
	virtual void VirtualSlot5();
	virtual void VirtualSlot6();
	virtual void VirtualSlot7();
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const;
};

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
	uint64_t unk008;
	uint64_t unk010;
	uint64_t m_disabledPairs[2];
	const hknpCollisionFilter* m_childFilter;	// 0x28

	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const;
};

// src: PC_PDB_2019 0x1418ebf00
bool hknpPairCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const
{
	if (m_childFilter && !m_childFilter->isCollisionEnabled(queryType, layerIndex))
		return false;
	return true;
}
}   // namespace f4m_1418ebf00

// @f4 0x1418ebf30
namespace f4m_1418ebf30 {
struct hknpBodyId { uint32_t m_serialAndIndex; };
struct hknpCollisionQueryType { enum Enum { QUERY_DEFAULT }; };

class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const;
    char base[16];
};

class Dummy;

template <class K, class V, class Ops>
struct hkMapBase
{
    Dummy* findKey(K key) const;
    int getIndex(Dummy* it) const { return (int)(long long)it; }
    bool isValid(Dummy* it) const { return getIndex(it) <= m_hashMod; }
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    struct Key { uint32_t m_a; uint32_t m_b; };
    struct MapOperations {};
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const;
    hkMapBase<Key, unsigned int, MapOperations> m_disabledPairs;  // 0x18
    hknpCollisionFilter* m_childFilter;                                                   // 0x28
};

// src: PC_PDB_2019 0x1418ebf30
bool hknpPairCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const
{
    if (m_childFilter && !m_childFilter->isCollisionEnabled(queryType, bodyIdA, bodyIdB))
        return false;
    Key key;
    if (bodyIdA.m_serialAndIndex < bodyIdB.m_serialAndIndex) { key.m_a = bodyIdA.m_serialAndIndex; key.m_b = bodyIdB.m_serialAndIndex; }
    else { key.m_a = bodyIdB.m_serialAndIndex; key.m_b = bodyIdA.m_serialAndIndex; }
    return !m_disabledPairs.isValid(m_disabledPairs.findKey(key));
}
}   // namespace f4m_1418ebf30

// @f4 0x1418ebfa0
namespace f4m_1418ebfa0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hknpCollisionQueryType
{
    enum Enum
    {
    };
};

struct hknpQueryFilterData
{
};

struct hknpBody
{
};

struct hknpPairCollisionFilter
{
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct PairFilterCallback
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual bool unknown038() = 0;
};

bool FUN_1418ebfa0(const hknpPairCollisionFilter* object, hknpCollisionQueryType::Enum type, const hknpQueryFilterData& filterData, const hknpBody& body)
{
    PairFilterCallback* callback = (PairFilterCallback*)object->unknown028;
    if (callback != NULL)
    {
        if (!callback->unknown038())
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1418ebfa0

// @f4 0x1418ebfd0
namespace f4m_1418ebfd0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hknpCollisionQueryType
{
    enum Enum;
}

struct hknpCollisionFilter
{
    struct FilterInput
    {
        uint8_t unknown000[0x40];
    };

    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual bool unknown028(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpPairCollisionFilter
{
    uint8_t unknown000[0x28];
    const hknpCollisionFilter* childFilter;
};

bool FUN_1418ebfd0(const hknpPairCollisionFilter* object, hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const hknpCollisionFilter::FilterInput& shapeInputA, const hknpCollisionFilter::FilterInput& shapeInputB)
{
    const hknpCollisionFilter* child = object->childFilter;
    if (child != NULL)
    {
        if (!child->unknown028(queryType, targetShapeIsB, shapeInputA, shapeInputB))
            return false;
    }
    return true;
}
}   // namespace f4m_1418ebfd0
