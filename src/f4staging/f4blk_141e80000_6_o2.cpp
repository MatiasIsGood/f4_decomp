// src/f4staging/f4blk_141e80000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e86440
namespace f4m_141e86440 {
extern "C" {
    extern __declspec(align(16)) const uint32_t DAT_142dbc410[4];
}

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

class hclObjectSpaceDeformer {
public:
    struct FourBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[64];
        uint8_t m_boneWeights[64];
    };
    struct ThreeBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[48];
        uint8_t m_boneWeights[48];
    };
    struct TwoBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[32];
        uint8_t m_boneWeights[32];
    };
    struct OneBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };
    struct LocalBlockP {
        hkPackedVector3 m_localPosition[16];
    };
    struct LocalBlockPN {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct LocalBlockPNT {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
    };
    struct LocalBlockPNTB {
        hkPackedVector3 m_localPosition[16];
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
    static void _objectSpaceDeformBlock(
        const BLOCK* currentBlendValues,
        const ENTRY* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
    hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
    hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
    hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
    hkArray<uint8_t, hkContainerHeapAllocator> m_controlBytes;
    uint16_t m_startVertexIndex;
    uint16_t m_endVertexIndex;
    uint16_t m_batchSizeSpu;
    hkBool m_partialWrite;
};

namespace hclNSObjectSpaceDeformer {
    struct IgnoreComponent {};
    struct BaseComponent {};

    struct PackedBlockData {
        const hkPackedVector3* m_currentPacked;
        __forceinline explicit PackedBlockData(const hkPackedVector3* p = nullptr)
        {
            m_currentPacked = p;
        }
        __forceinline void unpack(hkVector4f& vOut) const { m_currentPacked->unpack(vOut); }
        __forceinline void next() { m_currentPacked++; }
    };

    struct UnpackedBlockData {
        const hkVector4f* m_currentUnpacked;
        __forceinline explicit UnpackedBlockData(const hkVector4f* p = nullptr)
        {
            m_currentUnpacked = p;
        }
        __forceinline void unpack(hkVector4f& vOut) const { vOut = *m_currentUnpacked; }
        __forceinline void next() { m_currentUnpacked++; }
    };

    struct FloatComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        __forceinline void store(uint16_t vertexIndex, hkVector4fParameter v) const
        {
            hkFloat32* p = reinterpret_cast<hkFloat32*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                                        m_vectorBuffer.m_stride * vertexIndex);
            v.store<3, HK_IO_BYTE_ALIGNED>(p);
        }
    };
}
// src: PC_PDB_2019 0x141e86440
template <>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedP,
    hclNSObjectSpaceDeformer::UnpackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::TwoBlendEntryBlock>(
    const LocalBlockUnpackedP* currentBlendValues,
    const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSObjectSpaceDeformer::FloatComponent& positionAccess,
    const hclNSObjectSpaceDeformer::IgnoreComponent&,
    const hclNSObjectSpaceDeformer::IgnoreComponent&,
    const hclNSObjectSpaceDeformer::IgnoreComponent&)
{
    const char* pf = reinterpret_cast<const char*>(currentBlendBlock);
    Prefetch128(pf);
    Prefetch128(pf + 64);
    hclNSObjectSpaceDeformer::UnpackedBlockData posData(currentBlendValues->m_localPosition);
    const uint16_t* bones = currentBlendBlock->m_boneIndices;
    const uint8_t* weights = currentBlendBlock->m_boneWeights;
    hkSimdFloat32 inv255; inv255.m_real = _mm_set1_ps(1.0f / 255.0f);
    for (int v = 0; v < 16; v++) {
        uint16_t vertexIndex = currentBlendBlock->m_vertexIndices[v];
        hkVector4f pIn; posData.unpack(pIn);
        const hkMatrix4f& m0 = compositeMatrices[bones[0]];
        const hkMatrix4f& m1 = compositeMatrices[bones[1]];
        hkIntVector wInt;
        wInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(weights));
        wInt.setSplit8To32(wInt);
        hkVector4f wVec;
        hkQuadUint hi = _mm_srli_epi32(wInt.m_quad, 16);
        hkQuadUint lo = _mm_srli_epi32(_mm_slli_epi32(wInt.m_quad, 16), 16);
        wVec.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(hi), *reinterpret_cast<const __m128*>(DAT_142dbc410)), _mm_cvtepi32_ps(lo));
        wVec.mul(inv255);
        hkMatrix4f mBlend;
        mBlend.setMul(wVec.getComponent<0>(), m0);
        hkMatrix4f t1; t1.setMul(wVec.getComponent<1>(), m1);
        mBlend._add(t1);
        hkVector4f pOut; mBlend.transformPosition(pIn, pOut);
        bones += 2;
        weights += 2;
        posData.next();
        positionAccess.store(vertexIndex, pOut);
    }
}
}   // namespace f4m_141e86440

// @f4 0x141e865d0
namespace f4m_141e865d0 {
struct hclVectorBuffer
{
    unsigned char* m_buffer;
    unsigned int m_numVectors;
    unsigned char m_stride;
};

namespace hclNSObjectSpaceDeformer
{
    struct SIMDComponent
    {
        const hclVectorBuffer& m_vectorBuffer;
        void store(unsigned int vertexIndex, const hkVector4f& value) const
        {
            const unsigned int* index = &vertexIndex;
            const size_t offset = m_vectorBuffer.m_stride * size_t(*index);
            *reinterpret_cast<hkVector4f*>(offset + m_vectorBuffer.m_buffer) = value;
        }
    };
    struct IgnoreComponent;
    struct UnpackedBlockData;
}
class hclObjectSpaceDeformer
{
public:
    struct LocalBlockUnpackedP
    {
        hkVector4f m_localPosition[16];
    };

    struct FourBlendEntryBlock
    {
        hkUint16 m_vertexIndices[16];
        hkUint16 m_boneIndices[64];
        hkUint8 m_boneWeights[64];
    };

    template<class Local, class Data, class Position, class Normal, class Tangent, class BiTangent, class Block>
    static void _objectSpaceDeformBlock(const Local*, const Block*, const hkMatrix4f*,
        const Position&, const Normal&, const Tangent&, const BiTangent&);
};

using namespace hclNSObjectSpaceDeformer;
extern const hkVector4f DAT_142e9bf00; // Four copies of 1/255 for byte weights.
// Walking reader over the block's unpacked local positions. Keeping the pointer inside a small struct gives the
// game's registers (the pointer stays in rcx and compositeMatrices moves to rsi); a plain pointer local does not.
struct LocalPositionReader
{
    const hkVector4f* m_position;
};

// src: PC_PDB_2019 0x141e865d0
// Four-blend port of the matched two-blend sibling 0x141e86a80 (which builds on earlier contributors' analysis):
// one scaled-matrix temporary per bone, the 1/255 scale read inside the loop, and both walking pointers stepped
// before the transform.
template<>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedP, UnpackedBlockData, SIMDComponent, IgnoreComponent,
    IgnoreComponent, IgnoreComponent, hclObjectSpaceDeformer::FourBlendEntryBlock>(
    const LocalBlockUnpackedP* currentBlendValues, const FourBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const IgnoreComponent& normalAccess, const IgnoreComponent& tangentAccess,
    const IgnoreComponent& biTangentAccess)
{
    const FourBlendEntryBlock* const& block = currentBlendBlock;
    hkMath::forcePrefetch<sizeof(FourBlendEntryBlock)>(block);
    const hkUint16* bones = currentBlendBlock->m_boneIndices;
    const hkUint16* vertexIndices = currentBlendBlock->m_vertexIndices;
    const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
    LocalPositionReader reader;
    reader.m_position = currentBlendValues->m_localPosition;
    for (int i = 0; i < 16; ++i)
    {
        const hkMatrix4f& first = compositeMatrices[bones[0]];
        hkVector4f weights;
        const hkMatrix4f& second = compositeMatrices[bones[1]];
        const hkMatrix4f& third = compositeMatrices[bones[2]];
        const hkMatrix4f& fourth = compositeMatrices[bones[3]];
        const hkVector4f position = *reader.m_position;
        hkIntVector packed, unpacked;
        hkMatrix4f blend, contribution, contribution2, contribution3;
        packed.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
        unpacked.setSplit8To32(packed);
        unpacked.convertU32ToF32(weights);
        weights.mul(DAT_142e9bf00);
        blend.setMul(weights.getComponent<0>(), first);
        contribution.setMul(weights.getComponent<1>(), second);
        contribution2.setMul(weights.getComponent<2>(), third);
        contribution3.setMul(weights.getComponent<3>(), fourth);
        blend._add(contribution);
        blend._add(contribution2);
        blend._add(contribution3);
        bones += 4;
        boneWeights += 4;
        hkVector4f result;
        hkVector4f* out = &result;
        blend.transformPosition(position, *out);
        ++reader.m_position;
        positionAccess.store(vertexIndices[i], result);
    }
}
}   // namespace f4m_141e865d0

// @f4 0x141e86850
namespace f4m_141e86850 {
struct hclVectorBuffer
{
    unsigned char* m_buffer;
    unsigned int m_numVectors;
    unsigned char m_stride;
};

namespace hclNSObjectSpaceDeformer
{
    struct SIMDComponent
    {
        const hclVectorBuffer& m_vectorBuffer;
        void store(unsigned int vertexIndex, const hkVector4f& value) const
        {
            const unsigned int* index = &vertexIndex;
            const size_t offset = m_vectorBuffer.m_stride * size_t(*index);
            *reinterpret_cast<hkVector4f*>(offset + m_vectorBuffer.m_buffer) = value;
        }
    };
    struct IgnoreComponent;
    struct UnpackedBlockData;
}
class hclObjectSpaceDeformer
{
public:
    struct LocalBlockUnpackedP
    {
        hkVector4f m_localPosition[16];
    };

    struct ThreeBlendEntryBlock
    {
        hkUint16 m_vertexIndices[16];
        hkUint16 m_boneIndices[48];
        hkUint8 m_boneWeights[48];
    };

    template<class Local, class Data, class Position, class Normal, class Tangent, class BiTangent, class Block>
    static void _objectSpaceDeformBlock(const Local*, const Block*, const hkMatrix4f*,
        const Position&, const Normal&, const Tangent&, const BiTangent&);
};

using namespace hclNSObjectSpaceDeformer;
extern const hkVector4f DAT_142e9bf00; // Four copies of 1/255 for byte weights.
// Walking reader over the block's unpacked local positions. Keeping the pointer inside a small struct gives the
// game's registers (the pointer stays in rcx and compositeMatrices moves to rsi); a plain pointer local does not.
struct LocalPositionReader
{
    const hkVector4f* m_position;
};

// src: PC_PDB_2019 0x141e86850
// Three-blend port of the matched two-blend sibling 0x141e86a80 (which builds on earlier contributors' analysis).
// Weights are three bytes converted one by one into (w0, w1, w2, 1) and scaled by 1/255; each extra bone gets its
// own scaled-matrix temporary. Declaring `weights` after the first matrix reference was found by the offline permuter.
template<>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedP, UnpackedBlockData, SIMDComponent, IgnoreComponent,
    IgnoreComponent, IgnoreComponent, hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
    const LocalBlockUnpackedP* currentBlendValues, const ThreeBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const IgnoreComponent& normalAccess, const IgnoreComponent& tangentAccess,
    const IgnoreComponent& biTangentAccess)
{
    const ThreeBlendEntryBlock* const& block = currentBlendBlock;
    hkMath::forcePrefetch<sizeof(ThreeBlendEntryBlock)>(block);
    const hkUint16* bones = currentBlendBlock->m_boneIndices;
    const hkUint16* vertexIndices = currentBlendBlock->m_vertexIndices;
    const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
    const hkVector4f weightScale = DAT_142e9bf00;
    LocalPositionReader reader;
    reader.m_position = currentBlendValues->m_localPosition;
    for (int i = 0; i < 16; ++i)
    {
        const hkMatrix4f& first = compositeMatrices[bones[0]];
        hkVector4f weights;
        const hkMatrix4f& second = compositeMatrices[bones[1]];
        const hkMatrix4f& third = compositeMatrices[bones[2]];
        const hkVector4f position = *reader.m_position;
        hkMatrix4f blend, contribution, contribution2;
        weights.set(hkFloat32(boneWeights[0]), hkFloat32(boneWeights[1]), hkFloat32(boneWeights[2]), 1.0f);
        weights.mul(weightScale);
        blend.setMul(weights.getComponent<0>(), first);
        contribution.setMul(weights.getComponent<1>(), second);
        contribution2.setMul(weights.getComponent<2>(), third);
        blend._add(contribution);
        blend._add(contribution2);
        hkVector4f result;
        hkVector4f* out = &result;
        bones += 3;
        blend.transformPosition(position, *out);
        boneWeights += 3;
        ++reader.m_position;
        positionAccess.store(vertexIndices[i], result);
    }
}
}   // namespace f4m_141e86850

// @f4 0x141e86a80
namespace f4m_141e86a80 {
struct hclVectorBuffer
{
    unsigned char* m_buffer;
    unsigned int m_numVectors;
    unsigned char m_stride;
};

namespace hclNSObjectSpaceDeformer
{
    struct SIMDComponent
    {
        const hclVectorBuffer& m_vectorBuffer;
        void store(unsigned int vertexIndex, const hkVector4f& value) const
        {
            const unsigned int* index = &vertexIndex;
            const size_t offset = m_vectorBuffer.m_stride * size_t(*index);
            *reinterpret_cast<hkVector4f*>(offset + m_vectorBuffer.m_buffer) = value;
        }
    };
    struct IgnoreComponent;
    struct UnpackedBlockData;
}
class hclObjectSpaceDeformer
{
public:
    struct LocalBlockUnpackedP
    {
        hkVector4f m_localPosition[16];
    };

    struct TwoBlendEntryBlock
    {
        hkUint16 m_vertexIndices[16];
        hkUint16 m_boneIndices[32];
        hkUint8 m_boneWeights[32];
    };

    template<class Local, class Data, class Position, class Normal, class Tangent, class BiTangent, class Block>
    static void _objectSpaceDeformBlock(const Local*, const Block*, const hkMatrix4f*,
        const Position&, const Normal&, const Tangent&, const BiTangent&);
};

using namespace hclNSObjectSpaceDeformer;
extern const hkVector4f DAT_142e9bf00; // Four copies of 1/255 for byte weights.
// Walking reader over the block's unpacked local positions. Keeping the pointer inside a small struct gives the
// game's registers (the pointer stays in rcx and compositeMatrices moves to rsi); a plain pointer local does not.
struct LocalPositionReader
{
    const hkVector4f* m_position;
};

// src: PC_PDB_2019 0x141e86a80
// Builds on earlier contributors' analysis (walking bone/weight pointers, int counter for m_vertexIndices) and the
// offline permuter's 17-row base; the struct-wrapped position pointer closed the register-allocation gap.
template<>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedP, UnpackedBlockData, SIMDComponent, IgnoreComponent,
    IgnoreComponent, IgnoreComponent, hclObjectSpaceDeformer::TwoBlendEntryBlock>(
    const LocalBlockUnpackedP* currentBlendValues, const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const IgnoreComponent& normalAccess, const IgnoreComponent& tangentAccess,
    const IgnoreComponent& biTangentAccess)
{
    const TwoBlendEntryBlock* const& block = currentBlendBlock;
    hkMath::forcePrefetch<sizeof(TwoBlendEntryBlock)>(block);
    const hkUint16* bones = currentBlendBlock->m_boneIndices;
    const hkUint16* vertexIndices = currentBlendBlock->m_vertexIndices;
    const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
    const hkVector4f weightScale = DAT_142e9bf00;
    LocalPositionReader reader;
    reader.m_position = currentBlendValues->m_localPosition;
    for (int i = 0; i < 16; ++i)
    {
        hkVector4f weights;
        const hkMatrix4f& first = compositeMatrices[bones[0]];
        const hkMatrix4f& second = compositeMatrices[bones[1]];
        const hkVector4f position = *reader.m_position;
        hkIntVector packed, unpacked;
        hkMatrix4f blend, contribution;
        packed.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
        unpacked.setSplit8To32(packed);
        unpacked.convertU32ToF32(weights);
        weights.mul(weightScale);
        blend.setMul(weights.getComponent<0>(), first);
        contribution.setMul(weights.getComponent<1>(), second);
        blend._add(contribution);
        hkVector4f result;
        hkVector4f* out = &result;
        bones += 2;
        blend.transformPosition(position, *out);
        boneWeights += 2;
        ++reader.m_position;
        positionAccess.store(vertexIndices[i], result);
    }
}
}   // namespace f4m_141e86a80
