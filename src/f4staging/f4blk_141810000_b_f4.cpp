// src/f4staging/f4blk_141810000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14181b350
namespace f4m_14181b350 {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4> m_vertices;
    hkArray<Triangle> m_triangles;
};

struct hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    enum Inputs
    {
        SOURCE,
        INTERNAL
    };

    struct HullVertex
    {
        HullVertex* m_next;
        HullVertex* m_previous;
        hkVector4 m_source;
        int m_position[3];
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_previous;
        HullVertex* m_vertices[3];
    };

    void generateGeometry(Inputs inputs, hkGeometry& geometry, int material, bool planarTwoSided) const;

private:
    __forceinline hkVector4 getPosition(const HullVertex* vertex) const;

    hkgpConvexHullImpl* m_impl;
};

struct hkgpConvexHullImpl
{
    char m_beforeVertices[0x30];
    hkgpConvexHull::HullVertex* m_firstVertex;
    int m_numVertices;
    char m_beforeTriangles[0x0c];
    hkgpConvexHull::Triangle* m_firstTriangle;
    int m_numTriangles;
    char m_beforeDomain[0xbc];
    hkVector4 m_domainOrigin;
    hkVector4 m_domainScale;
    hkVector4 m_inverseDomainScale;
    char m_beforeDimension[0xa0];
    int m_dimension;
};

__forceinline hkVector4 hkgpConvexHull::getPosition(const HullVertex* vertex) const
{
    hkIntVector quantized;
    quantized.set(vertex->m_position[0], vertex->m_position[1], vertex->m_position[2], 0);
    hkVector4 position;
    quantized.convertS32ToF32(position);
    position.zeroComponent<3>();
    position.setAddMul(m_impl->m_domainOrigin, position, m_impl->m_inverseDomainScale);
    return position;
}

// src: PC_PDB_2019 0x14181b350
void hkgpConvexHull::generateGeometry(Inputs inputs, hkGeometry& geometry, int material, bool planarTwoSided) const
{
    const bool useSource = inputs == SOURCE;
    switch (m_impl->m_dimension) {
    case 3: {
        const int firstVertex = geometry.m_vertices.getSize();
        hkPointerMap<const HullVertex*, int> vertexIndices;
        hkVector4* positions = geometry.m_vertices.expandBy(m_impl->m_numVertices);
        hkGeometry::Triangle* triangles = geometry.m_triangles.expandBy(m_impl->m_numTriangles);
        vertexIndices.reserve(m_impl->m_numVertices);

        for (const HullVertex* vertex = m_impl->m_firstVertex; vertex; vertex = vertex->m_next) {
            vertexIndices.insert(vertex, firstVertex + vertexIndices.getSize());
            if (useSource) {
                *positions++ = vertex->m_source;
            } else {
                *positions++ = getPosition(vertex);
            }
        }

        for (const Triangle* face = m_impl->m_firstTriangle; face; face = face->m_next) {
            triangles->m_a = vertexIndices.getWithDefault(face->m_vertices[0], -1);
            triangles->m_b = vertexIndices.getWithDefault(face->m_vertices[1], -1);
            triangles->m_c = vertexIndices.getWithDefault(face->m_vertices[2], -1);
            triangles->m_material = material;
            ++triangles;
        }
        break;
    }
    case 2: {
        const int firstVertex = geometry.m_vertices.getSize();
        hkArray<int> vertexIndices;
        const int sides = planarTwoSided ? 2 : 1;
        hkVector4* positions = geometry.m_vertices.expandBy(m_impl->m_numVertices);
        hkGeometry::Triangle* triangles = geometry.m_triangles.expandBy((m_impl->m_numVertices - 2) * sides);
        vertexIndices.reserve(m_impl->m_numVertices);

        for (const HullVertex* vertex = m_impl->m_firstVertex; vertex; vertex = vertex->m_next) {
            vertexIndices.pushBackUnchecked(firstVertex + vertexIndices.getSize());
            if (useSource) {
                *positions++ = vertex->m_source;
            } else {
                *positions++ = getPosition(vertex);
            }
        }

        const int triangleCount = vertexIndices.getSize() - 1;
        for (int i = 1; i < triangleCount; ++i) {
            triangles->m_a = vertexIndices[0];
            triangles->m_b = vertexIndices[i];
            triangles->m_c = vertexIndices[i + 1];
            triangles->m_material = material;
            ++triangles;

            if (planarTwoSided) {
                triangles->m_a = vertexIndices[0];
                triangles->m_b = vertexIndices[i + 1];
                triangles->m_c = vertexIndices[i];
                triangles->m_material = material;
                ++triangles;
            }
        }
        break;
    }
    }
}
}   // namespace f4m_14181b350
