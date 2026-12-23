// src/f4staging/f4blk_141e60000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e61f10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e61f10 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    void* m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
};

namespace hclNSBoneSpaceDeformer {
    struct BaseComponent {};
    struct SIMDComponent : BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
    };
    struct IgnoreComponent {};
    struct PackedBlockData;
}

class hclBoneSpaceDeformer {
public:
    struct LocalBlockP {
        hkVector4f m_localPosition[16];
    };
    struct OneBlendEntryBlock {
        unsigned short m_vertexIndices[16];
        unsigned short m_boneIndices[16];
    };

    template<class Local, class Packed, class Position, class Normal, class Tangent, class Bitangent>
    static void _boneSpaceDeformOneBlendBlock(const Local*, const OneBlendEntryBlock*,
        const hkMatrix4f*, const Position&, const Normal&, const Tangent&, const Bitangent&);
};

using namespace hclNSBoneSpaceDeformer;

// src: PC_PDB_2019 0x141e61f10
template<>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<hclBoneSpaceDeformer::LocalBlockP,
    PackedBlockData, SIMDComponent, IgnoreComponent, IgnoreComponent, IgnoreComponent>(
    const LocalBlockP* currentBlendValues, const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const IgnoreComponent&, const IgnoreComponent&, const IgnoreComponent&)
{
    _mm_prefetch(reinterpret_cast<const char*>(current1BlendBlock), _MM_HINT_NTA);
    const hkVector4f* localPosition = currentBlendValues->m_localPosition;
    const unsigned short* boneIndex = current1BlendBlock->m_boneIndices;
    for (int i = 0; i < 16; ++i) {
        unsigned vertexIndex = current1BlendBlock->m_vertexIndices[i];
        const hkMatrix4f& matrix = compositeMatrices[*boneIndex];
        hkVector4f result;
        matrix.multiplyVector(*localPosition, result);
        ++localPosition;
        ++boneIndex;
        const hclVectorBuffer& buffer = positionAccess.m_vectorBuffer;
        unsigned char* base = static_cast<unsigned char*>(buffer.m_bufferStart);
        *reinterpret_cast<hkVector4f*>(base + vertexIndex * buffer.m_stride) = result;
    }
}

}   // namespace f4m_141e61f10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
