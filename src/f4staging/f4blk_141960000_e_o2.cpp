// src/f4staging/f4blk_141960000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14196e740
namespace f4m_14196e740 {
struct Object;

struct Object
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};

void FUN_14195c9f0(void*);

void FUN_14196e740(Object* apArg1)
{
    FUN_14195c9f0(&apArg1->m460);
}
}   // namespace f4m_14196e740

// @f4 0x14196e830
namespace f4m_14196e830 {
namespace hkgpMeshBase {
struct Edge;
struct Vertex;
struct Triangle;
}

static inline bool floatLess(float a, float b)
{
    return _mm_comilt_ss(_mm_set_ss(a), _mm_set_ss(b)) != 0;
}

static inline bool floatGreater(float a, float b)
{
    return _mm_comigt_ss(_mm_set_ss(a), _mm_set_ss(b)) != 0;
}

namespace meshData {

struct MeshVertex
{
    void* m_next;
    void* m_prev;
    char m_source[16];
    float m_position[4];

    float positionAt(int component) const { return m_position[component]; }

    int compare(const MeshVertex& other) const
    {
        for (int component = 0; component < 3; ++component)
        {
            if (m_position[component] < other.m_position[component])
                return -1;
            if (m_position[component] > other.m_position[component])
                return 1;
        }
        return 0;
    }
};

struct MeshTriangle
{
    void* m_next;
    void* m_prev;
    MeshVertex* m_vertices[3];
    unsigned __int64 m_links[3];
};

struct MeshEdge
{
    MeshTriangle* m_triangle;
    int m_index;

    MeshEdge(MeshTriangle* t, int i) : m_triangle(t), m_index(i) {}

    bool isValid() const { return m_triangle != 0; }
};

}

template <class T>
struct MeshList
{
    void* m_allocator;
    T* m_used;
    int m_numUsed;
    unsigned int m_uid;
};

template <class E, class V, class T, class A>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    struct EdgeIterator
    {
        meshData::MeshEdge m_edge;

        EdgeIterator(meshData::MeshEdge first) : m_edge(first)
        {
            if (!m_edge.isValid())
                return;
            meshData::MeshTriangle* triangle = m_edge.m_triangle;
            meshData::MeshVertex* endVertex = triangle->m_vertices[(0x09 >> (m_edge.m_index << 1)) & 3];
            meshData::MeshVertex* startVertex = triangle->m_vertices[m_edge.m_index];
            const char* endPosition = reinterpret_cast<const char*>(endVertex->m_position);
            __int64 vertexDelta = reinterpret_cast<const char*>(startVertex) - reinterpret_cast<const char*>(endVertex);
            int component = 0;
            while (component < 3)
            {
                float startValue = *reinterpret_cast<const float*>(endPosition + vertexDelta);
                float endValue = *reinterpret_cast<const float*>(endPosition);
                if (floatLess(startValue, endValue))
                    return;
                if (floatGreater(startValue, endValue))
                {
                    if ((triangle->m_links[m_edge.m_index] & ~(unsigned __int64)3) != 0)
                        next();
                    return;
                }
                endPosition += 4;
                ++component;
            }
        }

    private:
        void next();
    };

    EdgeIterator getEdgeIterator() const;

private:
    MeshList<meshData::MeshVertex> m_vertices;
    MeshList<meshData::MeshTriangle> m_triangles;
};

// src: PC_PDB_2019 0x14196e830
hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>::EdgeIterator
    hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>::getEdgeIterator() const
{
    return EdgeIterator(meshData::MeshEdge(m_triangles.m_used, 0));
}
}   // namespace f4m_14196e830

// @f4 0x14196e910
namespace f4m_14196e910 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkVector4f
{
    float xyz[3];
    uint8_t unknown00c[4];
};

namespace hkgpMeshInternals
{
    struct VertexPointer
    {
        const hkVector4f* vertex;
        void* data;

        unsigned int getHash() const;
    };
}

namespace hkgpMeshInternals
{
    unsigned int VertexPointer::getHash() const
    {
        float xyz[3];
        xyz[0] = vertex->xyz[0];
        xyz[1] = vertex->xyz[1];
        xyz[2] = vertex->xyz[2];
        unsigned int hash0 = *(const unsigned int*)&xyz[0] * 0x402e2f4b;
        unsigned int hash1 = *(const unsigned int*)&xyz[1] * 0x4037bad5;
        unsigned int hash2 = *(const unsigned int*)&xyz[2] * 0x728eebf3;
        return hash0 ^ hash1 ^ hash2;
    }
}

unsigned int FUN_14196e910(const hkgpMeshInternals::VertexPointer* object)
{
    return object->getHash();
}
}   // namespace f4m_14196e910

// @f4 0x14196e960
namespace f4m_14196e960 {
extern const char DAT_142dbc088[];
extern const char DAT_142de0f50[];

void FUN_1416de070(void* buffer, void* source, uint32_t size);
void FUN_14174d030(void* message, const char* text);
int FUN_1416de030(uint32_t id, void* buffer, const char* file, int line);
void FUN_1416de130(void* message);

int FUN_14196e960()
{
    uint8_t message[0x20];
    uint8_t buffer[0x200];

    FUN_1416de070(message, buffer, 0x200);
    FUN_14174d030(message, DAT_142dbc088);

    if (FUN_1416de030(0xcfa7dfcc, buffer, DAT_142de0f50, 0x10c))
        __debugbreak();

    FUN_1416de130(message);
    return 0;
}
}   // namespace f4m_14196e960

// @f4 0x14196ec00
namespace f4m_14196ec00 {
class hkgpMesh
{
public:
    class IConvexOverlap
    {
    public:
        class IConvexShape
        {
        public:
            virtual ~IConvexShape();
            virtual int getMaxIndex() const;
            virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const = 0;
        };
    };

    struct ExternShape : IConvexOverlap::IConvexShape
    {
        virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const;
        const hkVector4f* m_vertices;
        int m_numVertices;
    };
};

// src: PC_PDB_2019 0x14196ec00
void hkgpMesh::ExternShape::getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const
{
    int bestIndex = 0;
    hkSimdReal best = m_vertices[0].dot<3>(direction);
    for (int i = 1; i < m_numVertices; ++i)
    {
        hkSimdReal projection = m_vertices[i].dot<3>(direction);
        if (projection > best)
        {
            best = projection;
            bestIndex = i;
        }
    }
    out = m_vertices[bestIndex];
    out.setInt24W(bestIndex);
}
}   // namespace f4m_14196ec00

// @f4 0x14196ed50
namespace f4m_14196ed50 {
class hkcdVertex : public hkVector4f {
};

struct IConvexOverlapShape {
    virtual void VFunc0() const;
    virtual void VFunc1() const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertexOut) const;
};

struct IConvexOverlapImpl {
    struct ShapeInterface {
        virtual ~ShapeInterface();
        virtual void getSupportingVertices(
            void const* __restrict shapeA,
            hkVector4f const& directionA,
            void const* __restrict shapeB,
            hkTransformf const& aTb,
            hkcdVertex* __restrict vertexAinAOut,
            hkcdVertex* __restrict vertexBinBOut,
            hkVector4f* vertexBinAOut) const;
    };
};

static __forceinline void TransformVertexPos(hkVector4f* out, const hkTransformf& t, hkVector4fParameter b) {
    hkVector4f tb;
    tb.setMul(t.getColumn<1>(), b.getComponent<1>());
    tb.addMul(t.getColumn<0>(), b.getComponent<0>());
    tb.addMul(t.getColumn<2>(), b.getComponent<2>());
    out->setAdd(tb, t.getTranslation());
}

// src: PC_PDB_2019 0x14196ed50
void IConvexOverlapImpl::ShapeInterface::getSupportingVertices(
    void const* __restrict shapeA,
    hkVector4f const& directionA,
    void const* __restrict shapeB,
    hkTransformf const& aTb,
    hkcdVertex* __restrict vertexAinAOut,
    hkcdVertex* __restrict vertexBinBOut,
    hkVector4f* vertexBinAOut) const {
    hkVector4f directionB;
    directionB.setNeg<4>(directionA);
    directionB._setRotatedInverseDir(aTb.getRotation(), directionB);
    static_cast<const IConvexOverlapShape*>(shapeA)->getSupportingVertex(directionA, vertexAinAOut);
    static_cast<const IConvexOverlapShape*>(shapeB)->getSupportingVertex(directionB, vertexBinBOut);
    TransformVertexPos(vertexBinAOut, aTb, *vertexBinBOut);
}
}   // namespace f4m_14196ed50

// @f4 0x14196eff0
namespace f4m_14196eff0 {
int FUN_1416dc770(void* object, long long key);

struct Object_14196eff0 {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether FUN_1416dc770's value stays within the limit to *result and returns result. Name unknown.
bool* FUN_14196eff0(Object_14196eff0* object, bool* result, long long key)
{
    *result = FUN_1416dc770(object, key) <= object->limit;
    return result;
}
}   // namespace f4m_14196eff0
