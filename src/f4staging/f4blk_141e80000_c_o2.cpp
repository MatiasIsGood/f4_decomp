// src/f4staging/f4blk_141e80000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e8c560
namespace f4m_141e8c560 {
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
            const size_t offset = m_vectorBuffer.m_stride * size_t(vertexIndex);
            *reinterpret_cast<hkVector4f*>(offset + m_vectorBuffer.m_buffer) = value;
        }
    };
    struct IgnoreComponent;
    struct UnpackedBlockData;
}
class hclObjectSpaceDeformer
{
public:
    struct LocalBlockUnpackedPN
    {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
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

// src: PC_PDB_2019 0x141e8c560
// Position+normal port of the matched position-only three-blend sibling 0x141e86850 (which builds on earlier
// contributors' analysis of the two-blend version). The normal is rotated by the same blended matrix right after
// the position, through an out pointer like the position; the vertex index is read once as hkUint16 for both stores.
template<>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, UnpackedBlockData, SIMDComponent, SIMDComponent,
    IgnoreComponent, IgnoreComponent, hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
    const LocalBlockUnpackedPN* currentBlendValues, const ThreeBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const SIMDComponent& normalAccess, const IgnoreComponent& tangentAccess,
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
        const hkVector4f normal = reader.m_position[16]; // m_localNormal follows the 16 positions
        const hkUint16 vertexIndex = vertexIndices[i];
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
        hkVector4f resultNormal;
        hkVector4f* outN = &resultNormal;
        blend.transformDirection(normal, *outN);
        ++reader.m_position;
        positionAccess.store(vertexIndex, result);
        normalAccess.store(vertexIndex, resultNormal);
    }
}
}   // namespace f4m_141e8c560

// @f4 0x141e8c7e0
namespace f4m_141e8c7e0 {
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
            const size_t offset = m_vectorBuffer.m_stride * size_t(vertexIndex);
            *reinterpret_cast<hkVector4f*>(offset + m_vectorBuffer.m_buffer) = value;
        }
    };
    struct IgnoreComponent;
    struct UnpackedBlockData;
}
class hclObjectSpaceDeformer
{
public:
    struct LocalBlockUnpackedPN
    {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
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

// src: PC_PDB_2019 0x141e8c7e0
// Builds on the matched position-only TwoBlend version (earlier contributors' walking pointers, int counter and
// struct-wrapped position pointer). The normal is rotated by the same blended matrix right after the position,
// through an out pointer like the position, and the vertex index is read once per vertex for both stores.
template<>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, UnpackedBlockData, SIMDComponent, SIMDComponent,
    IgnoreComponent, IgnoreComponent, hclObjectSpaceDeformer::TwoBlendEntryBlock>(
    const LocalBlockUnpackedPN* currentBlendValues, const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const SIMDComponent& normalAccess, const IgnoreComponent& tangentAccess,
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
        const hkVector4f normal = reader.m_position[16]; // m_localNormal follows the 16 positions
        const unsigned int vertexIndex = vertexIndices[i];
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
        hkVector4f resultNormal;
        hkVector4f* outN = &resultNormal;
        blend.transformDirection(normal, *outN);
        ++reader.m_position;
        positionAccess.store(vertexIndex, result);
        normalAccess.store(vertexIndex, resultNormal);
    }
}
}   // namespace f4m_141e8c7e0

// @f4 0x141e8cf30
namespace f4m_141e8cf30 {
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
            const size_t offset = m_vectorBuffer.m_stride * size_t(vertexIndex);
            *reinterpret_cast<hkVector4f*>(offset + m_vectorBuffer.m_buffer) = value;
        }
    };
    struct FloatComponent
    {
        const hclVectorBuffer& m_vectorBuffer;
        void store(int vertexIndex, const hkVector4f& value) const
        {
            value.store<3>(reinterpret_cast<hkFloat32*>(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * vertexIndex));
        }
    };
    struct IgnoreComponent;
    struct UnpackedBlockData;
}
class hclObjectSpaceDeformer
{
public:
    struct LocalBlockUnpackedPN
    {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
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

// src: PC_PDB_2019 0x141e8cf30
// Position (SIMD store) + normal (three-float store) port of the matched position-only two-blend sibling
// 0x141e86a80 (which builds on earlier contributors' analysis). The normal is rotated by the same blended matrix
// right after the position, through an out pointer like the position; the vertex index is read once as hkUint16.
template<>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, UnpackedBlockData, SIMDComponent, FloatComponent,
    IgnoreComponent, IgnoreComponent, hclObjectSpaceDeformer::TwoBlendEntryBlock>(
    const LocalBlockUnpackedPN* currentBlendValues, const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const FloatComponent& normalAccess, const IgnoreComponent& tangentAccess,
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
        const hkVector4f normal = reader.m_position[16]; // m_localNormal follows the 16 positions
        const hkUint16 vertexIndex = vertexIndices[i];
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
        hkVector4f resultNormal;
        hkVector4f* outN = &resultNormal;
        blend.transformDirection(normal, *outN);
        ++reader.m_position;
        positionAccess.store(vertexIndex, result);
        normalAccess.store(vertexIndex, resultNormal);
    }
}
}   // namespace f4m_141e8cf30
