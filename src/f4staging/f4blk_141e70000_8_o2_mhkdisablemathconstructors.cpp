// src/f4staging/f4blk_141e70000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e78020
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e78020 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e78020
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &);
}   // namespace f4m_141e78020
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e78290
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e78290 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e78290
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::TwoBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &);
}   // namespace f4m_141e78290
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e78500
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e78500 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e78500
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::FourBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace f4m_141e78500
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e78770
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e78770 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e78770
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace f4m_141e78770
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e789e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e789e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e789e0
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::TwoBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace f4m_141e789e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e78c50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e78c50 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e78c50
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::FourBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace f4m_141e78c50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e78ed0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e78ed0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e78ed0
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace f4m_141e78ed0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
