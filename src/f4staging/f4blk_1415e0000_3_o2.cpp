// src/f4staging/f4blk_1415e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x1415e3890
namespace f4m_1415e3890 {
namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabb, hkAabb& result);
}

extern const __m128 DAT_143828570;

struct ScaledMeshTransformData
{
    hkTransformf m_transform;
    __m128 m_scale;
};

namespace hknpCompressedMeshShapeInternals
{

struct GetClosestPointsToMeshQueryBase
{
    uint8_t m_unk00[0x148];
    const ScaledMeshTransformData* m_transformData;
    uint8_t m_unk150[0x70];
};

struct GetClosestPointsToMeshQueryScaled : GetClosestPointsToMeshQueryBase
{
    hkTransformf m_bToA;
    uint8_t m_unk200[0x10];

    hkSimdFloat32 distanceSquared(const hkAabb& aabbA, const hkAabb& aabbB) const;
};

// src: PC_PDB_2019 0x1415e3890
hkSimdFloat32 GetClosestPointsToMeshQueryScaled::distanceSquared(const hkAabb& aabbA, const hkAabb& aabbB) const
{
    const ScaledMeshTransformData* transformData = m_transformData;
    hkAabb scaledAabbA;
    scaledAabbA.m_max.m_quad = _mm_mul_ps(aabbA.m_max.m_quad, transformData->m_scale);
    scaledAabbA.m_min.m_quad = _mm_mul_ps(aabbA.m_min.m_quad, transformData->m_scale);

    hkAabb aabbBinA;
    hkAabbUtil::calcAabb(m_bToA, aabbB, aabbBinA);

    __m128 centerB = _mm_mul_ps(_mm_add_ps(aabbBinA.m_max.m_quad, aabbBinA.m_min.m_quad), DAT_143828570);
    __m128 halfExtents = _mm_mul_ps(_mm_sub_ps(aabbBinA.m_max.m_quad, aabbBinA.m_min.m_quad), DAT_143828570);

    hkAabb aabbSum;
    aabbSum.m_min.m_quad = _mm_sub_ps(scaledAabbA.m_min.m_quad, halfExtents);
    aabbSum.m_max.m_quad = _mm_add_ps(halfExtents, scaledAabbA.m_max.m_quad);

    __m128 projection = _mm_min_ps(aabbSum.m_max.m_quad, _mm_max_ps(aabbSum.m_min.m_quad, centerB));
    __m128 diff = _mm_sub_ps(centerB, projection);
    __m128 diffSq = _mm_mul_ps(diff, diff);

    hkSimdFloat32 result;
    result.m_real = _mm_add_ps(
        _mm_add_ps(
            _mm_shuffle_ps(diffSq, diffSq, 0x55),
            _mm_shuffle_ps(diffSq, diffSq, 0x00)),
        _mm_shuffle_ps(diffSq, diffSq, 0xaa));
    return result;
}

}
}   // namespace f4m_1415e3890

// @f4 0x1415e3930
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415e3930 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkAabbUtil {
    void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

struct Obj_1415e3930 {
    char pad[0x1c0];
    hkTransformf m_transform;

    hkSimdFloat32 FUN_1415e3930(const hkAabb& queryAabb, const hkAabb& localAabb);
};

hkSimdFloat32 Obj_1415e3930::FUN_1415e3930(const hkAabb& queryAabb, const hkAabb& localAabb) {
    hkAabb worldAabb;
    hkAabbUtil::calcAabb(m_transform, localAabb, worldAabb);
    hkVector4f center;
    center.setAdd(worldAabb.m_max, worldAabb.m_min);
    center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f halfExtents;
    halfExtents.setSub(worldAabb.m_max, worldAabb.m_min);
    halfExtents.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f minV, maxV;
    minV.setSub(queryAabb.m_min, halfExtents);
    maxV.setAdd(queryAabb.m_max, halfExtents);
    hkVector4f clamped;
    clamped.setMax(minV, center);
    clamped.setMin(maxV, clamped);
    hkVector4f diff;
    diff.setSub(center, clamped);
    return diff.lengthSquared<3>();
}
}   // namespace f4m_1415e3930
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415e3a40
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1415e3a40 {
// src: reasoned from the zero, one, and two vectors used by the codec.
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#undef hkSse_floatTwo
#undef g_vectorfConstants

// src: PC_PDB_2019 0x1415e3a40
class hkcdStaticMeshTreeBase
{
public:
    template <typename Storage, int XBits, int YBits>
    struct VertexCODEC
    {
        static void encode(const hkAabb& aabb, const hkVector4f& vertex, Storage& output);
    };
};

// src: PC_PDB_2019 0x1415e3a40
template <>
void hkcdStaticMeshTreeBase::VertexCODEC<unsigned short, 5, 5>::encode(
    const hkAabb& aabb, const hkVector4f& vertex, unsigned short& output)
{
    hkVector4f delta;
    delta.setSub(aabb.m_max, aabb.m_min);
    delta.setMax(delta, hkVector4f::getConstant<HK_QUADREAL_0>());

    hkVector4f invDelta;
    invDelta.setReciprocal<HK_ACC_MID, HK_DIV_SET_ZERO>(delta);

    hkVector4f offset;
    offset.setSub(vertex, aabb.m_min);

    hkVector4f fractions;
    fractions.setMul(offset, invDelta);
    fractions.setClampedZeroOne(fractions);

    const unsigned short x = static_cast<unsigned short>(fractions.getComponent<0>().getReal() * 31.0f + 0.5f);
    const unsigned short y = static_cast<unsigned short>(fractions.getComponent<1>().getReal() * 31.0f + 0.5f);
    const unsigned short z = static_cast<unsigned short>(fractions.getComponent<2>().getReal() * 63.0f + 0.5f);
    output = static_cast<unsigned short>(((z << 5 | y) << 5) | x);
}
}   // namespace f4m_1415e3a40
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1415e3e10
namespace f4m_1415e3e10 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;
    Section& operator=(const Section& rhs_) { m_firstPackedVertex = rhs_.m_firstPackedVertex; m_sharedVertices = rhs_.m_sharedVertices; m_primitives = rhs_.m_primitives; m_dataRuns = rhs_.m_dataRuns; m_numPackedVertices = rhs_.m_numPackedVertices; m_numSharedIndices = rhs_.m_numSharedIndices; m_leafIndex = rhs_.m_leafIndex; m_page = rhs_.m_page; m_flags = rhs_.m_flags; m_layerData = rhs_.m_layerData; m_unusedData = rhs_.m_unusedData; memcpy(m_domain, rhs_.m_domain, sizeof(m_domain)); memcpy(m_codecParms, rhs_.m_codecParms, sizeof(m_codecParms)); return *this; }
};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
struct Slot {
    float m_header[8];
    int m_index;
    Slot& operator=(const Slot& rhs_) { m_index = rhs_.m_index; memcpy(m_header, rhs_.m_header, sizeof(m_header)); return *this; }
    Slot(const Slot& rhs_) { m_index = rhs_.m_index; memcpy(m_header, rhs_.m_header, sizeof(m_header)); }
    Slot() {}
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;

    unsigned int enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to,
                              const hkcdStaticTree::Slot& ctx);
};
} // namespace hknpCompressedMeshShapeInternals

// src: PC_PDB_2019 0x1415e3e10
uint32_t hknpCompressedMeshShapeInternals::BaseUnaryQuery::enterSubTree(
    const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Slot& ctx)
{
    unsigned int ret_p2;
    if (m_mask) {
        int bit = (&ctx.m_index)[0];
        
        auto t1 = m_mask->m_owner->m_storage->m_wordBase;
        long long wordBase = (t1) << 3;
        
        if (!((m_mask->m_bits[wordBase + (bit / 32)] >> (bit % 32)) & 1)) {
            { ret_p2 = 0; {
              goto tail_p2;
            } }
        }
    }
    const hknpCompressedMeshShapeTree* tree = m_tree;
    {
      int32_t index = (int32_t)(to - ((const hkcdStaticMeshTreeBase::Section*)((&tree->m_sections.m_data)[0])));
      if (index != m_sectionIndex || m_lastIndex != index) {
          m_section = ((const hkcdStaticMeshTreeBase::Section*)(tree->m_sections.m_data)) + index;
          m_lastIndex = index;
          m_sectionIndex = index;
          __declspec(align(16)) const hkcdStaticMeshTreeBase::Section* sec = m_section;
          m_packedVertices = (&tree->m_packedVertices.m_data)[0] + sec->m_firstPackedVertex;
          m_dataRunBase = ((&tree->m_dataRunBase.m_data)[0]) + (sec->m_page << 16);
          m_sharedIndices = ((tree->m_sharedIndices.m_data)) + ((&sec->m_sharedVertices)[0] >> 8);
          m_dataRuns = (&tree->m_dataRuns.m_data)[0] + ((&sec->m_dataRuns)[0] >> 8);
          m_numShared = (&sec->m_sharedVertices)[0] & 0xff;
          m_primitives = (&tree->m_primitives.m_data)[0] + (sec->m_primitives >> 8);
          m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
          {
            __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                      _mm_load_ss(&sec->m_codecParms[5]));
            m_codecHigh = hi;
          }
          _mm_store_si128((__m128i*)&m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_codecHigh), 4), 4));
          const uint16_t* indices = m_sharedIndices;
          m_sharedIndices = indices - (unsigned char)m_section->m_sharedVertices;
      }
    }
    ret_p2 = 1;
    
    tail_p2:
    return ret_p2;
}
}   // namespace f4m_1415e3e10

// @f4 0x1415e3f90
namespace f4m_1415e3f90 {
struct hkcdRay;

// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {};
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct RayCastQueryBase : BaseUnaryQuery {
    unsigned int enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to,
                              const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx, hkcdRay& ray);
};
} // namespace hknpCompressedMeshShapeInternals

// src: PC_PDB_2019 0x1415e3f90
uint32_t hknpCompressedMeshShapeInternals::RayCastQueryBase::enterSubTree(
    const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx, hkcdRay& ray)
{
    if (m_mask) {
        int bit = ctx.m_index;
        
        const long long wordBase = m_mask->m_owner->m_storage->m_wordBase << 3;
        
        if (!((m_mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
            return 0;
    }
    const hknpCompressedMeshShapeTree* tree = m_tree;
    const int32_t index = static_cast<int32_t>(to - tree->m_sections.m_data);
    if (index != m_sectionIndex || m_lastIndex != index) {
        m_section = tree->m_sections.m_data + index;
        m_lastIndex = index;
        m_sectionIndex = index;
        const hkcdStaticMeshTreeBase::Section* sec = m_section;
        m_packedVertices = tree->m_packedVertices.m_data + sec->m_firstPackedVertex;
        m_dataRunBase = tree->m_dataRunBase.m_data + (sec->m_page << 16);
        m_sharedIndices = tree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
        m_dataRuns = tree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
        m_numShared = sec->m_sharedVertices & 0xff;
        m_primitives = tree->m_primitives.m_data + (sec->m_primitives >> 8);
        m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
        {
          __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                    _mm_load_ss(&sec->m_codecParms[5]));
          m_codecHigh = hi;
        }
        _mm_store_si128((__m128i*)&m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_codecHigh), 4), 4));
        const uint16_t* indices = m_sharedIndices;
        m_sharedIndices = indices - (unsigned char)m_section->m_sharedVertices;
    }
    return 1;
}
}   // namespace f4m_1415e3f90
