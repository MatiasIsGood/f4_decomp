// src/f4staging/f4blk_141e80000_c_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e8c290
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e8c290 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSObjectSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUlong vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(int vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + vertexIndex * m_buffer->m_stride));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUlong, const hkVector4f &) const {}
};
// Cursor over one unpacked local block: sixteen positions followed by sixteen normals.
struct UnpackedBlockData {
    const hkVector4f *m_current;
    void getPosition(hkVector4f &positionOut) const { positionOut = m_current[0]; }
    void getNormal(hkVector4f &normalOut) const { normalOut = m_current[16]; }
    void next() { ++m_current; }
};
} // namespace hclNSObjectSpaceDeformer

class hclObjectSpaceDeformer {
  public:
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 4 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
        hkUint8 m_boneWeights[NUM_VERTICES * NUM_BLENDS];

        static __forceinline void unpackWeights(const hkUint8 *boneWeight, hkVector4f &weightsOut) {
            hkIntVector packedWeights;
            packedWeights.loadNotAligned<1>(reinterpret_cast<const hkUint32 *>(boneWeight));
            hkIntVector zero;
            zero.setZero();
            packedWeights.setMergeHead8(packedWeights, zero);
            packedWeights.setMergeHead16(packedWeights, zero);
            packedWeights.convertU32ToF32(weightsOut);
            hkVector4f scale;
            scale.m_quad = _mm_set1_ps(1.0f / 255.0f);
            weightsOut.mul(scale);
        }
        static __forceinline void blend(hkVector4fParameter weights, const hkMatrix4f &first, const hkMatrix4f &second,
                                        const hkMatrix4f &third, const hkMatrix4f &fourth, hkMatrix4f &blendedOut) {
            hkMatrix4f scaledSecond, scaledThird, scaledFourth;
            blendedOut.setMul(weights.getComponent<0>(), first);
            scaledSecond.setMul(weights.getComponent<1>(), second);
            scaledThird.setMul(weights.getComponent<2>(), third);
            scaledFourth.setMul(weights.getComponent<3>(), fourth);
            blendedOut._add(scaledSecond);
            blendedOut._add(scaledThird);
            blendedOut._add(scaledFourth);
        }
    };
    struct DeformedPN {
        hkVector4f m_position;
        hkVector4f m_normal;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _objectSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                        const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                        const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                        const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e8c290
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                     const EntryBlock *currentBlendBlock,
                                                     const hkMatrix4f *compositeMatrices,
                                                     const PositionAccess &positionAccess,
                                                     const NormalAccess &normalAccess,
                                                     const TangentAccess &tangentAccess,
                                                     const BiTangentAccess &biTangentAccess) {
    hkMath::forcePrefetch<sizeof(EntryBlock)>(currentBlendBlock);
    BlockData localValues = {currentBlendValues->m_localPosition};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    const hkUint8 *boneWeight = currentBlendBlock->m_boneWeights;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        hkVector4f localPosition;
        localValues.getPosition(localPosition);
        hkVector4f localNormal;
        localValues.getNormal(localNormal);
        const hkMatrix4f &first = compositeMatrices[boneIndex[0]];
        const hkMatrix4f &second = compositeMatrices[boneIndex[1]];
        const hkMatrix4f &third = compositeMatrices[boneIndex[2]];
        const hkMatrix4f &fourth = compositeMatrices[boneIndex[3]];
        boneIndex += EntryBlock::NUM_BLENDS;
        const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f weights;
        EntryBlock::unpackWeights(boneWeight, weights);
        boneWeight += EntryBlock::NUM_BLENDS;
        hkMatrix4f blended;
        EntryBlock::blend(weights, first, second, third, fourth, blended);
        DeformedPN deformed;
        blended.transformPosition(localPosition, deformed.m_position);
        blended.transformDirection(localNormal, deformed.m_normal);
        positionAccess.set(vertexIndex, deformed.m_position);
        normalAccess.set(vertexIndex, deformed.m_normal);
        localValues.next();
    }
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, hclNSObjectSpaceDeformer::UnpackedBlockData,
    hclNSObjectSpaceDeformer::SIMDComponent, hclNSObjectSpaceDeformer::SIMDComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent, hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::FourBlendEntryBlock>(
    const hclObjectSpaceDeformer::LocalBlockUnpackedPN *, const hclObjectSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSObjectSpaceDeformer::SIMDComponent &,
    const hclNSObjectSpaceDeformer::SIMDComponent &, const hclNSObjectSpaceDeformer::IgnoreComponent &,
    const hclNSObjectSpaceDeformer::IgnoreComponent &);
}   // namespace f4m_141e8c290
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e8c9d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e8c9d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSObjectSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUlong vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(int vertexIndex, const hkVector4f &value) const {
        const hclVectorBuffer *buffer = m_buffer;
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(buffer->m_bufferStart + vertexIndex * buffer->m_stride));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUlong, const hkVector4f &) const {}
};
// Cursor over one unpacked local block: sixteen positions followed by sixteen normals.
struct UnpackedBlockData {
    const hkVector4f *m_current;
    void getPosition(hkVector4f &positionOut) const { positionOut = m_current[0]; }
    void getNormal(hkVector4f &normalOut) const { normalOut = m_current[16]; }
    void next() { ++m_current; }
};
} // namespace hclNSObjectSpaceDeformer

class hclObjectSpaceDeformer {
  public:
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 4 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
        hkUint8 m_boneWeights[NUM_VERTICES * NUM_BLENDS];

        static __forceinline void unpackWeights(const hkUint8 *boneWeight, hkVector4f &weightsOut) {
            hkIntVector packedWeights;
            packedWeights.loadNotAligned<1>(reinterpret_cast<const hkUint32 *>(boneWeight));
            hkIntVector zero;
            zero.setZero();
            packedWeights.setMergeHead8(packedWeights, zero);
            packedWeights.setMergeHead16(packedWeights, zero);
            packedWeights.convertU32ToF32(weightsOut);
            hkVector4f scale;
            scale.m_quad = _mm_set1_ps(1.0f / 255.0f);
            weightsOut.mul(scale);
        }
        static __forceinline void blend(hkVector4fParameter weights, const hkMatrix4f &first, const hkMatrix4f &second,
                                        const hkMatrix4f &third, const hkMatrix4f &fourth, hkMatrix4f &blendedOut) {
            hkMatrix4f scaledSecond, scaledThird, scaledFourth;
            blendedOut.setMul(weights.getComponent<0>(), first);
            scaledSecond.setMul(weights.getComponent<1>(), second);
            scaledThird.setMul(weights.getComponent<2>(), third);
            scaledFourth.setMul(weights.getComponent<3>(), fourth);
            blendedOut._add(scaledSecond);
            blendedOut._add(scaledThird);
            blendedOut._add(scaledFourth);
        }
    };
    struct DeformedPN {
        hkVector4f m_position;
        hkVector4f m_normal;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _objectSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                        const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                        const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                        const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e8c9d0
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                     const EntryBlock *currentBlendBlock,
                                                     const hkMatrix4f *compositeMatrices,
                                                     const PositionAccess &positionAccess,
                                                     const NormalAccess &normalAccess,
                                                     const TangentAccess &tangentAccess,
                                                     const BiTangentAccess &biTangentAccess) {
    hkMath::forcePrefetch<sizeof(EntryBlock)>(currentBlendBlock);
    BlockData localValues = {currentBlendValues->m_localPosition};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    const hkUint8 *boneWeight = currentBlendBlock->m_boneWeights;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        hkVector4f localPosition;
        localValues.getPosition(localPosition);
        hkVector4f localNormal;
        localValues.getNormal(localNormal);
        const hkMatrix4f &first = compositeMatrices[boneIndex[0]];
        const hkMatrix4f &second = compositeMatrices[boneIndex[1]];
        const hkMatrix4f &third = compositeMatrices[boneIndex[2]];
        const hkMatrix4f &fourth = compositeMatrices[boneIndex[3]];
        boneIndex += EntryBlock::NUM_BLENDS;
        const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f weights;
        EntryBlock::unpackWeights(boneWeight, weights);
        boneWeight += EntryBlock::NUM_BLENDS;
        hkMatrix4f blended;
        EntryBlock::blend(weights, first, second, third, fourth, blended);
        DeformedPN deformed;
        blended.transformPosition(localPosition, deformed.m_position);
        blended.transformDirection(localNormal, deformed.m_normal);
        positionAccess.set(vertexIndex, deformed.m_position);
        normalAccess.set(vertexIndex, deformed.m_normal);
        localValues.next();
    }
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, hclNSObjectSpaceDeformer::UnpackedBlockData,
    hclNSObjectSpaceDeformer::SIMDComponent, hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent, hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::FourBlendEntryBlock>(
    const hclObjectSpaceDeformer::LocalBlockUnpackedPN *, const hclObjectSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSObjectSpaceDeformer::SIMDComponent &,
    const hclNSObjectSpaceDeformer::FloatComponent &, const hclNSObjectSpaceDeformer::IgnoreComponent &,
    const hclNSObjectSpaceDeformer::IgnoreComponent &);
}   // namespace f4m_141e8c9d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e8ccb0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e8ccb0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSObjectSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUlong vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(int vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + vertexIndex * m_buffer->m_stride));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUlong, const hkVector4f &) const {}
};
// Cursor over one unpacked local block: sixteen positions followed by sixteen normals.
struct UnpackedBlockData {
    const hkVector4f *m_current;
    void getPosition(hkVector4f &positionOut) const { positionOut = m_current[0]; }
    void getNormal(hkVector4f &normalOut) const { normalOut = m_current[16]; }
    void next() { ++m_current; }
};
} // namespace hclNSObjectSpaceDeformer

class hclObjectSpaceDeformer {
  public:
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
        hkUint8 m_boneWeights[NUM_VERTICES * NUM_BLENDS];

        static __forceinline void unpackWeights(const hkUint8 *boneWeight, hkVector4f &weightsOut) {
            weightsOut.set(hkFloat32(boneWeight[0]), hkFloat32(boneWeight[1]), hkFloat32(boneWeight[2]), 1.0f);
            hkVector4f scale;
            scale.m_quad = _mm_set1_ps(1.0f / 255.0f);
            weightsOut.mul(scale);
        }
        static __forceinline void blend(hkVector4fParameter weights, const hkMatrix4f &first, const hkMatrix4f &second,
                                        const hkMatrix4f &third, hkMatrix4f &blendedOut) {
            hkMatrix4f scaledSecond, scaledThird;
            blendedOut.getColumn(0) = first.getColumn<0>();
            blendedOut.getColumn(0).mul(weights.getComponent<0>());
            blendedOut.getColumn(1) = first.getColumn<1>();
            blendedOut.getColumn(1).mul(weights.getComponent<0>());
            blendedOut.getColumn(2) = first.getColumn<2>();
            blendedOut.getColumn(2).mul(weights.getComponent<0>());
            blendedOut.getColumn(3) = first.getColumn<3>();
            blendedOut.getColumn(3).mul(weights.getComponent<0>());
            scaledSecond.getColumn(0).setMul(weights.getComponent<1>(), second.getColumn<0>());
            scaledSecond.getColumn(1).setMul(weights.getComponent<1>(), second.getColumn<1>());
            scaledSecond.getColumn(2).setMul(weights.getComponent<1>(), second.getColumn<2>());
            scaledSecond.getColumn(3).setMul(weights.getComponent<1>(), second.getColumn<3>());
            scaledThird.getColumn(0).setMul(weights.getComponent<2>(), third.getColumn<0>());
            scaledThird.getColumn(1).setMul(weights.getComponent<2>(), third.getColumn<1>());
            scaledThird.getColumn(2).setMul(weights.getComponent<2>(), third.getColumn<2>());
            scaledThird.getColumn(3).setMul(weights.getComponent<2>(), third.getColumn<3>());
            blendedOut._add(scaledSecond);
            blendedOut._add(scaledThird);
        }
    };
    struct DeformedPN {
        hkVector4f m_position;
        hkVector4f m_normal;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _objectSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                        const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                        const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                        const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e8ccb0
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                     const EntryBlock *currentBlendBlock,
                                                     const hkMatrix4f *compositeMatrices,
                                                     const PositionAccess &positionAccess,
                                                     const NormalAccess &normalAccess,
                                                     const TangentAccess &tangentAccess,
                                                     const BiTangentAccess &biTangentAccess) {
    hkMath::forcePrefetch<sizeof(EntryBlock)>(currentBlendBlock);
    BlockData localValues = {currentBlendValues->m_localPosition};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    const hkUint8 *boneWeight = currentBlendBlock->m_boneWeights;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        hkVector4f localPosition;
        localValues.getPosition(localPosition);
        hkVector4f localNormal;
        localValues.getNormal(localNormal);
        const hkMatrix4f &first = compositeMatrices[boneIndex[0]];
        const hkMatrix4f &second = compositeMatrices[boneIndex[1]];
        const hkMatrix4f &third = compositeMatrices[boneIndex[2]];
        boneIndex += EntryBlock::NUM_BLENDS;
        const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f weights;
        EntryBlock::unpackWeights(boneWeight, weights);
        boneWeight += EntryBlock::NUM_BLENDS;
        hkMatrix4f blended;
        EntryBlock::blend(weights, first, second, third, blended);
        DeformedPN deformed;
        blended.transformPosition(localPosition, deformed.m_position);
        blended.transformDirection(localNormal, deformed.m_normal);
        positionAccess.set(vertexIndex, deformed.m_position);
        normalAccess.set(vertexIndex, deformed.m_normal);
        localValues.next();
    }
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, hclNSObjectSpaceDeformer::UnpackedBlockData,
    hclNSObjectSpaceDeformer::SIMDComponent, hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent, hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
    const hclObjectSpaceDeformer::LocalBlockUnpackedPN *, const hclObjectSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSObjectSpaceDeformer::SIMDComponent &,
    const hclNSObjectSpaceDeformer::FloatComponent &, const hclNSObjectSpaceDeformer::IgnoreComponent &,
    const hclNSObjectSpaceDeformer::IgnoreComponent &);
}   // namespace f4m_141e8ccb0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
