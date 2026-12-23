// src/f4staging/f4blk_141800000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141808dc0
namespace f4m_141808dc0 {
struct hkGeometryTriangle {
    int m_a;
    int m_b;
    int m_c;
    int m_material;
};

struct hkGeometryData : public hkReferencedObject {
    hkArray<hkVector4f> m_vertices;
    hkArray<hkGeometryTriangle> m_triangles;
};

void splitSharedVertices(hkGeometryData* geom) {
    hkArray<hkVector4f> newVerts;
    newVerts.reserve(geom->m_triangles.getSize() * 3);
    for (int i = 0; i < geom->m_triangles.getSize(); ++i) {
        hkGeometryTriangle& tri = geom->m_triangles[i];
        int base = newVerts.getSize();
        hkVector4f* v = newVerts.expandBy(3);
        v[0] = geom->m_vertices[tri.m_a];
        tri.m_a = base;
        v[1] = geom->m_vertices[tri.m_b];
        tri.m_b = base + 1;
        v[2] = geom->m_vertices[tri.m_c];
        tri.m_c = base + 2;
    }
    geom->m_vertices.clearAndDeallocate();
    geom->m_vertices.append(newVerts);
}
}   // namespace f4m_141808dc0
