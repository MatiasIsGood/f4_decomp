// src/f4staging/f4blk_141eb0000_1_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141eb13f0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141eb13f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Base of the cloth operators; only its size and the fields below matter here.
// src: PC_PDB_2019 (layout)
class hclOperator : public hkReferencedObject
{
protected:
    hkStringPtr m_name;
    unsigned int m_operatorID;
    unsigned int m_type;
};

// Blends the vertices of buffer A with those of buffer B into buffer C.
// src: PC_PDB_2019 (layout)
class hclBlendSomeVerticesOperator : public hclOperator
{
    // One blended vertex: the vertex index and buffer A's weight for it.
    struct BlendEntry
    {
        hkUint16 m_vertexIndex;
        hkFloat32 m_blendWeight;
    };

    hkArray<BlendEntry, hkContainerHeapAllocator> m_blendEntries;
    unsigned int m_bufferIdx_A;
    unsigned int m_bufferIdx_B;
    unsigned int m_bufferIdx_C;
    hkBool m_blendNormals;
    hkBool m_blendTangents;
    hkBool m_blendBitangents;

protected:
    template <int IsDirection>
    void _blend_vectors(const unsigned char* inputBufA, const unsigned char* inputBufB,
                        unsigned char* outputBufC, unsigned char strideA, unsigned char strideB,
                        unsigned char strideC, const hkMatrix4f& cFromA, const hkMatrix4f& cFromB) const;
};

// Rotates each entry's vertex of A and of B into C's space and blends them: A by its
// weight, B by the rest of it. The rotation is done in place, so the two vertices are
// the only vectors the loop keeps.
// src: PC_PDB_2019 0x141eb13f0
template <>
void hclBlendSomeVerticesOperator::_blend_vectors<1>(
    const unsigned char* inputBufA, const unsigned char* inputBufB, unsigned char* outputBufC,
    unsigned char strideA, unsigned char strideB, unsigned char strideC,
    const hkMatrix4f& cFromA, const hkMatrix4f& cFromB) const
{
    const unsigned int numEntries = static_cast<unsigned int>(m_blendEntries.getSize());
    for (unsigned int i = 0; i < numEntries; ++i)
    {
        const BlendEntry& entry = m_blendEntries[i];
        const int vertexIndex = entry.m_vertexIndex;
        const float* sourceA = reinterpret_cast<const float*>(inputBufA + strideA * vertexIndex);
        const float* sourceB = reinterpret_cast<const float*>(inputBufB + strideB * vertexIndex);
        float* destination = reinterpret_cast<float*>(outputBufC + strideC * vertexIndex);

        hkVector4f positionA;
        hkVector4f positionB;
        positionA.set(sourceA[0], sourceA[1], sourceA[2], 0.0f);
        positionB.set(sourceB[0], sourceB[1], sourceB[2], 0.0f);

        cFromA.transformDirection(positionA, positionA);
        cFromB.transformDirection(positionB, positionB);

        const float weightA = entry.m_blendWeight;
        destination[0] = weightA * positionA(0) + (1.0f - weightA) * positionB(0);
        destination[1] = weightA * positionA(1) + (1.0f - weightA) * positionB(1);
        destination[2] = weightA * positionA(2) + (1.0f - weightA) * positionB(2);
    }
}
}   // namespace f4m_141eb13f0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
