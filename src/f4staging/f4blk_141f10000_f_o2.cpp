// src/f4staging/f4blk_141f10000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141f1f140
namespace f4m_141f1f140 {
struct hkVector4d;
struct hkContainerHeapAllocator;

template <typename T, typename A>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void DestroyObject();

    union {
        uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_refCount;
            uint16_t m_sizeAndFlags;
        };
    };

    void removeReference()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = m_memSizeAndRefCount;
            newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffffu);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xffffu) == 0) {
            DestroyObject();
        }
    }
};

namespace hkcdPlanarGeometry {

struct VertexStorage : hkReferencedObject, hkArray<hkVector4d, hkContainerHeapAllocator> {
};

}  // namespace hkcdPlanarGeometry

template <typename T>
struct hkRefPtr {
    T* m_pntr;

    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f1f140
template <>
void hkRefPtr<hkcdPlanarGeometry::VertexStorage>::setAndDontIncrementRefCount(hkcdPlanarGeometry::VertexStorage* e)
{
    if (m_pntr != nullptr && m_pntr != e) {
        hkcdPlanarGeometry::VertexStorage* old = m_pntr;
        if (old->m_sizeAndFlags != 0) {
            old->removeReference();
        }
    }
    m_pntr = e;
}
}   // namespace f4m_141f1f140

// @f4 0x141f1f980
namespace f4m_141f1f980 {
// void hkcdMathErrorBoundsCalculator::Vector::setFlipSign(hkcdMathErrorBoundsCalculator::Vector const& v, hkVector4dComparison const& m)
// src: PC_PDB_2019 0x141f1f980
struct hkVector4d_141f1f980
{
    __m128d xy;
    __m128d zw;
};

struct hkVector4dComparison_141f1f980
{
    __m128d xy;
    __m128d zw;
};

struct Vector_141f1f980
{
    hkVector4d_141f1f980 m_val;
    hkVector4d_141f1f980 m_err;
    void FUN_141f1f980(const Vector_141f1f980& v, const hkVector4dComparison_141f1f980& m);
};

void Vector_141f1f980::FUN_141f1f980(const Vector_141f1f980& v, const hkVector4dComparison_141f1f980& m)
{
    const __m128i s0 = _mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(m.xy), 63), 63);
    const __m128i s1 = _mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(m.zw), 63), 63);
    m_val.xy = _mm_xor_pd(_mm_castsi128_pd(s0), v.m_val.xy);
    m_val.zw = _mm_xor_pd(_mm_castsi128_pd(s1), v.m_val.zw);
    m_err = v.m_err;
}
}   // namespace f4m_141f1f980

// @f4 0x141f1fa20
namespace f4m_141f1fa20 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkcdPlanarGeometryPrimitives
{
    namespace Collection_28
    {
        struct Block
        {
            uint32_t unknown000;
            uint32_t unknown004;
            uint32_t unknown008;
        };
    }
}

void FUN_141f1fa20(hkcdPlanarGeometryPrimitives::Collection_28::Block* object)
{
    uint32_t index = object->unknown008;
    object->unknown000 |= 0x80000000;
    index--;
    ((&object->unknown000)[index]) |= 0x80000000;
}
}   // namespace f4m_141f1fa20

// @f4 0x141f1faa0
namespace f4m_141f1faa0 {
struct Object_141f1faa0 {
    uint64_t first;
    uint64_t second;
};

void FUN_141f1faa0(Object_141f1faa0* out, uint64_t value)
{
    uint64_t stored = value;
    __m128i v = _mm_loadl_epi64((__m128i*)&stored);
    v = _mm_unpacklo_epi64(v, _mm_setzero_si128());
    _mm_store_si128((__m128i*)out, v);
}
}   // namespace f4m_141f1faa0

// @f4 0x141f1fac0
namespace f4m_141f1fac0 {
struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class hkVector4d
{
public:
    hkQuadDouble64 m_quad;
};

class hkRotationd
{
public:
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

class hkTransformd
{
public:
    void setIdentity();

    hkRotationd m_rotation;
    hkVector4d m_translation;
};

extern const hkVector4d DAT_143828b90;
extern const hkVector4d DAT_143828bb0;
extern const hkVector4d DAT_143828bd0;

// src: PC_PDB_2019 0x141f1fac0
void hkTransformd::setIdentity()
{
    m_rotation.m_col0 = DAT_143828b90;
    m_rotation.m_col1 = DAT_143828bb0;
    m_rotation.m_col2 = DAT_143828bd0;
    m_translation.m_quad.xy = _mm_setzero_pd();
    m_translation.m_quad.zw = _mm_setzero_pd();
}
}   // namespace f4m_141f1fac0

// @f4 0x141f1fb10
namespace f4m_141f1fb10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkcdPlanarGeometryPolygonCollection
{
struct Polygon
{
    uint32_t m_materialId;
    uint32_t m_posCellId;
    uint32_t m_negCellId;
    uint32_t m_supportId;
};
}

void FUN_141f1fb10(hkcdPlanarGeometryPolygonCollection::Polygon* const object, int mtlId)
{
    object->m_materialId &= 0xe0000000;
    object->m_materialId |= mtlId & 0x1fffffff;
}
}   // namespace f4m_141f1fb10
