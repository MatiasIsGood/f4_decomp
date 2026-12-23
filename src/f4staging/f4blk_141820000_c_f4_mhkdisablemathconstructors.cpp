// src/f4staging/f4blk_141820000_c_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14182c9e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14182c9e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450


class hkFourTransposedPointsf;
class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_points[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  mutable hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  void rebuildDomainParameters(const hkVector4f *points, int numPoints);
};

extern const char DAT_142dcb200[], DAT_142dcb2e0[];
extern const hkVector4f DAT_142dcb4a0;

// src: PC_PDB_2019 0x14182c9e0
void hkgpConvexHullImpl::rebuildDomainParameters(const hkVector4f *points, int numPoints) {
    if (!numPoints)
        return;
    hkVector4f minimum = points[0], maximum = minimum;
    for (int i = 1; i < numPoints; ++i) {
        minimum.setMin(minimum, points[i]);
        maximum.setMax(maximum, points[i]);
    }
    const hkVector4f &limit = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f negativeLimit;
    negativeLimit.setNeg<4>(limit);
    if ((minimum.less(negativeLimit).getMask() | maximum.greater(limit).getMask()) & 7) {
        char text[512];
        hkErrStream stream(text, sizeof(text));
        stream << DAT_142dcb2e0;
        if (hkError::messageError(0x405a2174, text, DAT_142dcb200, 572))
            __debugbreak();
    }
    hkVector4f halfExtent;
    halfExtent.setSub(maximum, minimum);
    halfExtent.setMax(halfExtent, DAT_142dcb4a0);
    halfExtent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f origin, scale;
    origin.setAdd(minimum, halfExtent);
    scale.setReciprocal3(halfExtent);
    m_origin = origin;
    m_scale = scale;
    m_origin.zeroComponent<3>();
    m_scale.zeroComponent<3>();
    m_scale.mul(hkSimdFloat32::fromFloat(8191.0f));
    m_scaleInv.setReciprocal3(m_scale);
}
}   // namespace f4m_14182c9e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14182cbc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14182cbc0 {
// permuter: matched under flags: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x14182cbc0, hkgpConvexHullImpl::refitDomainFromSources;
// locals points, v, tv; unit hkgpConvexHull.obj). VertexIterator: Havok 2013.2
// Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h:156-168.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* m_next;        // 0x0
        Vertex* m_prev;        // 0x8
        hkVector4f m_source;   // 0x10
        uint32_t m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
        Vertex* next() const { return m_next; }
    };
    // src: Havok 2013.2 hkgpAbstractMesh.h:156-168
    struct VertexIterator
    {
        VertexIterator(Vertex* first) : m_vertex(first) {}
        VertexIterator& operator++() { if (m_vertex) m_vertex = m_vertex->next(); return *this; }
        Vertex* operator()() const { return m_vertex; }
        operator const VertexIterator*() const { return m_vertex ? this : 0; }
        Vertex* m_vertex;
    };

    char m_pad0[0x30];
    Vertex* m_firstVertex;   // 0x30 m_mesh.m_vertices.m_used
    int m_numVertices;       // 0x38 m_mesh.m_vertices.m_numUsed
    uint8_t m_pad1[0x110 - 0x3c];
    hkVector4f m_origin;     // 0x110
    hkVector4f m_scale;      // 0x120
    int8_t m_pad2[0x1f0 - 0x130];

    VertexIterator getVertexIterator() const { return VertexIterator(m_firstVertex); }
    Vertex transform(const hkVector4f& x) const;
    void rebuildDomainParameters(const hkVector4f* points, const int numPoints);
    void refitDomainFromSources();
};

inline hkgpConvexHullImpl::Vertex hkgpConvexHullImpl::transform(const hkVector4f& x) const
{
    Vertex v;
    hkVector4f minV; minV.setAll(-8192.0f);
    hkVector4f d;
    d.setSub(x, m_origin);
    hkVector4f maxV; maxV.setAll(8191.0f);
    d.mul(m_scale);
    hkVector4f p;
    p.setClamped(d, minV, maxV);
    hkVector4f lo; lo.setSub(p, hkVector4f::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f hi; hi.setAdd(p, hkVector4f::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f r; r.setSelect(p.lessZero(), lo, hi);
    hkIntVector i;
    i.setConvertF32toS32(r);
    i.store<3>((hkUint32*)v.m_x);
    return v;
}

void hkgpConvexHullImpl::refitDomainFromSources()
{
    hkArray<hkVector4f> points;
    hkVector4f* p = points.expandBy(m_numVertices);
    for (Vertex* v = m_firstVertex; v; v = v->next())
    {
        *p++ = v->m_source;
    }
    rebuildDomainParameters(points.begin(), points.getSize());
    for (VertexIterator v = getVertexIterator(); v; ++v)
    {
        const Vertex tv = transform(v()->m_source);
        v()->m_x[0] = tv.m_x[0];
        v()->m_x[1u] = tv.m_x[1];
        v()->m_x[2u] = tv.m_x[2];
    }
}
}   // namespace f4m_14182cbc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
