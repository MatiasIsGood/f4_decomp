// src/f4staging/f4blk_141eb0000_3_o2_mhkmaskalign-hkmasktocmpfdat142e9c310.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142e9c310
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141eb3f60
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141eb3f60 {
// The unit's float comparison mask table: hkVector4fComparison reads entry m from HK_MASKTOCMP_F[m*4];
// entry MASK_X (the first non-empty mask) is the 16-byte constant at DAT_142e9c320, so the table starts
// 16 bytes earlier. The SDK declares the table aligned, so the compiler emits the aligned load.
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142e9c310

struct hclVectorBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
};

class hclMeshMeshDeformOperator
{
public:
    struct TriangleVertexPair
    {
        hkVector4f m_localPosition;
        hkVector4f m_localNormal;
        hkUint16 uiUnknown20; // meaning unknown
        hkReal uiUnknown24; // meaning unknown
    };
};

struct hclMeshMeshDeformParameters
{
    const hkMatrix4f* m_triangleTransforms;
    const hclMeshMeshDeformOperator::TriangleVertexPair* m_influences;
    const hkUint16* m_influenceStartPerVertex;
};

class SimdMeshMeshDeformOutput;
class EmptyMeshMeshDeformOutput;

template <class PositionOutput, class NormalOutput>
void _meshMesDeformGeneric(const hclMeshMeshDeformParameters& parameters, const hclBuffer& buffer);

// src: PC_PDB_2019 0x141eb3f60
template <>
void _meshMesDeformGeneric<SimdMeshMeshDeformOutput, EmptyMeshMeshDeformOutput>(
    const hclMeshMeshDeformParameters& parameters, const hclBuffer& buffer)
{
    const unsigned vertexCount = buffer.m_positions.m_numElements;
    const hkMatrix4f* transforms = parameters.m_triangleTransforms;
    hkVector4f* __restrict positions = static_cast<hkVector4f*>(buffer.m_positions.m_bufferStart);
    const unsigned stride = buffer.m_positions.m_stride;
    if (vertexCount == 0)
        return;

    const hkUint16* start = parameters.m_influenceStartPerVertex;
    const unsigned prefetchBytes = stride * 4;
    // The output stride is kept widened: the loop advance uses the 64-bit value.
    const hkUlong strideLong = stride;
    const hkUint16* end = start + 1;
    size_t verticesLeft = vertexCount;
    do
    {
        hkMath::prefetch128(hkAddByteOffset(positions, prefetchBytes));
        const int first = start[0];
        const int count = *end - first;
        if (count > 0)
        {
            hkVector4f sum;
            sum.setZero();
            const hclMeshMeshDeformOperator::TriangleVertexPair* influence = parameters.m_influences + first;
            for (unsigned i = 0; i < static_cast<unsigned>(count); ++i)
            {
                const auto& pair = influence[i];
                hkMath::prefetch128(&pair + 1);
                const hkMatrix4f& transform = transforms[pair.uiUnknown20];
                hkVector4f transformed;
                transform.transformPosition(pair.m_localPosition, transformed);
                hkVector4f weights;
                // The weight is the first lane of the four floats at uiUnknown24.
                weights.load<4, HK_IO_BYTE_ALIGNED>(&pair.uiUnknown24);
                weights.broadcast(0);
                weights.mul(transformed);
                sum.add(weights);
            }
            *positions = sum;
        }
        positions = hkAddByteOffset(positions, strideLong);
        ++end;
        ++start;
    } while (--verticesLeft);
}
}   // namespace f4m_141eb3f60
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
