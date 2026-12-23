// src/f4staging/f4blk_141940000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14194b100
namespace f4m_14194b100 {
class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        BuildConfig();

        hkUint16 m_flags;
        hkReal m_minCosAngle;
        bool m_allowLowerDimensions;
        bool m_buildIndices;
        bool m_buildMassProperties;
        bool m_useOriginalPositions;
        bool m_sortInputs;
        bool m_simplify;
        bool m_keepCollinearPoints;
    };

    hkgpConvexHull();
    virtual ~hkgpConvexHull();
    int build(const hkVector4f* positions, int count, const BuildConfig& config);
    int getDimensions() const;

private:
    struct UserObject;

    class hkgpConvexHullImpl* m_impl;
    void* m_userData;
    UserObject* m_userObject;

public:
    void* operator new(hk_size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }

    void operator delete(void* memory, hk_size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};

class hkgpMesh : public hkReferencedObject
{
public:
    void invalidateConvexHull();
    int fetchPositions(hkArray<hkVector4f>& positions) const;
    bool rebuildConvexHull();

private:
    struct Vertex;
    struct Triangle;

    template <class Element>
    struct List
    {
        Element* m_first;
        Element* m_last;
        int m_size;
    };

    List<Vertex> m_vertices;
    List<Triangle> m_triangles;
    void* m_material;
    void* m_tree;
    hkArray<void*> m_auxiliaryData[3];
    hkgpConvexHull* m_convexHull;
};

// src: PC_PDB_2019 0x14194b100
bool hkgpMesh::rebuildConvexHull()
{
    invalidateConvexHull();
    if (m_vertices.m_size > 3) {
        hkgpConvexHull::BuildConfig config;
        config.m_buildIndices = true;
        config.m_buildMassProperties = true;
        m_convexHull = new hkgpConvexHull;

        hkArray<hkVector4f> positions;
        fetchPositions(positions);
        m_convexHull->build(positions.begin(), positions.getSize(), config);
        if (m_convexHull->getDimensions() != 3) {
            delete m_convexHull;
            m_convexHull = 0;
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14194b100

// @f4 0x14194b7a0
namespace f4m_14194b7a0 {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkgpMesh
{
public:
    struct Vertex
    {
        Vertex* m_next;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        hkVector4f m_position;
    };

    struct Triangle
    {
        Triangle* m_next;
        uint64_t unk08;
        Vertex* m_vertices[3];
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        int m_material;
    };

    void appendToGeometry(hkGeometry& geom, bool flipOrientation) const; // src: PC_PDB_2019 0x14194b7a0

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Vertex* m_vertices;
    int m_numVertices;
    uint32_t unk24;
    uint64_t unk28;
    Triangle* m_triangles;
    int m_numTriangles;
};

// src: PC_PDB_2019 0x14194b7a0
void hkgpMesh::appendToGeometry(hkGeometry& geom, bool flipOrientation) const
{
    if (m_numTriangles > 0)
    {
        const int baseVertexIndex = geom.m_vertices.getSize();
        hkVector4f* vertices = geom.m_vertices.expandBy(m_numVertices);
        hkGeometry::Triangle* triangles = geom.m_triangles.expandBy(m_numTriangles);
        hkPointerMap<const Vertex*, int> indices;
        indices.reserve(m_numVertices + 1);
        for (const Vertex* v = m_vertices; v; v = v->m_next)
        {
            indices.insert(v, indices.getSize() + baseVertexIndex);
            *vertices++ = v->m_position;
        }
        for (const Triangle* t = m_triangles; t; t = t->m_next)
        {
            triangles->m_a = indices.getWithDefault(t->m_vertices[0], -1);
            triangles->m_b = indices.getWithDefault(t->m_vertices[1], -1);
            triangles->m_c = indices.getWithDefault(t->m_vertices[2], -1);
            triangles->m_material = t->m_material;
            if (flipOrientation)
            {
                int tmp = triangles->m_b;
                triangles->m_b = triangles->m_c;
                triangles->m_c = tmp;
            }
            ++triangles;
        }
    }
}
}   // namespace f4m_14194b7a0
