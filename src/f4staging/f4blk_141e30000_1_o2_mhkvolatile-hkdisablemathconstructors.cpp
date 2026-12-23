// src/f4staging/f4blk_141e30000_1_o2_mhkvolatile-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141e31d90
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e31d90 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKVOLATILE_SPECIAL_MEMBERS

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    static __forceinline hkMonitorStream& getInstance();

    __forceinline hkBool memoryAvailable() const
    {
        return m_end < m_capacityMinus16;
    }

    __forceinline void* expandby(int size)
    {
        void* h = m_end;
        m_end = m_end + size;
        return h;
    }
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

__forceinline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *hkMonitorStream__m_instance.getData();
}

static __forceinline void hkTimerBegin(const char* name)
{
    hkMonitorStream& mStream = hkMonitorStream::getInstance();
    if (mStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
        h->m_commandAndMonitor = name;
        h->setTime();
        mStream.m_end = reinterpret_cast<char*>(h + 1);
    }
}

static __forceinline void hkTimerEnd()
{
    hkMonitorStream& mStream = hkMonitorStream::getInstance();
    if (mStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
        h->m_commandAndMonitor = "Et";
        h->setTime();
        mStream.m_end = reinterpret_cast<char*>(h + 1);
    }
}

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
    hkUint32 m_numElements;
    hkUint8 m_stride;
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
static_assert(sizeof(hclBuffer) == 272, "hclBuffer size");

class FloatVertexFrameUpdateInput
{
public:
    static __forceinline hkVector4f get(const hclVectorBuffer& buf, int idx)
    {
        hkVector4f v;
        v.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkFloat32*>(
            reinterpret_cast<const hkUint8*>(buf.m_bufferStart) + idx * buf.m_stride));
        return v;
    }
};

class FloatVertexFrameUpdateOutput
{
public:
    static __forceinline void set(const hclVectorBuffer& buf, int idx, hkVector4fParameter v)
    {
        v.store<3>(reinterpret_cast<hkFloat32*>(
            reinterpret_cast<hkUint8*>(buf.m_bufferStart) + idx * buf.m_stride));
    }
};

class hclOperator : public hkReferencedObject
{
public:
    const char* m_name;
    hkUint32 m_type;
};
static_assert(sizeof(hclOperator) == 32, "hclOperator size");

class hclUpdateSomeVertexFramesOperator : public hclOperator
{
public:
    struct Triangle
    {
        hkUint16 m_indices[3];
    };

    hkArray<Triangle> m_involvedTriangles;
    hkArray<hkUint16> m_involvedVertices;
    hkArray<hkUint16> m_selectionVertexToInvolvedVertex;
    hkArray<hkUint16> m_involvedVertexToNormalID;
    hkArray<hkUint8> m_triangleFlips;
    hkArray<hkUint16> m_referenceVertices;
    hkArray<hkFloat32> m_tangentEdgeCosAngle;
    hkArray<hkFloat32> m_tangentEdgeSinAngle;
    hkArray<hkFloat32> m_biTangentFlip;
    hkUint32 m_bufferIdx;
    hkUint32 m_numUniqueNormalIDs;
    hkBool m_updateNormals;
    hkBool m_updateTangents;
    hkBool m_updateBiTangents;

protected:
    template <typename PosInput, typename NormInput, typename TanOutput>
    void _execute_T(hclBuffer& meshInOut) const;
};
static_assert(sizeof(hclUpdateSomeVertexFramesOperator) == 0xc0, "hclUpdateSomeVertexFramesOperator size");

// src: PC_PDB_2019 0x141e31d90
template <typename PosInput, typename NormInput, typename TanOutput>
void hclUpdateSomeVertexFramesOperator::_execute_T(hclBuffer& meshInOut) const
{
    hkTimerBegin("TtUpdate Some Vertex Frames (T)");

    hclVectorBuffer positionsPlug = meshInOut.m_positions;
    hclVectorBuffer normalsPlug = meshInOut.m_normals;
    hclVectorBuffer tangentsPlug = meshInOut.m_tangents;

    const int numVertices = m_selectionVertexToInvolvedVertex.getSize();
    const int numGroups = numVertices / 4;
    int currentIdx = 0;
    for (int g = 0; g < numGroups; ++g)
    {
        const int i = currentIdx;
        const hkUint16 v0 = m_involvedVertices[m_selectionVertexToInvolvedVertex[i + 0]];
        const hkUint16 v1 = m_involvedVertices[m_selectionVertexToInvolvedVertex[i + 1]];
        const hkUint16 v2 = m_involvedVertices[m_selectionVertexToInvolvedVertex[i + 2]];
        const hkUint16 v3 = m_involvedVertices[m_selectionVertexToInvolvedVertex[i + 3]];

        const hkVector4f n0 = NormInput::get(normalsPlug, v0);
        const hkVector4f n1 = NormInput::get(normalsPlug, v1);
        const hkVector4f n2 = NormInput::get(normalsPlug, v2);
        const hkVector4f n3 = NormInput::get(normalsPlug, v3);

        const hkVector4f p0 = PosInput::get(positionsPlug, v0);
        const hkVector4f p1 = PosInput::get(positionsPlug, v1);
        const hkVector4f p2 = PosInput::get(positionsPlug, v2);
        const hkVector4f p3 = PosInput::get(positionsPlug, v3);

        const hkUint16 ref0 = m_referenceVertices[currentIdx + 0];
        const hkUint16 ref1 = m_referenceVertices[currentIdx + 1];
        const hkUint16 ref2 = m_referenceVertices[currentIdx + 2];
        const hkUint16 ref3 = m_referenceVertices[currentIdx + 3];

        const hkVector4f r0 = PosInput::get(positionsPlug, ref0);
        const hkVector4f r1 = PosInput::get(positionsPlug, ref1);
        const hkVector4f r2 = PosInput::get(positionsPlug, ref2);
        const hkVector4f r3 = PosInput::get(positionsPlug, ref3);

        hkVector4f e0, e1, e2, e3;
        e0.setSub(r0, p0);
        e1.setSub(r1, p1);
        e2.setSub(r2, p2);
        e3.setSub(r3, p3);

        hkVector4f u0, u1, u2, u3;
        const hkFloat32 f0 = n0.dot<3>(e0); u0.setSubMul(e0, n0, hkSimdFloat32(f0));
        const hkFloat32 f1 = n1.dot<3>(e1); u1.setSubMul(e1, n1, hkSimdFloat32(f1));
        const hkFloat32 f2 = n2.dot<3>(e2); u2.setSubMul(e2, n2, hkSimdFloat32(f2));
        const hkFloat32 f3 = n3.dot<3>(e3); u3.setSubMul(e3, n3, hkSimdFloat32(f3));

        u0.fastNormalize3();
        u1.fastNormalize3();
        u2.fastNormalize3();
        u3.fastNormalize3();

        hkVector4f t0, t1, t2, t3;
        t0.setCross(n0, u0);
        t1.setCross(n1, u1);
        t2.setCross(n2, u2);
        t3.setCross(n3, u3);
        t0.mul(hkSimdFloat32(m_tangentEdgeSinAngle[i + 0]));
        t0.addMul(hkSimdFloat32(m_tangentEdgeCosAngle[currentIdx + 0]), u0);
        t1.mul(hkSimdFloat32(m_tangentEdgeSinAngle[i + 1]));
        t1.addMul(hkSimdFloat32(m_tangentEdgeCosAngle[currentIdx + 1]), u1);
        t2.mul(hkSimdFloat32(m_tangentEdgeSinAngle[i + 2]));
        t2.addMul(hkSimdFloat32(m_tangentEdgeCosAngle[currentIdx + 2]), u2);
        t3.mul(hkSimdFloat32(m_tangentEdgeSinAngle[i + 3]));
        t3.addMul(hkSimdFloat32(m_tangentEdgeCosAngle[currentIdx + 3]), u3);

        TanOutput::set(tangentsPlug, v0, t0);
        TanOutput::set(tangentsPlug, v1, t1);
        TanOutput::set(tangentsPlug, v2, t2);
        TanOutput::set(tangentsPlug, v3, t3);
        currentIdx += 4;
    }

    const hkUint8 numRemainder = static_cast<hkUint8>(static_cast<hkUint8>(m_selectionVertexToInvolvedVertex.getSize()) % 4);
    for (hkUint8 r = 0; r < numRemainder; ++r)
    {
        const int v = m_involvedVertices[m_selectionVertexToInvolvedVertex[currentIdx]];
        const hkVector4f n = NormInput::get(normalsPlug, v);
        const hkUint16 ref = m_referenceVertices[currentIdx];
        const hkVector4f p = PosInput::get(positionsPlug, v);
        const hkVector4f refPos = PosInput::get(positionsPlug, ref);
        hkVector4f e;
        e.setSub(refPos, p);

        hkVector4f u;
        const hkFloat32 f = n.dot<3>(e); u.setSubMul(e, n, hkSimdFloat32(f));
        u.fastNormalize3();

        hkVector4f t;
        t.setCross(n, u);
        t.mul(hkSimdFloat32(m_tangentEdgeSinAngle[currentIdx]));
        t.addMul(hkSimdFloat32(m_tangentEdgeCosAngle[currentIdx]), u);

        TanOutput::set(tangentsPlug, v, t);
        ++currentIdx;
    }

    hkTimerEnd();
}

template void hclUpdateSomeVertexFramesOperator::_execute_T<FloatVertexFrameUpdateInput, FloatVertexFrameUpdateInput, FloatVertexFrameUpdateOutput>(hclBuffer& meshInOut) const;
}   // namespace f4m_141e31d90
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
