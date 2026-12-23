// src/f4staging/f4blk_141e60000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x141e67ac0
namespace f4m_141e67ac0 {
class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
    }
    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setZero()
    {
        m_quad = _mm_setzero_ps();
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkPackedVector3 {
    short m_values[4];

    __forceinline void unpack(hkVector4f& vOut) const
    {
        __m128i zero = _mm_setzero_si128();
        __m128i packed = _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double*>(m_values)));
        __m128i unpacked = _mm_unpacklo_epi16(zero, packed);
        __m128 scale = _mm_castsi128_ps(_mm_shuffle_epi32(unpacked, _MM_SHUFFLE(3, 3, 3, 3)));
        vOut.m_quad = _mm_mul_ps(scale, _mm_cvtepi32_ps(unpacked));
    }
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    __forceinline void multiplyVector(const hkVector4f& v, hkVector4f& resultOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(v);
        hkVector4f yb; yb.setBroadcast<1>(v);
        hkVector4f zb; zb.setBroadcast<2>(v);
        hkVector4f wb; wb.setBroadcast<3>(v);
        hkVector4f t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        t0.addMul(wb, m_col3);
        resultOut = t0;
    }

    __forceinline void rotateDir(const hkVector4f& b, hkVector4f& out) const
    {
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 r0 = _mm_mul_ps(m_col0.m_quad, b0);
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 r1 = _mm_mul_ps(m_col1.m_quad, b1);
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        const __m128 r2 = _mm_mul_ps(m_col2.m_quad, b2);
        out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

static __forceinline void Prefetch128(const void* p)
{
    _mm_prefetch(static_cast<const char*>(p), _MM_HINT_NTA);
}

class hclBoneSpaceDeformer {
public:
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        uint16_t m_vertexIndices[4];
        uint16_t m_boneIndices[16];
        uint8_t m_padding[8];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        uint16_t m_vertexIndices[5];
        uint16_t m_boneIndices[15];
        uint8_t m_padding[8];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];
    };
    struct OneBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 1 };
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };
    struct LocalBlockP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockPN {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct LocalBlockPNT {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
    };
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct LocalBlockUnpackedPNT {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
    };
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT, class ENTRY>
    static void _boneSpaceDeformBlock(
        const BLOCK* currentBlendValues,
        const ENTRY* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    static void _boneSpaceDeformOneBlendBlock(
        const BLOCK* currentBlendValues,
        const OneBlendEntryBlock* current1BlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    hkArray<FourBlendEntryBlock> m_fourBlendEntries;
    hkArray<ThreeBlendEntryBlock> m_threeBlendEntries;
    hkArray<TwoBlendEntryBlock> m_twoBlendEntries;
    hkArray<OneBlendEntryBlock> m_oneBlendEntries;
    hkArray<uint8_t> m_controlBytes;
    uint16_t m_startVertexIndex;
    uint16_t m_endVertexIndex;
    uint16_t m_batchSizeSpu;
    bool m_partialWrite;
};

namespace hclNSBoneSpaceDeformer {
    struct IgnoreComponent {
    };

    struct BaseComponent {
    };

    struct PackedBlockData {
        const hkPackedVector3* m_currentPacked;
        __forceinline PackedBlockData(const hkPackedVector3* p = 0) : m_currentPacked(p) {}
        __forceinline void unpack(hkVector4f& vOut) const { m_currentPacked->unpack(vOut); }
        __forceinline void next() { m_currentPacked++; }
    };

    struct UnpackedBlockData {
        const hkVector4f* m_currentUnpacked;
        __forceinline UnpackedBlockData(const hkVector4f* p = 0) : m_currentUnpacked(p) {}
        __forceinline void unpack(hkVector4f& vOut) const { vOut = *m_currentUnpacked; }
        __forceinline void next() { m_currentUnpacked++; }
    };

    struct FloatComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        explicit FloatComponent(const hclVectorBuffer& vectorBuffer) : m_vectorBuffer(vectorBuffer) {}
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            float* p = reinterpret_cast<float*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                                m_vectorBuffer.m_stride * vertexIndex);
            _mm_store_sd(reinterpret_cast<double*>(p), _mm_castps_pd(v.m_quad));
            _mm_store_ss(p + 2, _mm_movehl_ps(v.m_quad, v.m_quad));
        }
    };

    struct SIMDComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        explicit SIMDComponent(const hclVectorBuffer& vectorBuffer) : m_vectorBuffer(vectorBuffer) {}
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            *reinterpret_cast<hkVector4f*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                           m_vectorBuffer.m_stride * vertexIndex) = v;
        }
    };
}

// src: PC_PDB_2019 0x141e67ac0
template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
    const BLOCK* currentBlendValues,
    const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices,
    const POS& positionAccess,
    const NRM& normalAccess,
    const TAN&,
    const BIT&)
{
    Prefetch128(current1BlendBlock);
    const hkVector4f* localPos = currentBlendValues->m_localPosition;
    DATA normalData(currentBlendValues->m_localNormal);
    const uint16_t* bones = current1BlendBlock->m_boneIndices;
    for (int v = 0; v < 16; v++) {
        uint32_t vertexIndex = current1BlendBlock->m_vertexIndices[v];
        const hkMatrix4f& m = compositeMatrices[*bones];
        const hkVector4f& pIn = *localPos;
        hkVector4f nIn; normalData.unpack(nIn);
        hkVector4f pOut; m.multiplyVector(pIn, pOut);
        hkVector4f nOut; m.rotateDir(nIn, nOut);
        positionAccess.store(vertexIndex, pOut);
        normalAccess.store(vertexIndex, nOut);
        localPos++;
        normalData.next();
        bones++;
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
    hclBoneSpaceDeformer::LocalBlockPN,
    hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent>(
    const hclBoneSpaceDeformer::LocalBlockPN*,
    const hclBoneSpaceDeformer::OneBlendEntryBlock*,
    const hkMatrix4f*,
    const hclNSBoneSpaceDeformer::FloatComponent&,
    const hclNSBoneSpaceDeformer::FloatComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e67ac0

// @f4 0x141e67ea0
namespace f4m_141e67ea0 {
class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
    }
    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setZero()
    {
        m_quad = _mm_setzero_ps();
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkPackedVector3 {
    short m_values[4];

    __forceinline void unpack(hkVector4f& vOut) const
    {
        __m128i zero = _mm_setzero_si128();
        __m128i packed = _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double*>(m_values)));
        __m128i unpacked = _mm_unpacklo_epi16(zero, packed);
        __m128 scale = _mm_castsi128_ps(_mm_shuffle_epi32(unpacked, _MM_SHUFFLE(3, 3, 3, 3)));
        vOut.m_quad = _mm_mul_ps(scale, _mm_cvtepi32_ps(unpacked));
    }
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    __forceinline void multiplyVector(const hkVector4f& v, hkVector4f& resultOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(v);
        hkVector4f yb; yb.setBroadcast<1>(v);
        hkVector4f zb; zb.setBroadcast<2>(v);
        hkVector4f wb; wb.setBroadcast<3>(v);
        hkVector4f t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        t0.addMul(wb, m_col3);
        resultOut = t0;
    }

    __forceinline void rotateDir(const hkVector4f& b, hkVector4f& out) const
    {
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 r0 = _mm_mul_ps(m_col0.m_quad, b0);
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 r1 = _mm_mul_ps(m_col1.m_quad, b1);
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        const __m128 r2 = _mm_mul_ps(m_col2.m_quad, b2);
        out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

static __forceinline void Prefetch128(const void* p)
{
    _mm_prefetch(static_cast<const char*>(p), _MM_HINT_NTA);
}

class hclBoneSpaceDeformer {
public:
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        uint16_t m_vertexIndices[4];
        uint16_t m_boneIndices[16];
        uint8_t m_padding[8];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        uint16_t m_vertexIndices[5];
        uint16_t m_boneIndices[15];
        uint8_t m_padding[8];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];
    };
    struct OneBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 1 };
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };
    struct LocalBlockP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockPN {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct LocalBlockPNT {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
    };
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct LocalBlockUnpackedPNT {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
    };
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT, class ENTRY>
    static void _boneSpaceDeformBlock(
        const BLOCK* currentBlendValues,
        const ENTRY* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    static void _boneSpaceDeformOneBlendBlock(
        const BLOCK* currentBlendValues,
        const OneBlendEntryBlock* current1BlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    hkArray<FourBlendEntryBlock> m_fourBlendEntries;
    hkArray<ThreeBlendEntryBlock> m_threeBlendEntries;
    hkArray<TwoBlendEntryBlock> m_twoBlendEntries;
    hkArray<OneBlendEntryBlock> m_oneBlendEntries;
    hkArray<uint8_t> m_controlBytes;
    uint16_t m_startVertexIndex;
    uint16_t m_endVertexIndex;
    uint16_t m_batchSizeSpu;
    bool m_partialWrite;
};

namespace hclNSBoneSpaceDeformer {
    struct IgnoreComponent {
    };

    struct BaseComponent {
    };

    struct PackedBlockData {
        const hkPackedVector3* m_currentPacked;
        __forceinline PackedBlockData(const hkPackedVector3* p = 0) : m_currentPacked(p) {}
        __forceinline void unpack(hkVector4f& vOut) const { m_currentPacked->unpack(vOut); }
        __forceinline void next() { m_currentPacked++; }
    };

    struct UnpackedBlockData {
        const hkVector4f* m_currentUnpacked;
        __forceinline UnpackedBlockData(const hkVector4f* p = 0) : m_currentUnpacked(p) {}
        __forceinline void unpack(hkVector4f& vOut) const { vOut = *m_currentUnpacked; }
        __forceinline void next() { m_currentUnpacked++; }
    };

    struct FloatComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        explicit FloatComponent(const hclVectorBuffer& vectorBuffer) : m_vectorBuffer(vectorBuffer) {}
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            float* p = reinterpret_cast<float*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                                m_vectorBuffer.m_stride * vertexIndex);
            _mm_store_sd(reinterpret_cast<double*>(p), _mm_castps_pd(v.m_quad));
            _mm_store_ss(p + 2, _mm_movehl_ps(v.m_quad, v.m_quad));
        }
    };

    struct SIMDComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        explicit SIMDComponent(const hclVectorBuffer& vectorBuffer) : m_vectorBuffer(vectorBuffer) {}
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            *reinterpret_cast<hkVector4f*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                           m_vectorBuffer.m_stride * vertexIndex) = v;
        }
    };
}

// src: PC_PDB_2019 0x141e67ea0
template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
    const BLOCK* currentBlendValues,
    const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices,
    const POS& positionAccess,
    const NRM& normalAccess,
    const TAN&,
    const BIT&)
{
    Prefetch128(current1BlendBlock);
    const hkVector4f* localPos = currentBlendValues->m_localPosition;
    DATA normalData(currentBlendValues->m_localNormal);
    const uint16_t* bones = current1BlendBlock->m_boneIndices;
    for (int v = 0; v < 16; v++) {
        uint32_t vertexIndex = current1BlendBlock->m_vertexIndices[v];
        const hkMatrix4f& m = compositeMatrices[*bones];
        const hkVector4f& pIn = *localPos;
        hkVector4f nIn; normalData.unpack(nIn);
        hkVector4f pOut; m.multiplyVector(pIn, pOut);
        hkVector4f nOut; m.rotateDir(nIn, nOut);
        positionAccess.store(vertexIndex, pOut);
        normalAccess.store(vertexIndex, nOut);
        localPos++;
        normalData.next();
        bones++;
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPN,
    hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPN*,
    const hclBoneSpaceDeformer::OneBlendEntryBlock*,
    const hkMatrix4f*,
    const hclNSBoneSpaceDeformer::FloatComponent&,
    const hclNSBoneSpaceDeformer::FloatComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e67ea0
