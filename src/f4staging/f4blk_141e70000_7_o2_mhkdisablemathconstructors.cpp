// src/f4staging/f4blk_141e70000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e77090
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e77090 {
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
        hkUint8 *base = m_buffer->m_bufferStart;
        value.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<hkFloat32 *>(base + m_buffer->m_stride * vertexIndex));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUint32, const hkVector4f &) const {}
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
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

// src: PC_PDB_2019 0x141e77090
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
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::FloatComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace f4m_141e77090
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e77360
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e77360 {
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
        hkUint8 *base = m_buffer->m_bufferStart;
        value.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<hkFloat32 *>(base + m_buffer->m_stride * vertexIndex));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUint32, const hkVector4f &) const {}
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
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

// src: PC_PDB_2019 0x141e77360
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
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::TwoBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::FloatComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace f4m_141e77360
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e77630
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e77630 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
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

// src: PC_PDB_2019 0x141e77630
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
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::FourBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace f4m_141e77630
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e778b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e778b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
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

// src: PC_PDB_2019 0x141e778b0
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
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace f4m_141e778b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e77b30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e77b30 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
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

// src: PC_PDB_2019 0x141e77b30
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
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::TwoBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace f4m_141e77b30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e77db0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e77db0 {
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

// src: PC_PDB_2019 0x141e77db0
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
    hclBoneSpaceDeformer::FourBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &);
}   // namespace f4m_141e77db0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
