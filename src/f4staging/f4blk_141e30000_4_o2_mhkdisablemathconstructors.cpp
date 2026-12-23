// src/f4staging/f4blk_141e30000_4_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e34500
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e34500 {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = hkUint32(ticks);
        }
    };
    static hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    hkBool memoryAvailable() { return m_end < m_capacityMinusReserve; }
    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }
    void addTimer(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = name;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusReserve;
    hkBool m_isBufferAllocatedOnTheHeap;
};

struct hclVectorBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    hkUint32 m_numTriangles;
    hkUint8 m_stride;
};

// src: PC_PDB_2019 0x141e34500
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
    hkStringPtr m_name;
    hkUint32 m_type;
};

// Q14: Each input keeps a copy of the stream descriptor and reads four lanes into an output reference.
class SimdVertexFrameUpdateInput
{
public:
    SimdVertexFrameUpdateInput(const hclVectorBuffer& buffer) : m_buffer(buffer) {}
    void getVector(hkUint32 index, hkVector4f& vectorOut) const
    {
        vectorOut = *reinterpret_cast<const hkVector4f*>(static_cast<const hkUint8*>(m_buffer.m_bufferStart) + hkUlong(index) * m_buffer.m_stride);
    }
    hclVectorBuffer m_buffer;
};

// Q14: Only XYZ is written to each output stream.
class FloatVertexFrameUpdateOutput
{
public:
    FloatVertexFrameUpdateOutput(const hclVectorBuffer& buffer) : m_buffer(buffer) {}
    void setVector(int index, hkVector4fParameter vector)
    {
        vector.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<hkFloat32*>(static_cast<hkUint8*>(m_buffer.m_bufferStart) + index * m_buffer.m_stride));
    }
    hclVectorBuffer m_buffer;
};

class hclUpdateSomeVertexFramesOperator : public hclOperator
{
public:
    struct Triangle;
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
    void _execute_TB(hclBuffer& meshInOut) const;
};

// src: PC_PDB_2019 0x141e34500
template <>
void hclUpdateSomeVertexFramesOperator::_execute_TB<SimdVertexFrameUpdateInput, SimdVertexFrameUpdateInput, FloatVertexFrameUpdateOutput, FloatVertexFrameUpdateOutput>(hclBuffer& meshInOut) const
{
    hkMonitorStream::getInstancePtr()->addTimer("TtUpdate Some Vertex Frames (TB)");
    SimdVertexFrameUpdateInput positionsPlug(meshInOut.m_positions);
    SimdVertexFrameUpdateInput normalsPlug(meshInOut.m_normals);
    FloatVertexFrameUpdateOutput tangentsPlug(meshInOut.m_tangents);
    FloatVertexFrameUpdateOutput biTangentsPlug(meshInOut.m_biTangents);

    const int numVertices = m_selectionVertexToInvolvedVertex.getSize();
    const int numBatches = numVertices / 4;
    int sv = 0;
    for (int b = 0; b < numBatches; b++)
    {
        // Q14: Reuse the four selection indices for both vertex and reference lookups.
        const int sv0 = sv;
        const int sv1 = sv + 1;
        const int sv2 = sv + 2;
        const int sv3 = sv + 3;

        // Q14: Keep the four mesh indices together for the input and output streams.
        hkUint16 vertices[4];
        vertices[0] = m_involvedVertices[m_selectionVertexToInvolvedVertex[sv0]];
        vertices[1] = m_involvedVertices[m_selectionVertexToInvolvedVertex[sv1]];
        vertices[2] = m_involvedVertices[m_selectionVertexToInvolvedVertex[sv2]];
        vertices[3] = m_involvedVertices[m_selectionVertexToInvolvedVertex[sv3]];

        hkVector4f normal0; normalsPlug.getVector(vertices[0], normal0);
        hkVector4f normal1; normalsPlug.getVector(vertices[1], normal1);
        hkVector4f normal2; normalsPlug.getVector(vertices[2], normal2);
        hkVector4f normal3; normalsPlug.getVector(vertices[3], normal3);

        hkVector4f referencePosition0; positionsPlug.getVector(m_referenceVertices[sv0], referencePosition0);
        hkVector4f position0; positionsPlug.getVector(vertices[0], position0);
        hkVector4f edge0; edge0.setSub(referencePosition0, position0);
        hkVector4f referencePosition1; positionsPlug.getVector(m_referenceVertices[sv1], referencePosition1);
        hkVector4f position1; positionsPlug.getVector(vertices[1], position1);
        hkVector4f edge1; edge1.setSub(referencePosition1, position1);
        hkVector4f referencePosition2; positionsPlug.getVector(m_referenceVertices[sv2], referencePosition2);
        hkVector4f position2; positionsPlug.getVector(vertices[2], position2);
        hkVector4f edge2; edge2.setSub(referencePosition2, position2);
        hkVector4f referencePosition3; positionsPlug.getVector(m_referenceVertices[sv3], referencePosition3);
        hkVector4f position3; positionsPlug.getVector(vertices[3], position3);
        hkVector4f edge3; edge3.setSub(referencePosition3, position3);

        // Q14: Broadcast each scalar dot product to remove the edge component along the normal.
        { hkVector4f projection; projection.setAll(edge0.dot<3>(normal0).getReal()); edge0.subMul(normal0, projection); }
        { hkVector4f projection; projection.setAll(edge1.dot<3>(normal1).getReal()); edge1.subMul(normal1, projection); }
        { hkVector4f projection; projection.setAll(edge2.dot<3>(normal2).getReal()); edge2.subMul(normal2, projection); }
        { hkVector4f projection; projection.setAll(edge3.dot<3>(normal3).getReal()); edge3.subMul(normal3, projection); }
        edge0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

        hkVector4f tangent0; tangent0.setCross(normal0, edge0);
        hkVector4f tangent1; tangent1.setCross(normal1, edge1);
        hkVector4f tangent2; tangent2.setCross(normal2, edge2);
        hkVector4f tangent3; tangent3.setCross(normal3, edge3);
        { hkVector4f sinAngle; sinAngle.setAll(m_tangentEdgeSinAngle[sv]); tangent0.mul(sinAngle); }
        { hkVector4f cosAngle; cosAngle.setAll(m_tangentEdgeCosAngle[sv]); tangent0.addMul(cosAngle, edge0); }
        { hkVector4f sinAngle; sinAngle.setAll(m_tangentEdgeSinAngle[sv + 1]); tangent1.mul(sinAngle); }
        { hkVector4f cosAngle; cosAngle.setAll(m_tangentEdgeCosAngle[sv + 1]); tangent1.addMul(cosAngle, edge1); }
        { hkVector4f sinAngle; sinAngle.setAll(m_tangentEdgeSinAngle[sv + 2]); tangent2.mul(sinAngle); }
        { hkVector4f cosAngle; cosAngle.setAll(m_tangentEdgeCosAngle[sv + 2]); tangent2.addMul(cosAngle, edge2); }
        { hkVector4f sinAngle; sinAngle.setAll(m_tangentEdgeSinAngle[sv + 3]); tangent3.mul(sinAngle); }
        { hkVector4f cosAngle; cosAngle.setAll(m_tangentEdgeCosAngle[sv + 3]); tangent3.addMul(cosAngle, edge3); }
        tangentsPlug.setVector(vertices[0], tangent0);
        tangentsPlug.setVector(vertices[1], tangent1);
        tangentsPlug.setVector(vertices[2], tangent2);
        tangentsPlug.setVector(vertices[3], tangent3);

        hkVector4f biTangent0; biTangent0.setCross(normal0, tangent0);
        hkVector4f biTangent1; biTangent1.setCross(normal1, tangent1);
        hkVector4f biTangent2; biTangent2.setCross(normal2, tangent2);
        hkVector4f biTangent3; biTangent3.setCross(normal3, tangent3);
        { hkVector4f flip; flip.setAll(m_biTangentFlip[sv]); biTangent0.mul(flip); }
        { hkVector4f flip; flip.setAll(m_biTangentFlip[sv + 1]); biTangent1.mul(flip); }
        { hkVector4f flip; flip.setAll(m_biTangentFlip[sv + 2]); biTangent2.mul(flip); }
        { hkVector4f flip; flip.setAll(m_biTangentFlip[sv + 3]); biTangent3.mul(flip); }
        biTangentsPlug.setVector(vertices[0], biTangent0);
        biTangentsPlug.setVector(vertices[1], biTangent1);
        biTangentsPlug.setVector(vertices[2], biTangent2);
        biTangentsPlug.setVector(vertices[3], biTangent3);
        sv += 4;
    }

    // Q14: Read the selection size again and narrow to a byte before taking the remainder.
    const hkUint8 rest = hkUint8(m_selectionVertexToInvolvedVertex.getSize()) % 4;
    for (hkUint8 i = 0; i < rest; i++)
    {
        const hkUint16 vertex = m_involvedVertices[m_selectionVertexToInvolvedVertex[sv]];
        hkVector4f normal; normalsPlug.getVector(vertex, normal);
        hkVector4f referencePosition; positionsPlug.getVector(m_referenceVertices[sv], referencePosition);
        hkVector4f position; positionsPlug.getVector(vertex, position);
        hkVector4f edge; edge.setSub(referencePosition, position);
        { hkVector4f projection; projection.setAll(edge.dot<3>(normal).getReal()); edge.subMul(normal, projection); }
        edge.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        // Q14: Reuse the YZX permutation of the normal in both cross products.
        hkVector4f normalYZX;
        normalYZX.setPermutation<hkVectorPermutation::YZXW>(normal);
        hkVector4f tangent;
        tangent.setPermutation<hkVectorPermutation::YZXW>(edge);
        tangent.mul(normal);
        tangent.subMul(normalYZX, edge);
        tangent.setPermutation<hkVectorPermutation::YZXW>(tangent);
        { hkVector4f sinAngle; sinAngle.setAll(m_tangentEdgeSinAngle[sv]); tangent.mul(sinAngle); }
        { hkVector4f cosAngle; cosAngle.setAll(m_tangentEdgeCosAngle[sv]); tangent.addMul(cosAngle, edge); }
        tangentsPlug.setVector(vertex, tangent);
        hkVector4f biTangent;
        biTangent.setPermutation<hkVectorPermutation::YZXW>(tangent);
        biTangent.mul(normal);
        biTangent.m_quad = _mm_sub_ps(biTangent.m_quad, _mm_mul_ps(normalYZX.m_quad, tangent.m_quad));
        biTangent.setPermutation<hkVectorPermutation::YZXW>(biTangent);
        { hkVector4f flip; flip.setAll(m_biTangentFlip[sv]); biTangent.mul(flip); }
        biTangentsPlug.setVector(vertex, biTangent);
        sv++;
    }
    hkMonitorStream::getInstancePtr()->addTimer("Et");
}
}   // namespace f4m_141e34500
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
