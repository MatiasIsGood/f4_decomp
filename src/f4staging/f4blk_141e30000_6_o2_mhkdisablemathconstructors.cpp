// src/f4staging/f4blk_141e30000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141e36050
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e36050 {
#define HK_DISABLE_MATH_CONSTRUCTORS
// The monitor stores paired timer commands in its thread-local buffer.
class hkMonitorStream
{
  public:
    struct TimerCommand
    {
        const char *m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };
    bool memoryAvailable() const
    {
        return m_end < m_capacityMinus16;
    }
    void timerCommand(const char *name)
    {
        if (memoryAvailable())
        {
            TimerCommand *h = (TimerCommand *)m_end;
            h->m_commandAndMonitor = name;
            h->m_time0 = (hkUint32)__rdtsc();
            m_end = (char *)(h + 1);
        }
    }
    char *m_start;
    char *m_end;
    char *m_capacity;
    char *m_capacityMinus16;
};
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream__m_instance;
// Buffer layouts are inferred from the position, normal and tangent streams.
struct hclVectorBuffer
{
    void *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint8 m_unk0d;
    hkUint16 m_unk0e;
    hkUint32 m_flags;
    hkUint32 m_unk14;
};

struct hclTriangleBuffer
{
    void *m_bufferStart;
    hkUint32 m_numTriangles;
    hkUint8 m_stride;
    hkUint8 m_unk0d;
    hkUint16 m_unk0e;
};

class hclBuffer : public hkReferencedObject
{
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    hkUint32 m_currentShadowIndex;
};

class hclOperator : public hkReferencedObject
{
  public:
    hkUint64 m_unk10;
    hkUint64 m_unk18;
};

// reads a four-lane vertex vector of a buffer
class SimdVertexFrameUpdateInput
{
  public:
    SimdVertexFrameUpdateInput(hclVectorBuffer buffer) : m_buffer(buffer)
    {
    }

    void getVector(const hkUint32 &index, hkVector4f &vectorOut) const
    {
        vectorOut = *reinterpret_cast<const hkVector4f *>(static_cast<const hkUint8 *>(m_buffer.m_bufferStart) +
                                                          hkUlong(index) * m_buffer.m_stride);
    }

    hclVectorBuffer m_buffer;
};

// reads the float components of a vertex vector of a buffer
class FloatVertexFrameUpdateInput
{
  public:
    FloatVertexFrameUpdateInput(hclVectorBuffer buffer) : m_buffer(buffer)
    {
    }

    void getVector(const int &index, hkVector4f &vectorOut) const
    {
        vectorOut.load<4, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkFloat32 *>(
            static_cast<const hkUint8 *>(m_buffer.m_bufferStart) + index * m_buffer.m_stride));
    }

    hclVectorBuffer m_buffer;
};

// writes a four-lane vertex vector of a buffer
class SimdVertexFrameUpdateOutput
{
  public:
    SimdVertexFrameUpdateOutput(hclVectorBuffer buffer) : m_buffer(buffer)
    {
    }

    hkVector4f &at(int index) const
    {
        const hkUint8 stride = m_buffer.m_stride;
        return *reinterpret_cast<hkVector4f *>(
            &static_cast<hkUint8 *>(m_buffer.m_bufferStart)[hkUlong(index) * stride]);
    }

    void setVector(const hkUint32 &index, hkVector4fParameter vector)
    {
        *reinterpret_cast<hkVector4f *>(static_cast<hkUint8 *>(m_buffer.m_bufferStart) +
                                        hkUlong(index) * m_buffer.m_stride) = vector;
    }

    hclVectorBuffer m_buffer;
};

// Reuse the YZX permutation for both cross products in the scalar tail.
static __forceinline hkVector4f crossNormal(const hkVector4f &direction, const hkVector4f &ny,
                                            const hkVector4f &normal)
{
    hkVector4f n;
    n.setMul(direction, ny);
    hkVector4f dy;
    dy.setPermutation<hkVectorPermutation::YZXW>(direction);
    hkVector4f p;
    p.setMul(normal, dy);
    p.sub(n);
    hkVector4f d;
    d.setPermutation<hkVectorPermutation::YZXW>(p);
    return d;
}

class hclUpdateSomeVertexFramesOperator : public hclOperator
{
  public:
    struct Triangle
    {
        hkUint16 m_indices[3];
    };

    hkArray<Triangle, hkContainerHeapAllocator> m_involvedTriangles;
    hkArray<hkUint16, hkContainerHeapAllocator> m_involvedVertices;
    hkArray<hkUint16, hkContainerHeapAllocator> m_selectionVertexToInvolvedVertex;
    hkArray<hkUint16, hkContainerHeapAllocator> m_involvedVertexToNormalID;
    hkArray<hkUint8, hkContainerHeapAllocator> m_triangleFlips;
    hkArray<hkUint16, hkContainerHeapAllocator> m_referenceVertices;
    hkArray<hkReal, hkContainerHeapAllocator> m_tangentEdgeCosAngle;
    hkArray<hkReal, hkContainerHeapAllocator> m_tangentEdgeSinAngle;
    hkArray<hkReal, hkContainerHeapAllocator> m_biTangentFlip;
    hkUint32 m_bufferIdx;
    hkUint32 m_numUniqueNormalIDs;
    hkBool m_updateNormals;
    hkBool m_updateTangents;
    hkBool m_updateBiTangents;

  protected:
    template <typename PositionsInput, typename NormalsInput, typename TangentsOutput, typename BiTangentsOutput>
    void _execute_TB(hclBuffer &meshInOut) const;
};

// src: PC_PDB_2019 0x141e36050
template <>
void hclUpdateSomeVertexFramesOperator::_execute_TB<SimdVertexFrameUpdateInput, FloatVertexFrameUpdateInput,
                                                    SimdVertexFrameUpdateOutput, SimdVertexFrameUpdateOutput>(
    hclBuffer &meshInOut) const
{
    hkMonitorStream__m_instance.getData()->timerCommand("TtUpdate Some Vertex Frames (TB)");

    SimdVertexFrameUpdateInput positionsPlug(meshInOut.m_positions);
    FloatVertexFrameUpdateInput normalsPlug(meshInOut.m_normals);
    SimdVertexFrameUpdateOutput tangentsPlug(meshInOut.m_tangents);
    SimdVertexFrameUpdateOutput biTangentsPlug(meshInOut.m_biTangents);

    // Project four reference edges into their tangent planes, then rotate them
    // by the stored signed angles and apply the handedness of each bitangent.
    hkUint32 done = 0;
    const int numQuads = m_selectionVertexToInvolvedVertex.getSize() / 4;
    if (numQuads > 0)
    {
        int angle = 0;
        for (hkUint32 q = 0; q != hkUint32(numQuads); ++q)
        {
            const hkArray<hkReal, hkContainerHeapAllocator> &biTangentFlip = m_biTangentFlip;
            const hkUint16 i0 = m_involvedVertices.begin()[m_selectionVertexToInvolvedVertex[done]];
            const hkUint16 i1 = m_involvedVertices.begin()[m_selectionVertexToInvolvedVertex[done + 1]];
            const hkUint16 i2 = m_involvedVertices.begin()[m_selectionVertexToInvolvedVertex[done + 2]];
            const hkUint16 i3 = m_involvedVertices.begin()[m_selectionVertexToInvolvedVertex[done + 3]];

            hkVector4f n0;
            normalsPlug.getVector(i0, n0);
            hkVector4f n1;
            normalsPlug.getVector(i1, n1);
            hkVector4f n2;
            normalsPlug.getVector(i2, n2);
            hkVector4f n3;
            normalsPlug.getVector(i3, n3);

            hkVector4f edge0;
            positionsPlug.getVector(m_referenceVertices[done], edge0);
            hkVector4f pos0;
            positionsPlug.getVector(i0, pos0);
            edge0.sub(pos0);
            hkVector4f edge1;
            positionsPlug.getVector(m_referenceVertices[done + 1], edge1);
            hkVector4f pos1;
            positionsPlug.getVector(i1, pos1);
            edge1.sub(pos1);
            hkVector4f edge2;
            positionsPlug.getVector(m_referenceVertices[done + 2], edge2);
            hkVector4f pos2;
            positionsPlug.getVector(i2, pos2);
            edge2.sub(pos2);
            hkVector4f edge3;
            positionsPlug.getVector(m_referenceVertices[done + 3], edge3);
            hkVector4f pos3;
            positionsPlug.getVector(i3, pos3);
            edge3.sub(pos3);

            const hkReal proj0 = (edge0.dot<3>(n0)).getReal();
            const hkSimdFloat32 scalar0(proj0);
            hkVector4f t0;
            t0.setMul(n0, scalar0);
            t0.setSub(edge0, t0);
            const hkReal proj1 = (edge1.dot<3>(n1)).getReal();
            const hkSimdFloat32 scalar1(proj1);
            hkVector4f t1;
            t1.setMul(n1, scalar1);
            t1.setSub(edge1, t1);
            const hkReal proj2 = (edge2.dot<3>(n2)).getReal();
            const hkSimdFloat32 scalar2(proj2);
            hkVector4f t2;
            t2.setMul(n2, scalar2);
            t2.setSub(edge2, t2);
            const hkReal proj3 = (edge3.dot<3>(n3)).getReal();
            const hkSimdFloat32 scalar3(proj3);
            hkVector4f t3;
            t3.setMul(n3, scalar3);
            t3.setSub(edge3, t3);
            t0.mul(t0.lengthInverse<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>());
            t1.mul(t1.lengthInverse<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>());
            t2.mul(t2.lengthInverse<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>());
            t3.mul(t3.lengthInverse<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>());

            hkVector4f b0;
            b0.setCross(n0, t0);
            hkVector4f b1;
            b1.setCross(n1, t1);
            hkVector4f b2;
            b2.setCross(n2, t2);
            hkVector4f b3;
            b3.setCross(n3, t3);
            hkVector4f out0;
            out0.setMul(b0, hkSimdFloat32(m_tangentEdgeSinAngle.begin()[angle]));
            out0.addMul(t0, hkSimdFloat32(m_tangentEdgeCosAngle.begin()[angle]));
            hkVector4f out1;
            out1.setMul(b1, hkSimdFloat32(m_tangentEdgeSinAngle.begin()[angle + 1]));
            out1.addMul(t1, hkSimdFloat32(m_tangentEdgeCosAngle.begin()[angle + 1]));
            hkVector4f out2;
            out2.setMul(b2, hkSimdFloat32(m_tangentEdgeSinAngle.begin()[angle + 2]));
            out2.addMul(t2, hkSimdFloat32(m_tangentEdgeCosAngle.begin()[angle + 2]));
            hkVector4f out3;
            out3.setMul(b3, hkSimdFloat32(m_tangentEdgeSinAngle.begin()[angle + 3]));
            out3.addMul(t3, hkSimdFloat32(m_tangentEdgeCosAngle.begin()[angle + 3]));
            tangentsPlug.setVector(i0, out0);
            tangentsPlug.setVector(i1, out1);
            tangentsPlug.setVector(i2, out2);
            tangentsPlug.setVector(i3, out3);
            hkVector4f bt0;
            bt0.setCross(n0, out0);
            hkVector4f bt1;
            bt1.setCross(n1, out1);
            hkVector4f bt2;
            bt2.setCross(n2, out2);
            hkVector4f bt3;
            bt3.setCross(n3, out3);
            bt0.mul(hkSimdFloat32(biTangentFlip.begin()[angle]));
            bt1.mul(hkSimdFloat32(biTangentFlip.begin()[angle + 1]));
            bt2.mul(hkSimdFloat32(biTangentFlip.begin()[angle + 2]));
            bt3.mul(hkSimdFloat32(biTangentFlip.begin()[angle + 3]));
            biTangentsPlug.setVector(i0, bt0);
            biTangentsPlug.setVector(i1, bt1);
            biTangentsPlug.setVector(i2, bt2);
            biTangentsPlug.setVector(i3, bt3);

            angle += 4;
            done += 4;
        }
    }

    // Process any remaining selected vertices one at a time.
    const hkUint8 numRest = hkUint8(m_selectionVertexToInvolvedVertex.getSize()) % 4;
    int index = done;
    for (hkUint8 r = 0; r < numRest; r++, index++)
    {
        const hkArray<hkReal, hkContainerHeapAllocator> &tangentEdgeSinAngle = m_tangentEdgeSinAngle;
        const hkUint16 i0 = m_involvedVertices.begin()[m_selectionVertexToInvolvedVertex.begin()[index]];
        hkVector4f n0;
        normalsPlug.getVector(i0, n0);
        hkVector4f edge0;
        positionsPlug.getVector(m_referenceVertices.begin()[index], edge0);
        hkVector4f pos0;
        positionsPlug.getVector(i0, pos0);
        edge0.sub(pos0);
        const hkReal proj0 = (n0.dot<3>(edge0)).getReal();
        const hkSimdFloat32 scalar0(proj0);
        hkVector4f t0;
        t0.setMul(n0, scalar0);
        t0.setSub(edge0, t0);
        hkVector4f normalYzx;
        normalYzx.setPermutation<hkVectorPermutation::YZXW>(n0);
        t0.mul(t0.lengthInverse<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>());
        hkVector4f b0 = crossNormal(t0, normalYzx, n0);
        b0.mul(hkSimdFloat32(tangentEdgeSinAngle[index]));
        t0.mul(hkSimdFloat32(m_tangentEdgeCosAngle.begin()[index]));
        b0.add(t0);
        tangentsPlug.at(i0) = b0;
        const hkVector4f &tangent = tangentsPlug.at(i0);
        // The two shuffle inputs refer to the tangent just written to the buffer.
        hkVector4f negative;
        negative.setMul(normalYzx, tangentsPlug.at(i0));
        hkVector4f bt0;
        bt0.m_quad = _mm_shuffle_ps(tangent.m_quad, tangentsPlug.at(i0).m_quad, _MM_SHUFFLE(3, 0, 2, 1));
        bt0.mul(n0);
        bt0.sub(negative);
        bt0.setPermutation<hkVectorPermutation::YZXW>(bt0);
        bt0.mul(hkSimdFloat32(m_biTangentFlip.begin()[index]));
        biTangentsPlug.at(i0) = bt0;
    }

    hkMonitorStream__m_instance.getData()->timerCommand("Et");
}
}   // namespace f4m_141e36050
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
