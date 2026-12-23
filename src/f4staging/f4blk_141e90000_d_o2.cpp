// src/f4staging/f4blk_141e90000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e9d580
namespace f4m_141e9d580 {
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

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    static void _objectSpaceDeformOneBlendBlock(
        const BLOCK* currentBlendValues,
        const OneBlendEntryBlock* current1BlendBlock,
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
// src: PC_PDB_2019 0x141e9d580
template <>
void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock<
    hclObjectSpaceDeformer::LocalBlockPNT,
    hclNSObjectSpaceDeformer::PackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent>(
    const LocalBlockPNT* currentBlendValues,
    const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSObjectSpaceDeformer::FloatComponent& positionAccess,
    const hclNSObjectSpaceDeformer::FloatComponent& normalAccess,
    const hclNSObjectSpaceDeformer::FloatComponent& tangentAccess,
    const hclNSObjectSpaceDeformer::IgnoreComponent&)
{
    Prefetch128(current1BlendBlock);
    hclNSObjectSpaceDeformer::PackedBlockData posData(currentBlendValues->m_localPosition);
    hclNSObjectSpaceDeformer::PackedBlockData normalData(currentBlendValues->m_localNormal);
    hclNSObjectSpaceDeformer::PackedBlockData tangentData(currentBlendValues->m_localTangent);
    const uint16_t* bones = current1BlendBlock->m_boneIndices;
    for (int v = 0; v < 16; v++) {
        uint16_t vertexIndex = current1BlendBlock->m_vertexIndices[v];
        const hkMatrix4f& m = compositeMatrices[*bones];
        hkVector4f pIn; posData.unpack(pIn);
        hkVector4f nIn; normalData.unpack(nIn);
        hkVector4f tIn; tangentData.unpack(tIn);
        hkVector4f pOut; m.transformPosition(pIn, pOut);
        hkVector4f nOut; m.transformDirection(nIn, nOut);
        hkVector4f tOut; m.transformDirection(tIn, tOut);
        posData.next();
        normalData.next();
        tangentData.next();
        bones++;
        positionAccess.store(vertexIndex, pOut);
        normalAccess.store(vertexIndex, nOut);
        tangentAccess.store(vertexIndex, tOut);
    }
}
}   // namespace f4m_141e9d580

// @f4 0x141e9dce0
namespace f4m_141e9dce0 {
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

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    static void _objectSpaceDeformOneBlendBlock(
        const BLOCK* currentBlendValues,
        const OneBlendEntryBlock* current1BlendBlock,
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
// src: PC_PDB_2019 0x141e9dce0
template <>
void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPNT,
    hclNSObjectSpaceDeformer::UnpackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent>(
    const LocalBlockUnpackedPNT* currentBlendValues,
    const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSObjectSpaceDeformer::FloatComponent& positionAccess,
    const hclNSObjectSpaceDeformer::FloatComponent& normalAccess,
    const hclNSObjectSpaceDeformer::FloatComponent& tangentAccess,
    const hclNSObjectSpaceDeformer::IgnoreComponent&)
{
    Prefetch128(current1BlendBlock);
    hclNSObjectSpaceDeformer::UnpackedBlockData posData(currentBlendValues->m_localPosition);
    hclNSObjectSpaceDeformer::UnpackedBlockData normalData(currentBlendValues->m_localNormal);
    hclNSObjectSpaceDeformer::UnpackedBlockData tangentData(currentBlendValues->m_localTangent);
    const uint16_t* bones = current1BlendBlock->m_boneIndices;
    for (int v = 0; v < 16; v++) {
        uint16_t vertexIndex = current1BlendBlock->m_vertexIndices[v];
        const hkMatrix4f& m = compositeMatrices[*bones];
        hkVector4f pIn; posData.unpack(pIn);
        hkVector4f nIn; normalData.unpack(nIn);
        hkVector4f tIn; tangentData.unpack(tIn);
        hkVector4f pOut; m.transformPosition(pIn, pOut);
        hkVector4f nOut; m.transformDirection(nIn, nOut);
        hkVector4f tOut; m.transformDirection(tIn, tOut);
        posData.next();
        normalData.next();
        tangentData.next();
        bones++;
        positionAccess.store(vertexIndex, pOut);
        normalAccess.store(vertexIndex, nOut);
        tangentAccess.store(vertexIndex, tOut);
    }
}
}   // namespace f4m_141e9dce0
