// src/f4staging/f4blk_1417c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <emmintrin.h>

// @f4 0x1417c3040
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417c3040 {
#define g_vectorfConstants DAT_143828450

extern const __m128 DAT_142dbc410;
static __forceinline hkVector4f unpackHeights(hkIntVector words) {
  __m128i high = _mm_srli_epi32(words.m_quad, 16);
  __m128i low = _mm_srli_epi32(_mm_slli_epi32(words.m_quad, 16), 16);
  hkVector4f values;
  values.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(high), DAT_142dbc410),
                             _mm_cvtepi32_ps(low));
  return values;
}
class hknpMinMaxQuadTree {
public:
  struct MinMaxLevel {
    hkArray<unsigned> m_minMaxData;
    unsigned short m_xRes, m_zRes;
    int indexOf(int x, int z) const { return 4 * (m_zRes * x + z); }
    bool contains(int x, int z) const { return x < m_xRes && z < m_zRes; }
    template <bool Minimum> hkUint16 getExtreme(int x, int z) const {
      if (contains(x, z)) {
        const hkUint32 *cell = &m_minMaxData[indexOf(x, z)];
        hkUint32 a = cell[Minimum ? 0 : 2], b = cell[Minimum ? 1 : 3];
        hkUint32 first = a & 65535u, second = b & 65535u;
        hkUint32 highA = a >> 16, highB = b >> 16;
        if (Minimum ? highB < second : highB > second)
          second = highB;
        if (Minimum ? highA < first : highA > first)
          first = highA;
        return static_cast<hkUint16>(
            (Minimum ? first < second : first > second) ? first : second);
      }
      return Minimum ? 65535 : 0;
    }
  };
  hkArray<MinMaxLevel> m_coarseTreeData;
  hkVector4f m_offset;
  float m_multiplier, m_invMultiplier;
  void updateRegion(int, int, int, int, float *, float *);
};

// src: PC_PDB_2019 0x1417c3040
void hknpMinMaxQuadTree::updateRegion(int x0, int z0, int x1, int z1,
                                      float *newMinOut, float *newMaxOut) {
  for (int level = 1; level < m_coarseTreeData.getSize(); ++level) {
    MinMaxLevel &dst = m_coarseTreeData[level];
    x0 /= 2;
    x1 /= 2;
    z0 /= 2;
    z1 /= 2;
    for (int x = x0; x <= x1; ++x) {
      int cx = 2 * x;
      for (int z = z0; z <= z1; ++z) {

        int cz = 2 * z;
        hkUint16 min0 = m_coarseTreeData[level - 1].getExtreme<true>(cx, cz);
        hkUint16 min1 =
            m_coarseTreeData[level - 1].getExtreme<true>(cx + 1, cz);
        hkUint16 min2 =
            m_coarseTreeData[level - 1].getExtreme<true>(cx + 1, cz + 1);
        hkUint16 min3 =
            m_coarseTreeData[level - 1].getExtreme<true>(cx, cz + 1);
        hkUint16 max0 = m_coarseTreeData[level - 1].getExtreme<false>(cx, cz);
        hkUint16 max1 =
            m_coarseTreeData[level - 1].getExtreme<false>(cx + 1, cz);
        hkUint16 max2 =
            m_coarseTreeData[level - 1].getExtreme<false>(cx + 1, cz + 1);
        hkUint16 max3 =
            m_coarseTreeData[level - 1].getExtreme<false>(cx, cz + 1);
        int index = 4 * (x * dst.m_zRes + z);
        dst.m_minMaxData[index] = min0 | (hkUint32(min1) << 16);
        dst.m_minMaxData[index + 1] = min2 | (hkUint32(min3) << 16);
        dst.m_minMaxData[index + 2] = max0 | (hkUint32(max1) << 16);
        dst.m_minMaxData[index + 3] = max2 | (hkUint32(max3) << 16);
      }
    }
  }
  hkVector4f minHeights, maxHeights;
  minHeights.setZero();
  maxHeights.setZero();
  const MinMaxLevel &root = m_coarseTreeData.back();
  if (static_cast<hkUint16>(0) < root.m_xRes &&
      static_cast<hkUint16>(0) < root.m_zRes) {
    hkSimdFloat32 scale = hkSimdFloat32::fromFloat(m_multiplier);
    hkIntVector data, zero, low, high;
    data.loadNotAligned<4>(root.m_minMaxData.begin());
    zero.setZero();
    low.setCombineHead16To32(zero, data);

    minHeights = unpackHeights(low);
    minHeights.setAddMul(m_offset, minHeights, scale);
    high.setCombineTail16To32(zero, data);
    maxHeights = unpackHeights(high);
    maxHeights.setAddMul(m_offset, maxHeights, scale);
  }
  *newMinOut = minHeights.horizontalMin<4>().getReal();
  *newMaxOut = maxHeights.horizontalMax<4>().getReal();
}
}   // namespace f4m_1417c3040
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1417c3750
namespace f4m_1417c3750 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x1417c3750
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

class hknpMinMaxQuadTree
{
public:
    struct MinMaxLevel
    {
        hkArray<unsigned int, hkContainerHeapAllocator> m_minMaxData;
        hkUint16                                        m_xRes;
        hkUint16                                        m_zRes;
    };
};

template hknpMinMaxQuadTree::MinMaxLevel& hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_1417c3750

// @f4 0x1417c37c0
namespace f4m_1417c37c0 {
struct HashSlot_1417c37c0
{
    uint32_t value;
};

struct HashTable_1417c37c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_1417c37c0* slot, void* key, HashTable_1417c37c0* table, int capacity, int mode);

HashSlot_1417c37c0* FUN_1417c37c0(HashTable_1417c37c0* table, HashSlot_1417c37c0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        FUN_1414d7140(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417c37c0

// @f4 0x1417c3810
namespace f4m_1417c3810 {
// src: PC_PDB_2019 0x1417c3810

class hkMemoryAllocator;

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() {
        return DAT_14382a4d0;
    }
};

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase()
        : m_data(nullptr), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    T& expandOne();
};

class hknpMinMaxQuadTree {
public:
    struct MinMaxLevel {
        hkArray<unsigned int, hkContainerHeapAllocator> m_minMaxData;
        unsigned short m_xRes;
        unsigned short m_zRes;
    };
};

template <>
hknpMinMaxQuadTree::MinMaxLevel& hkArray<hknpMinMaxQuadTree::MinMaxLevel, hkContainerHeapAllocator>::expandOne() {
    if (m_size == (m_capacityAndFlags & CAPACITY_MASK)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(hknpMinMaxQuadTree::MinMaxLevel));
    }
    new (&m_data[m_size]) hknpMinMaxQuadTree::MinMaxLevel();
    return m_data[m_size++];
}
}   // namespace f4m_1417c3810

// @f4 0x1417c3890
namespace f4m_1417c3890 {
struct HashSlot_1417c37c0;
struct HashTable_1417c37c0;

extern uint8_t DAT_14382a4d0;

struct SourceObject_1417c3890 {
    uint32_t unk00;  
    uint32_t unk04;  
    uint32_t unk08;  
    int length;      
};
void FUN_1414d7140(HashSlot_1417c37c0*,void*,HashTable_1417c37c0*,int,int);

int* FUN_1417c3890(SourceObject_1417c3890* source, int* out, int limit)
{
    int length = source->length & 0x3fffffff;
    if (length < limit) {
        FUN_1414d7140((HashSlot_1417c37c0*)out, (void*)&DAT_14382a4d0, (HashTable_1417c37c0*)source, limit, 0x18);
        return out;
    }
    *out = 0;
    return out;
}
}   // namespace f4m_1417c3890

// @f4 0x1417c39f0
namespace f4m_1417c39f0 {
namespace hkAabbUtil
{
// src: PC_PDB_2019 0x1417c39f0
void calcAabb(hkVector4f const* vertexArray, int numVertices, hkAabb& aabbOut)
{
    aabbOut.m_min.setConstant<HK_QUADREAL_MAX>();
    aabbOut.m_max.setNeg<4>(aabbOut.m_min);
    if (numVertices > 0)
    {
        for (int vertexIndex = 0; vertexIndex < numVertices; ++vertexIndex)
        {
            const hkVector4f& vertex = vertexArray[vertexIndex];
            aabbOut.m_min.setMin(aabbOut.m_min, vertex);
            aabbOut.m_max.setMax(aabbOut.m_max, vertex);
        }

        aabbOut.m_min.zeroComponent<3>();
        aabbOut.m_max.zeroComponent<3>();
    }
}
}
}   // namespace f4m_1417c39f0

// @f4 0x1417c3a70
namespace f4m_1417c3a70 {
struct hkVector4f
{
    __m128 m_quad;
};

extern "C" extern const hkVector4f DAT_143828660[]; // g_vectorfConstants[33]

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkAabbUtil
{
    static void calcAabb(hkVector4f const* const* vectorArray, int numVertices, hkAabb& aabbOut); // src: PC_PDB_2019 0x1417c3a70
};

void FUN_1417c3a70(hkVector4f const* const* vectorArray, int numVertices, hkAabb& aabbOut) // src: PC_PDB_2019 0x1417c3a70
{
    __m128 v4;

    aabbOut.m_min.m_quad = DAT_143828660[0].m_quad;
    __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 0x1);
    mask = _mm_shuffle_epi32(mask, _MM_SHUFFLE(0, 0, 0, 0));
    v4 = _mm_xor_ps(aabbOut.m_min.m_quad, _mm_castsi128_ps(mask));
    aabbOut.m_max.m_quad = v4;

    if (numVertices > 0)
    {
        __int64 count = numVertices;
        __int64 i = 0;
        if (count > 0)
        {
            __m128 m_quad = _mm_load_ps((const float*)&aabbOut.m_min.m_quad);
            do
            {
                const hkVector4f* vertex = vectorArray[i++];
                m_quad = _mm_min_ps(m_quad, vertex->m_quad);
                aabbOut.m_min.m_quad = m_quad;
                v4 = _mm_max_ps(v4, vertex->m_quad);
                aabbOut.m_max.m_quad = v4;
            } while (i < count);
        }
        _mm_store_si128((__m128i*)&aabbOut.m_min.m_quad, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(aabbOut.m_min.m_quad), 4), 4));
        _mm_store_si128((__m128i*)&aabbOut.m_max.m_quad, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(aabbOut.m_max.m_quad), 4), 4));
    }
}
}   // namespace f4m_1417c3a70

// @f4 0x1417c3ca0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1417c3ca0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


namespace hkAabbUtil {
void calcAabb(const hkQsTransformf &bvToWorld, const hkAabb &aabb, hkAabb &aabbOut);
}

// src: PC_PDB_2019 0x1417c3ca0
void hkAabbUtil::calcAabb(const hkQsTransformf &bvToWorld, const hkAabb &aabb, hkAabb &aabbOut) {
    hkTransformf transform;
    bvToWorld.copyToTransformNoScale(transform);
    const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f center;
    center.setAdd(aabb.m_min, aabb.m_max);
    hkVector4f halfExtents;
    halfExtents.setSub(aabb.m_max, aabb.m_min);
    center.mul(half);
    halfExtents.mul(half);
    center.mul(bvToWorld.m_scale);
    halfExtents.mul(bvToWorld.m_scale);
    halfExtents.setAbs(halfExtents);
    const hkRotationf &r = transform.getRotation();
    hkVector4f x, y, z;
    x.setBroadcast<0>(halfExtents);
    y.setBroadcast<1>(halfExtents);
    z.setBroadcast<2>(halfExtents);
    x.mul(r.getColumn<0>());
    z.mul(r.getColumn<2>());
    y.mul(r.getColumn<1>());
    x.setAbs(x);
    z.setAbs(z);
    y.setAbs(y);
    hkVector4f extents;
    extents.setAdd(y, x);
    extents.add(z);
    hkVector4f worldCenter;
    worldCenter._setTransformedPos(transform, center);
    aabbOut.m_max.setAdd(worldCenter, extents);
    hkVector4f negExtents;
    negExtents.setNeg<4>(extents);
    aabbOut.m_min.setAdd(negExtents, worldCenter);
}
}   // namespace f4m_1417c3ca0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1417c3db0
namespace f4m_1417c3db0 {
namespace hkAabbUtil {
inline void calcAabbTransform(const hkTransformf& bvToWorld, const hkAabb& aabb, hkAabb& aabbOut) {
    hkVector4f center;
    aabb.getCenter(center);
    hkVector4f halfExtents;
    aabb.getHalfExtents(halfExtents);
    halfExtents.setAbs(halfExtents);

    hkVector4f extentX;
    extentX.setMul(bvToWorld.getRotation().getColumn<0>(), halfExtents.getComponent<0>());
    hkVector4f extentY;
    extentY.setMul(bvToWorld.getRotation().getColumn<1>(), halfExtents.getComponent<1>());
    hkVector4f extentZ;
    extentZ.setMul(bvToWorld.getRotation().getColumn<2>(), halfExtents.getComponent<2>());
    extentX.setAbs(extentX);
    extentY.setAbs(extentY);
    extentZ.setAbs(extentZ);
    hkVector4f worldExtents;
    worldExtents.setAdd(extentY, extentX);
    worldExtents.add(extentZ);

    hkVector4f worldCenter;
    worldCenter._setTransformedPos(bvToWorld, center);
    aabbOut.m_max.setAdd(worldCenter, worldExtents);
    hkVector4f negativeExtents;
    negativeExtents.setNeg<4>(worldExtents);
    aabbOut.m_min.setAdd(negativeExtents, worldCenter);
}

// src: PC_PDB_2019 0x1417c3db0
void calcAabb(const hkQTransform& bvToWorld, const hkAabb& aabb, hkAabb& aabbOut) {
    hkTransformf bBvToWorldNoScale;
    bBvToWorldNoScale.setRotation(bvToWorld.getRotation());
    bBvToWorldNoScale.setTranslation(bvToWorld.getTranslation());
    calcAabbTransform(bBvToWorldNoScale, aabb, aabbOut);
}
}
}   // namespace f4m_1417c3db0

// @f4 0x1417c3ec0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1417c3ec0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkSweptTransformf
{
public:
    hkVector4f m_centerOfMass0;
    hkVector4f m_centerOfMass1;
    hkQuaternionf m_rotation0;
    hkQuaternionf m_rotation1;
    hkVector4f m_centerOfMassLocal;

    __forceinline void _approxTransformAt(hkSimdFloat32Parameter time, hkTransformf& transform) const
    {
        hkSimdFloat32 fraction;
        fraction.setSub(time, m_centerOfMass0.getComponent<3>());
        fraction.mul(m_centerOfMass1.getComponent<3>());
        hkQuaternionf rotation;
        rotation.m_vec.setInterpolate(m_rotation0.m_vec, m_rotation1.m_vec, fraction);
        rotation.normalize();
        transform.setRotation(rotation);
        transform.getTranslation().setInterpolate(m_centerOfMass0, m_centerOfMass1, fraction);
        hkVector4f rotatedCenter;
        rotatedCenter._setRotatedDir(transform.getRotation(), m_centerOfMassLocal);
        transform.getTranslation().sub(rotatedCenter);
    }
};

class hkMotionState
{
public:
    hkTransformf m_transform;
    hkSweptTransformf m_sweptTransform;
    hkVector4f m_deltaAngle;
};

namespace hkAabbUtil
{
struct OffsetAabbInput
{
    const hkMotionState* m_motionState;
    hkTransformf m_transforms[4];
    int m_numTransforms;
    hkTransformf m_startTransform;
    hkTransformf m_endTransformInv;
};

// src: PC_PDB_2019 0x1417c3ec0
void initOffsetAabbInput(const hkMotionState* motionState, OffsetAabbInput& input)
{
    input.m_motionState = motionState;
    input.m_endTransformInv.setInverse(motionState->m_transform);

    const hkSweptTransformf& swept = motionState->m_sweptTransform;
    swept._approxTransformAt(swept.m_centerOfMass0.getComponent<3>(), input.m_startTransform);
    hkVector4f endCenter;
    endCenter.load<4>(&swept.m_centerOfMass1(0));
    const hkSimdFloat32 invDeltaTime = endCenter.getComponent<3>();
    if (invDeltaTime.isNotEqualZero())
    {
        const hkSimdFloat32 angle = motionState->m_deltaAngle.getComponent<3>();
        hkSimdFloat32 deltaTime;
        deltaTime.setReciprocal(invDeltaTime);
        const hkSimdFloat32 smallAngle = hkSimdFloat32::fromFloat(0.3926990817f);
        if (angle.isLessEqual(smallAngle))
        {
            hkSimdFloat32 expansion;
            expansion.setReciprocal(hkSimdFloat32::getConstant<HK_QUADREAL_1>() -
                                    (angle * angle) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            input.m_transforms[0] = input.m_startTransform;
            input.m_transforms[0].getTranslation().setComponent<3>(expansion);
            input.m_numTransforms = 1;
            return;
        }

        if (angle.isLessEqual(hkSimdFloat32::getConstant<HK_QUADREAL_PI_QUARTER>()))
        {
            hkVector4f startCenter;
            startCenter.load<4>(&swept.m_centerOfMass0(0));
            hkSimdFloat32 midpoint;
            midpoint.setAddMul(startCenter.getComponent<3>(), deltaTime,
                              hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            swept._approxTransformAt(midpoint, input.m_transforms[0]);
            const hkSimdFloat32 halfAngleSquared =
                (angle * angle) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>();
            hkSimdFloat32 expansion;
            expansion.setReciprocal(hkSimdFloat32::getConstant<HK_QUADREAL_1>() -
                                    halfAngleSquared * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            input.m_transforms[0].getTranslation().setComponent<3>(expansion);
            input.m_numTransforms = 1;
            return;
        }
        const hkSimdFloat32 steps = (smallAngle + angle) / smallAngle;
        hkSimdFloat32 stepFraction;
        stepFraction.setReciprocal(steps);
        input.m_numTransforms = 0;
        hkSimdFloat32 step = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        const hkSimdFloat32 expansion = hkSimdFloat32::fromFloat(1.0824f);
        for (; step.isLess(steps); step.add(hkSimdFloat32::getConstant<HK_QUADREAL_2>()))
        {
            const hkSimdFloat32 time =
                (stepFraction * step) * deltaTime + swept.m_centerOfMass0.getComponent<3>();
            hkTransformf& sample = input.m_transforms[input.m_numTransforms++];
            swept._approxTransformAt(time, sample);
            sample.getTranslation().setComponent<3>(expansion);
        }
    }
    else
    {
        input.m_numTransforms = 0;
    }
}
}
}   // namespace f4m_1417c3ec0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
