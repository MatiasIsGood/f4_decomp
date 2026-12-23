// src/f4staging/f4blk_141e30000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e333f0
namespace f4m_141e333f0 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            entry->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
};
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
    const void *simdAddress(hkUlong vertex) const {
        return static_cast<const char *>(m_bufferStart) + vertex * m_stride;
    }
    void *writeAddress(int vertex) const { return static_cast<char *>(m_bufferStart) + vertex * m_stride; }
};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents;
};
enum hclOperatorType {};
class hclOperator : public hkReferencedObject {
  protected:
    hkStringPtr m_name;
    hkEnum<hclOperatorType, unsigned> m_type;
};
class SimdVertexFrameUpdateInput {
  public:
    static __forceinline const hkVector4f &read(const hclVectorBuffer &buffer, unsigned vertex) {
        return *reinterpret_cast<const hkVector4f *>(buffer.simdAddress(vertex));
    }
};
class FloatVertexFrameUpdateInput {
  public:
    static __forceinline hkVector4f read(const hclVectorBuffer &buffer, int vertex) {
        const char *start = static_cast<const char *>(buffer.m_bufferStart);
        hkVector4f normal;
        normal.load<4, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<const float *>(start + vertex * buffer.m_stride));
        return normal;
    }
};
class FloatVertexFrameUpdateOutput {
  public:
    static __forceinline void write(const hclVectorBuffer &buffer, int vertex, const hkVector4f &tangent) {
        void *dst = buffer.writeAddress(vertex);
        tangent.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<float *>(dst));
    }
};
class hclUpdateSomeVertexFramesOperator : public hclOperator {
  protected:
    struct Triangle {
        hkUint16 m_indices[3];
    };
    hkArray<Triangle> m_involvedTriangles;
    hkArray<hkUint16> m_involvedVertices, m_selectionVertexToInvolvedVertex, m_involvedVertexToNormalID;
    hkArray<hkUint8> m_triangleFlips;
    hkArray<hkUint16> m_referenceVertices;
    hkArray<float> m_tangentEdgeCosAngle, m_tangentEdgeSinAngle, m_biTangentFlip;
    hkUint32 m_bufferIdx, m_numUniqueNormalIDs;
    hkBool m_updateNormals, m_updateTangents, m_updateBiTangents;
    __forceinline void rotateTangent(hkVector4f &tangent, const hkVector4f &edge, hkLong index) const {
        const hkSimdFloat32 sine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[index]));
        const hkSimdFloat32 cosine =
            hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[index]));
        tangent.mul(sine);
        tangent.addMul(edge, cosine);
    }
    template <class Position, class Normal, class Tangent> void _execute_T(hclBuffer &meshInOut) const;
};

static __forceinline void projectOntoPlane(hkVector4f &edge, const hkVector4f &normal) {
    hkVector4f projection;
    projection.setDot<3>(edge, normal);
    edge.subMul(normal, hkSimdFloat32::fromFloat(projection(0)));
}

// src: PC_PDB_2019 0x141e333f0
template <class Position, class Normal, class Tangent>
void hclUpdateSomeVertexFramesOperator::_execute_T(hclBuffer &meshInOut) const {
    hkMonitorStream::getInstance().timer("TtUpdate Some Vertex Frames (T)");
    const hclVectorBuffer positionsPlug = meshInOut.m_positions;
    const hclVectorBuffer normalsPlug = meshInOut.m_normals;
    const hclVectorBuffer tangentsPlug = meshInOut.m_tangents;
    int i = 0;
    const int count = m_selectionVertexToInvolvedVertex.getSize();
    const int groups = count / 4;
    for (int group = 0; group < groups; ++group, i += 4) {
        const hkUint16 *selectionMap = m_selectionVertexToInvolvedVertex.begin();
        const hkLong start = i;
        const hkLong second = start + 1, third = start + 2, fourth = start + 3;
        hkVector4f edge0, edge1, edge2, edge3, tangent0, tangent1, tangent2, tangent3;
        const hkUint16 vertex0 = m_involvedVertices[selectionMap[start]];
        const hkUint16 vertex1 = m_involvedVertices[selectionMap[second]];
        const hkUint16 vertex2 = m_involvedVertices[selectionMap[third]];
        const hkUint16 vertex3 = m_involvedVertices[selectionMap[fourth]];
        hkVector4f normal0 = Normal::read(normalsPlug, vertex0);
        hkVector4f normal1 = Normal::read(normalsPlug, vertex1);
        hkVector4f normal2 = Normal::read(normalsPlug, vertex2);
        hkVector4f normal3 = Normal::read(normalsPlug, vertex3);
        edge0.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[start]),
                     Position::read(positionsPlug, vertex0));
        edge1.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[second]),
                     Position::read(positionsPlug, vertex1));
        edge2.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[third]),
                     Position::read(positionsPlug, vertex2));
        edge3.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[fourth]),
                     Position::read(positionsPlug, vertex3));
        projectOntoPlane(edge0, normal0);
        projectOntoPlane(edge1, normal1);
        projectOntoPlane(edge2, normal2);
        projectOntoPlane(edge3, normal3);
        edge0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        tangent0.setPermutation<hkVectorPermutation::YZXW>(edge0);
        tangent0.mul(normal0);
        normal0.setPermutation<hkVectorPermutation::YZXW>(normal0);
        tangent0.subMul(normal0, edge0);
        tangent0.setPermutation<hkVectorPermutation::YZXW>(tangent0);
        tangent1.setPermutation<hkVectorPermutation::YZXW>(edge1);
        tangent1.mul(normal1);
        normal1.setPermutation<hkVectorPermutation::YZXW>(normal1);
        tangent1.subMul(normal1, edge1);
        tangent1.setPermutation<hkVectorPermutation::YZXW>(tangent1);
        tangent2.setPermutation<hkVectorPermutation::YZXW>(edge2);
        tangent2.mul(normal2);
        normal2.setPermutation<hkVectorPermutation::YZXW>(normal2);
        tangent2.subMul(normal2, edge2);
        tangent2.setPermutation<hkVectorPermutation::YZXW>(tangent2);
        tangent3.setPermutation<hkVectorPermutation::YZXW>(edge3);
        tangent3.mul(normal3);
        normal3.setPermutation<hkVectorPermutation::YZXW>(normal3);
        tangent3.subMul(normal3, edge3);
        tangent3.setPermutation<hkVectorPermutation::YZXW>(tangent3);
        rotateTangent(tangent0, edge0, start);
        rotateTangent(tangent1, edge1, second);
        rotateTangent(tangent2, edge2, third);
        rotateTangent(tangent3, edge3, fourth);
        Tangent::write(tangentsPlug, vertex0, tangent0);
        Tangent::write(tangentsPlug, vertex1, tangent1);
        Tangent::write(tangentsPlug, vertex2, tangent2);
        Tangent::write(tangentsPlug, vertex3, tangent3);
    }
    const hkUint8 selectionCountLow = hkUint8(m_selectionVertexToInvolvedVertex.getSize());
    const int remaining = hkUint8(selectionCountLow % 4);
    for (hkUint8 j = 0; j < remaining; ++j, ++i) {
        const hkLong start = i;
        hkUint16 vertex = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        hkVector4f normal = Normal::read(normalsPlug, vertex);
        hkVector4f edge, tangent;
        edge.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[start]),
                    Position::read(positionsPlug, vertex));
        projectOntoPlane(edge, normal);
        edge.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        tangent.setPermutation<hkVectorPermutation::YZXW>(edge);
        tangent.mul(normal);
        normal.setPermutation<hkVectorPermutation::YZXW>(normal);
        tangent.subMul(normal, edge);
        tangent.setPermutation<hkVectorPermutation::YZXW>(tangent);
        const hkSimdFloat32 cosine =
            hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[start]));
        const hkSimdFloat32 sine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[start]));
        tangent.mul(sine);
        tangent.addMul(edge, cosine);
        Tangent::write(tangentsPlug, vertex, tangent);
    }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
template void
hclUpdateSomeVertexFramesOperator::_execute_T<SimdVertexFrameUpdateInput, FloatVertexFrameUpdateInput,
                                              FloatVertexFrameUpdateOutput>(hclBuffer &) const;
}   // namespace f4m_141e333f0

// @f4 0x141e33b90
namespace f4m_141e33b90 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            entry->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
};
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
    __forceinline const float *components(int vertex) const {
        const int offset = vertex * m_stride;
        return reinterpret_cast<const float *>(static_cast<const char *>(m_bufferStart) + offset);
    }

};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
};
enum hclOperatorType {};
class hclOperator : public hkReferencedObject {
  protected:
    hkStringPtr m_name;
    hkEnum<hclOperatorType, unsigned> m_type;
};
class FloatVertexFrameUpdateInput {
  public:
    static __forceinline hkVector4f read(const hclVectorBuffer &buffer, int vertex) {
        hkVector4f value;
        value.load<4, HK_IO_NATIVE_ALIGNED>(buffer.components(vertex));
        return value;
    }
};
class FloatVertexFrameUpdateOutput {
  public:
    static __forceinline void write(const hclVectorBuffer &buffer, int vertex,
                                    const hkVector4f &tangent) {
        const int offset = vertex * buffer.m_stride;
        char *dst = static_cast<char *>(buffer.m_bufferStart) + offset;
        tangent.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<float *>(dst));
    }
};
class hclUpdateSomeVertexFramesOperator : public hclOperator {
  protected:
    struct Triangle {
        hkUint16 m_indices[3];
    };
    hkArray<Triangle> m_involvedTriangles;
    hkArray<hkUint16> m_involvedVertices, m_selectionVertexToInvolvedVertex, m_involvedVertexToNormalID;
    hkArray<hkUint8> m_triangleFlips;
    hkArray<hkUint16> m_referenceVertices;
    hkArray<float> m_tangentEdgeCosAngle, m_tangentEdgeSinAngle, m_biTangentFlip;
    hkUint32 m_bufferIdx, m_numUniqueNormalIDs;
    hkBool m_updateNormals, m_updateTangents, m_updateBiTangents;
    __forceinline void rotateTangent(hkVector4f &tangent, const hkVector4f &edge, hkLong index) const {
        const hkSimdFloat32 sine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[index]));
        const hkSimdFloat32 cosine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[index]));
        tangent.mul(sine);
        tangent.addMul(edge, cosine);
    }
    template <class Position, class Normal, class Tangent, class BiTangent> void _execute_TB(hclBuffer &meshInOut) const;
};

static __forceinline void projectOntoPlane(hkVector4f &edge, const hkVector4f &normal) {
    hkVector4f projection;
    projection.setDot<3>(edge, normal);
    edge.subMul(normal, hkSimdFloat32::fromFloat(projection(0)));
}

// src: PC_PDB_2019 0x141e33b90
template <class Position, class Normal, class Tangent, class BiTangent>
void hclUpdateSomeVertexFramesOperator::_execute_TB(hclBuffer &meshInOut) const {
    hkMonitorStream::getInstance().timer("TtUpdate Some Vertex Frames (TB)");
    const hclVectorBuffer positionsPlug = meshInOut.m_positions;
    const hclVectorBuffer normalsPlug = meshInOut.m_normals;
    const hclVectorBuffer tangentsPlug = meshInOut.m_tangents;
    const hclVectorBuffer biTangentsPlug = meshInOut.m_biTangents;
    int i = 0;
    const int groups = m_selectionVertexToInvolvedVertex.getSize() / 4;
    for (int group = 0; group < groups; ++group, i += 4) {
        const hkLong start = i;
        const hkLong second = start + 1, third = start + 2, fourth = start + 3;
        hkVector4f edge0, edge1, edge2, edge3;
        hkVector4f tangent0, tangent1, tangent2, tangent3;

        const hkUint16 vertex0 = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        const hkUint16 vertex1 = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[second]];
        const hkUint16 vertex2 = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[third]];
        const hkUint16 vertex3 = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[fourth]];
        const hkVector4f normal0 = Normal::read(normalsPlug, vertex0);
        const hkVector4f normal1 = Normal::read(normalsPlug, vertex1);
        const hkVector4f normal2 = Normal::read(normalsPlug, vertex2);
        const hkVector4f normal3 = Normal::read(normalsPlug, vertex3);

        const hkVector4f position0 = Position::read(positionsPlug, vertex0);
        const hkVector4f position1 = Position::read(positionsPlug, vertex1);
        const hkVector4f position2 = Position::read(positionsPlug, vertex2);
        const hkVector4f position3 = Position::read(positionsPlug, vertex3);
        hkUint16 reference[4];
        reference[0] = m_referenceVertices.begin()[start];
        reference[1] = m_referenceVertices.begin()[second];
        reference[2] = m_referenceVertices.begin()[third];
        reference[3] = m_referenceVertices.begin()[fourth];

        const hkVector4f referencePosition0 = Position::read(positionsPlug, reference[0]);
        const hkVector4f referencePosition1 = Position::read(positionsPlug, reference[1]);
        const hkVector4f referencePosition2 = Position::read(positionsPlug, reference[2]);
        const hkVector4f referencePosition3 = Position::read(positionsPlug, reference[3]);
        edge0.setSub(referencePosition0, position0);
        edge1.setSub(referencePosition1, position1);
        edge2.setSub(referencePosition2, position2);
        edge3.setSub(referencePosition3, position3);
        projectOntoPlane(edge0, normal0);
        projectOntoPlane(edge1, normal1);
        projectOntoPlane(edge2, normal2);
        projectOntoPlane(edge3, normal3);
        edge0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

        tangent0.setCross(normal0, edge0);
        tangent1.setCross(normal1, edge1);
        tangent2.setCross(normal2, edge2);
        tangent3.setCross(normal3, edge3);

        const hkSimdFloat32 sine0 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[start]));
        const hkSimdFloat32 cosine0 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[start]));
        tangent0.mul(sine0);
        tangent0.addMul(edge0, cosine0);
        const hkSimdFloat32 sine1 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[second]));
        const hkSimdFloat32 cosine1 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[second]));
        tangent1.mul(sine1);
        tangent1.addMul(edge1, cosine1);
        const hkSimdFloat32 sine2 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[third]));
        const hkSimdFloat32 cosine2 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[third]));
        tangent2.mul(sine2);
        tangent2.addMul(edge2, cosine2);
        const hkSimdFloat32 sine3 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[fourth]));
        const hkSimdFloat32 cosine3 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[fourth]));
        tangent3.mul(sine3);
        tangent3.addMul(edge3, cosine3);

        Tangent::write(tangentsPlug, vertex0, tangent0);
        Tangent::write(tangentsPlug, vertex1, tangent1);
        Tangent::write(tangentsPlug, vertex2, tangent2);
        Tangent::write(tangentsPlug, vertex3, tangent3);

        hkVector4f biTangent0, biTangent1, biTangent2, biTangent3;
        biTangent0.setCross(normal0, tangent0);
        biTangent1.setCross(normal1, tangent1);
        biTangent2.setCross(normal2, tangent2);
        biTangent3.setCross(normal3, tangent3);

        const hkArray<float> &flips = m_biTangentFlip;
        biTangent0.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[start])));
        biTangent1.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[second])));
        biTangent2.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[third])));
        biTangent3.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[fourth])));
        BiTangent::write(biTangentsPlug, vertex0, biTangent0);
        BiTangent::write(biTangentsPlug, vertex1, biTangent1);
        BiTangent::write(biTangentsPlug, vertex2, biTangent2);
        BiTangent::write(biTangentsPlug, vertex3, biTangent3);
    }
    const hkUint8 selectionCountLow = hkUint8(m_selectionVertexToInvolvedVertex.getSize());
    const int remaining = hkUint8(selectionCountLow % 4);
    for (hkUint8 j = 0; j < remaining; ++j, ++i) {
        const hkLong start = i;
        hkUint16 vertex = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        const hkVector4f normal = Normal::read(normalsPlug, vertex);
        const hkUint16 reference = m_referenceVertices.begin()[start];
        hkVector4f edge, tangent;
        hkVector4f direction;
        edge.setSub(Position::read(positionsPlug, reference), Position::read(positionsPlug, vertex));
        projectOntoPlane(edge, normal);
        hkVector4f normalYZX;
        normalYZX.setPermutation<hkVectorPermutation::YZXW>(normal);
        direction = edge;
        direction.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        tangent.setPermutation<hkVectorPermutation::YZXW>(direction);
        tangent.mul(normal);
        tangent.subMul(normalYZX, direction);
        tangent.setPermutation<hkVectorPermutation::YZXW>(tangent);
        rotateTangent(tangent, direction, start);
        Tangent::write(tangentsPlug, vertex, tangent);
        hkVector4f biTangent;
        biTangent.setPermutation<hkVectorPermutation::YZXW>(tangent);
        biTangent.mul(normal);
        biTangent.subMul(normalYZX, tangent);
        biTangent.setPermutation<hkVectorPermutation::YZXW>(biTangent);
        biTangent.mul(hkSimdFloat32::convert(_mm_set1_ps(m_biTangentFlip.begin()[start])));
        BiTangent::write(biTangentsPlug, vertex, biTangent);
    }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
template void
hclUpdateSomeVertexFramesOperator::_execute_TB<FloatVertexFrameUpdateInput, FloatVertexFrameUpdateInput,
                                              FloatVertexFrameUpdateOutput, FloatVertexFrameUpdateOutput>(hclBuffer &) const;
}   // namespace f4m_141e33b90
