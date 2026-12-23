// src/f4staging/f4blk_1419e0000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419ef4b0
namespace f4m_1419ef4b0 {
namespace hkgpIndexedMeshDefinitions
{
struct Edge;
struct Vertex;
struct Triangle;
}

extern hkgpIndexedMeshDefinitions::Edge DAT_145b07e90;
extern unsigned int DAT_145b07ea0;

namespace hkgpTopology
{
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
struct Edge
{
    __forceinline TRIANGLE* triangle() const { return m_triangle; }
    __forceinline int index() const { return static_cast<int>(m_index); }
    __forceinline VERTEX_MEMBER start() const { return m_triangle->vertex(index()); }
    __forceinline VERTEX_MEMBER end() const { return m_triangle->vertex((9 >> (m_index * 2)) & 3); }

    TRIANGLE* m_triangle;
    unsigned int m_index;
};
}

namespace hkgpIndexedMeshDefinitions
{
struct Vertex
{
    Vertex* m_next;
    Vertex* m_prev;
    hkUlong m_index;
    int m_lidx;
    int m_numRefs;
};

struct Triangle
{
    __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
    __forceinline hkUlong link(int i) const { return m_links[i]; }

    Triangle* m_next;
    Triangle* m_prev;
    Vertex* m_vertices[3];
    hkUlong m_links[3];
    hkUlong m_index;
    int m_set;
    int m_material;
    int m_flags;
    int m_lidx;
};

struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
{
    // Q14: hkgpTopology::Edge::null() uses a shared function-local static (0x145b07e90) and guard (0x145b07ea0)
    // not bound in the shared symbol map, so it is expressed via DAT_ placeholders here.
    static __forceinline Edge null()
    {
        if (!(DAT_145b07ea0 & 1))
        {
            DAT_145b07e90.m_index = 0;
            DAT_145b07ea0 |= 1;
            DAT_145b07e90.m_triangle = 0;
        }
        return DAT_145b07e90;
    }
};
}

namespace hkgpIndexedMesh
{
struct IVertexRemoval
{
    virtual ~IVertexRemoval() {}
    virtual void removeVertex(hkgpIndexedMeshDefinitions::Vertex* vertex) = 0;
};

struct ITriangleRemoval : public IVertexRemoval
{
    virtual void removeTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle) = 0;
};

struct IEdgeCollapse : public ITriangleRemoval
{
    virtual bool validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& triangles, const hkgpIndexedMeshDefinitions::Vertex* from, const hkgpIndexedMeshDefinitions::Vertex* to) = 0;
    virtual void bind(hkgpIndexedMeshDefinitions::Edge e0, hkgpIndexedMeshDefinitions::Edge e1) = 0;
};
}

class hkgpCgoInternal
{
public:
    struct HTriangle;

    struct VertexInfo
    {
        hkArray<int> m_planes;
        hkArray<HTriangle> m_ring;
        hkArray<int> m_cluster;
        float m_error;
        bool m_isFixed;
        bool m_isNaked;
        int m_material;
    };

    struct EdgeInfo
    {
        hkgpIndexedMeshDefinitions::Edge m_edge;
        hkVector4f m_vertex;
        float m_error;
        int m_action;
        int m_nodeIndex;
        int m_invalidIndex;
    };

    struct TriangleInfo
    {
        hkVector4f m_plane;
        EdgeInfo* m_edges[3];
        int m_planes[3];
        int m_cid;
        bool m_removed;
    };

    struct ICollapse : public hkgpIndexedMesh::IEdgeCollapse
    {
        void removeVertex(hkgpIndexedMeshDefinitions::Vertex* vertex);
        void removeTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle);
        bool validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& triangles, const hkgpIndexedMeshDefinitions::Vertex* from, const hkgpIndexedMeshDefinitions::Vertex* to);
        void bind(hkgpIndexedMeshDefinitions::Edge e0, hkgpIndexedMeshDefinitions::Edge e1);

        hkgpCgoInternal* m_instance;
        VertexInfo* m_vertex;
    };

    int m_configSemantic;
    int m_configCombinator;
    float m_configMaxDistance;
    float m_configMaxShrink;
    float m_configMaxAngle;
    float m_configMinEdgeRatio;
    float m_configMaxAngleDrift;
    float m_configWeldDistance;
    float m_configUpdateThreshold;
    float m_configDegenerateTolerance;
    int m_configMaxVertices;
    hkUint8 m_configInverseOrientation;
    hkUint8 m_configProportionalShrinking;
    hkUint8 m_configMultiPass;
    hkUint8 m_configMultiThreaded;
    hkUint8 m_configProtectNakedBoundaries;
    hkUint8 m_configProtectMaterialBoundaries;
    hkUint8 m_configDecimateComponents;
    hkUint8 m_configPad33;
    int m_configPad34;
    void* m_configTracker;
    int m_configSolverAccuracy;
    float m_configMinDistance;
    float m_configMinConvergence;
    hkUint8 m_configProject;
    hkUint8 m_configBuildClusters;
    hkUint8 m_configUseAccumulatedError;
    hkUint8 m_configUseLegacySolver;
    void* m_cstMetric;
    void* m_geometry;
    void* m_meshVtable;
    hkUint32 m_meshMemSizeAndRefCount;
    void* m_meshVertexPools;
    void* m_meshFirstVertex;
    int m_meshNumVertices;
    void* m_meshTrianglePools;
    void* m_meshFirstTriangle;
    int m_meshNumTriangles;
    void* m_meshVertexMapElem;
    int m_meshVertexMapNumElems;
    int m_meshVertexMapHashMod;
    hkArray<int> m_meshEdgeMap;
    int m_meshEdgeMapPad;
    hkArray<int> m_meshInvalidTriangles;
    int m_meshNakedEdges;
    hkArray<int> m_meshSets;
    hkArray<VertexInfo> m_vertices;
    hkArray<TriangleInfo> m_triangles;
    hkArray<EdgeInfo> m_edgesStorage;

    EdgeInfo* getEdgeInfo(hkgpIndexedMeshDefinitions::Edge e) const;
    void setEdgeInfo(hkgpIndexedMeshDefinitions::Edge e, EdgeInfo* apInfo);
    void removeEdgeInfoFromInvalidQueue(EdgeInfo* apInfo);
};

// src: PC_PDB_2019 0x1419ef4b0
void hkgpCgoInternal::ICollapse::bind(hkgpIndexedMeshDefinitions::Edge e0, hkgpIndexedMeshDefinitions::Edge e1)
{
    TriangleInfo& triInfo0 = m_instance->m_triangles[static_cast<int>(e0.triangle()->m_index)];
    TriangleInfo& triInfo1 = m_instance->m_triangles[static_cast<int>(e1.triangle()->m_index)];

    if (triInfo0.m_planes[e0.index()] >= 0 ||
        triInfo1.m_planes[e1.index()] >= 0)
    {
        triInfo0.m_planes[e0.index()] = -1;
        triInfo1.m_planes[e1.index()] = -1;

        m_instance->m_vertices[static_cast<int>(e0.start()->m_index)].m_planes.clear();
        m_instance->m_vertices[static_cast<int>(e0.end()->m_index)].m_planes.clear();
    }

    EdgeInfo* pInfo0 = m_instance->getEdgeInfo(e0);
    EdgeInfo* pInfo1 = m_instance->getEdgeInfo(e1);

    if (pInfo0)
    {
        if (pInfo1)
        {
            m_instance->removeEdgeInfoFromInvalidQueue(pInfo1);
            pInfo1->m_edge = hkgpIndexedMeshDefinitions::Edge::null();
        }
    }
    else if (pInfo1)
    {
        pInfo0 = pInfo1;
        e0 = e1;
    }

    m_instance->setEdgeInfo(e0, pInfo0);
}

// Q14: hkgpCgoInternal::getEdgeInfo is defined in the same translation unit (hkgpCgoInternals.cpp, /Ox /Ob1),
// enabling intra-TU read-only side-effect analysis across getEdgeInfo without inlining it; that produces the
// r13/rbp register assignment and rcx/rdx scheduling in ICollapse::bind.
// @f4-second-body 0x1419f3af0
hkgpCgoInternal::EdgeInfo* hkgpCgoInternal::getEdgeInfo(hkgpIndexedMeshDefinitions::Edge edge) const
{
    const hkgpIndexedMeshDefinitions::Triangle* tri = edge.triangle();
    int idx = edge.index();
    EdgeInfo* info = m_triangles[static_cast<int>(tri->m_index)].m_edges[idx];
    if (!info)
    {
        const hkgpIndexedMeshDefinitions::Triangle* linkedTri = reinterpret_cast<const hkgpIndexedMeshDefinitions::Triangle*>(tri->link(idx) & ~static_cast<hkUlong>(3));
        if (linkedTri)
        {
            info = m_triangles[static_cast<int>(linkedTri->m_index)].m_edges[static_cast<hkUint32>(tri->link(idx)) & 3U];
        }
    }
    return info;
}
}   // namespace f4m_1419ef4b0

// @f4 0x1419ef660
namespace f4m_1419ef660 {
namespace hkgpIndexedMeshDefinitions
{
struct Edge;
struct Vertex;
struct Triangle;
}

namespace hkgpTopology
{
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
struct Edge
{
    Edge(TRIANGLE* t, int i) : m_triangle(t), m_index(i) {}

    __forceinline TRIANGLE* triangle() const { return m_triangle; }
    __forceinline int index() const { return m_index; }

    TRIANGLE* m_triangle;
    int m_index;
};
}

namespace hkgpIndexedMeshDefinitions
{
struct Triangle
{
    __forceinline hkUlong link(int i) const { return m_links[i]; }

    Triangle* m_prev;
    Triangle* m_next;
    Vertex* m_vertices[3];
    hkUlong m_links[3];
    int m_id;
};

struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
{
    typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;
    Edge(Triangle* t, int i) : tBase(t, i) {}
};
}

namespace hkgpIndexedMesh
{
struct IVertexRemoval
{
    virtual ~IVertexRemoval() {}
    virtual void removeVertex(hkgpIndexedMeshDefinitions::Vertex* vertex) = 0;
};

struct ITriangleRemoval : public IVertexRemoval
{
    virtual void removeTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle) = 0;
};

struct IEdgeCollapse : public ITriangleRemoval
{
    virtual bool validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& triangles, const hkgpIndexedMeshDefinitions::Vertex* from, const hkgpIndexedMeshDefinitions::Vertex* to) = 0;
    virtual void bind(hkgpIndexedMeshDefinitions::Edge e0, hkgpIndexedMeshDefinitions::Edge e1) = 0;
};
}

class hkgpCgoInternal
{
public:
    struct EdgeInfo;
    struct VertexInfo;

    struct TriangleInfo
    {
        hkVector4f m_plane;
        EdgeInfo* m_edges[3];
        int m_setIds[3];
        int m_unk34;
        bool m_removed;
        int m_unk3C;
    };

    EdgeInfo* getEdgeInfo(hkgpIndexedMeshDefinitions::Edge edge) const;
    void invalidateEdgeInfo(EdgeInfo* info);

    struct ICollapse : public hkgpIndexedMesh::IEdgeCollapse
    {
        void removeVertex(hkgpIndexedMeshDefinitions::Vertex* vertex);
        void removeTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle);
        bool validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& triangles, const hkgpIndexedMeshDefinitions::Vertex* from, const hkgpIndexedMeshDefinitions::Vertex* to);
        void bind(hkgpIndexedMeshDefinitions::Edge e0, hkgpIndexedMeshDefinitions::Edge e1);

        hkgpCgoInternal* m_instance;
        VertexInfo* m_vertex;
    };

    void* m_unk00;
    float m_unk08;
    int m_unk0C;
    float m_unk10;
    int m_unk14;
    float m_unk18;
    int m_unk1C;
    int m_unk20;
    float m_unk24;
    int m_unk28;
    hkUint32 m_unk2C;
    hkUint16 m_unk30;
    hkUint8 m_unk32;
    void* m_unk38;
    int m_unk40;
    float m_unk44;
    float m_unk48;
    hkUint8 m_unk4C;
    hkUint8 m_recordHistory;
    hkUint16 m_unk4E;
    void* m_unk50;
    void* m_geometry;
    void* m_meshVtable;
    hkUint32 m_meshMemSizeAndRefCount;
    void* m_meshVertexPools;
    void* m_meshFirstVertex;
    int m_meshNumVertices;
    void* m_meshTrianglePools;
    void* m_meshFirstTriangle;
    int m_meshNumTriangles;
    void* m_meshVertexMapElem;
    int m_meshVertexMapNumElems;
    int m_meshVertexMapHashMod;
    hkArray<int> m_meshUnk50;
    int m_meshUnk60;
    hkArray<int> m_meshUnk68;
    int m_meshUnk78;
    hkArray<int> m_meshUnk80;
    hkArray<VertexInfo> m_vertexInfos;
    hkArray<TriangleInfo> m_triangleInfos;
};

// src: PC_PDB_2019 0x1419ef660
bool hkgpCgoInternal::ICollapse::validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& triangles, const hkgpIndexedMeshDefinitions::Vertex* from, const hkgpIndexedMeshDefinitions::Vertex* to)
{
    for (int i = 0; i < triangles.getSize(); ++i)
    {
        m_instance->invalidateEdgeInfo(m_instance->getEdgeInfo(hkgpIndexedMeshDefinitions::Edge(triangles[i], 0)));
        m_instance->invalidateEdgeInfo(m_instance->getEdgeInfo(hkgpIndexedMeshDefinitions::Edge(triangles[i], 1)));
        m_instance->invalidateEdgeInfo(m_instance->getEdgeInfo(hkgpIndexedMeshDefinitions::Edge(triangles[i], 2)));
    }
    return true;
}

// Q14: hkgpCgoInternal::getEdgeInfo is defined in the same translation unit (hkgpCgoInternals.cpp, /Ox /Ob1),
// allowing intra-TU read-only side-effect analysis across getEdgeInfo without inlining it; that produces the
// shrink-wrapped rbx save and rbp/rdi/r14/r15 register assignment in validTriangleSet.
// @f4-second-body 0x1419f3af0
hkgpCgoInternal::EdgeInfo* hkgpCgoInternal::getEdgeInfo(hkgpIndexedMeshDefinitions::Edge edge) const
{
    const hkgpIndexedMeshDefinitions::Triangle* tri = edge.triangle();
    int idx = edge.index();
    EdgeInfo* info = m_triangleInfos[tri->m_id].m_edges[idx];
    if (!info)
    {
        const hkgpIndexedMeshDefinitions::Triangle* linkedTri = reinterpret_cast<const hkgpIndexedMeshDefinitions::Triangle*>(tri->link(idx) & ~static_cast<hkUlong>(3));
        if (linkedTri)
        {
            info = m_triangleInfos[linkedTri->m_id].m_edges[static_cast<hkUint32>(tri->link(idx)) & 3U];
        }
    }
    return info;
}
}   // namespace f4m_1419ef660

// @f4 0x1419ef790
namespace f4m_1419ef790 {
class hkgpTopology {
public:
  template <class EdgeType, class VertexType, class TriangleType,
            class VertexRef>
  struct Edge {
    TriangleType *m_triangle;
    unsigned m_index;
    Edge(TriangleType *triangle, unsigned index)
        : m_triangle(triangle), m_index(index) {}
    hkUlong uid() const { return hkUlong(m_triangle) + m_index; }
    EdgeType link() const {
      hkUlong id = m_triangle->m_links[int(m_index)];
      return EdgeType(id);
    }
    static const EdgeType &null() {
      extern EdgeType DAT_145b07e90;
      extern unsigned DAT_145b07ea0;
      if (!(DAT_145b07ea0 & 1)) {
        DAT_145b07ea0 |= 1;
        DAT_145b07e90.m_triangle = 0;
        DAT_145b07e90.m_index = 0;
      }
      return DAT_145b07e90;
    }
  };
};
namespace hkgpIndexedMeshDefinitions {
struct Vertex;
}
struct hkgpIndexedMeshDefinitions::Vertex {
  void *m_listLinks[2];
  hkUlong m_index;
  int m_lidx, m_numRefs;
};
namespace hkgpIndexedMeshDefinitions {
struct Triangle {
  void *m_listLinks[2];
  Vertex *m_vertices[3];
  hkUlong m_links[3];
  hkUlong m_index;
};
struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> {
  explicit Edge(hkUlong id) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *>(0, 0) {
    m_index = unsigned(id) & 3;
    m_triangle = reinterpret_cast<Triangle *>(id & ~hkUlong(3));
  }
  Edge(Triangle *triangle, unsigned index)
      : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *>(triangle, index) {}
};
} // namespace hkgpIndexedMeshDefinitions
using hkgpIndexedMeshDefinitions::Edge;
using hkgpIndexedMeshDefinitions::Triangle;
class hkgpCgoInternal {
public:
  struct HTriangle {
    Triangle *m_triangle;
    HTriangle(Triangle *triangle) : m_triangle(triangle) {}
    bool operator==(const HTriangle &t) const {
      return m_triangle == t.m_triangle;
    }
  };
  struct VertexInfo {
    hkArray<int> m_planes;
    hkArray<HTriangle> m_ring;
    hkArray<int> m_cluster;
    float m_error;
    bool m_isFixed, m_isNaked;
    int m_material;
  };
  struct EdgeInfo;
  struct TriangleInfo {
    hkVector4f m_plane;
    EdgeInfo *m_edges[3];
    int m_planes[3], m_cid;
    bool m_removed;
  };
  struct EdgeInfo {
    Edge m_edge;
  };
  char m_configAndTopology[240];
  hkArray<VertexInfo> m_vertices;
  hkArray<TriangleInfo> m_triangles;
  void invalidateEdgeInfo(EdgeInfo *);
  void setEdgeInfo(Edge, EdgeInfo *);
  void removeEdgeInfoFromInvalidQueue(EdgeInfo *);
  class ICollapse {
    hkgpCgoInternal *m_instance;
    VertexInfo *m_vertex;

  public:
    virtual void removeTriangle(Triangle *);
  };
};
// The edge lookup receives the optimizer as its first argument and the edge by value.
// @f4-second-body 0x1419f3af0
hkgpCgoInternal::EdgeInfo* FUN_1419f3af0(const hkgpCgoInternal* self, Edge edge) {
    hkgpCgoInternal::EdgeInfo* info =
        self->m_triangles[int(edge.m_triangle->m_index)].m_edges[int(edge.m_index)];
    if (!info && edge.link().m_triangle) {
        info = self->m_triangles[int(edge.link().m_triangle->m_index)].m_edges[int(edge.link().m_index)];
    }
    return info;
}

// src: PC_PDB_2019 0x1419ef790
void hkgpCgoInternal::ICollapse::removeTriangle(Triangle *triangle) {
  if (m_vertex) {
    int index = int(triangle->m_index);
    m_vertex->m_cluster.pushBack(index);
  }
  m_instance->m_triangles[int(triangle->m_index)].m_removed = true;
  for (int e = 0; e < 3; ++e) {
    Edge edge(triangle, e);
    EdgeInfo *info = FUN_1419f3af0(m_instance, edge);
    m_instance->invalidateEdgeInfo(info);
    if (info->m_edge.uid() == edge.uid()) {
      if (edge.link().m_triangle)
        m_instance->setEdgeInfo(edge.link(), info);
      else {
        m_instance->setEdgeInfo(edge, 0);
        m_instance->removeEdgeInfoFromInvalidQueue(info);
        info->m_edge = Edge::null();
      }
    }
    VertexInfo &vertex = m_instance->m_vertices[int(triangle->m_vertices[e]->m_index)];
    int index = vertex.m_ring.indexOf(HTriangle(triangle));
    if (index != -1)
      vertex.m_ring.removeAtAndCopy(index);
  }
}
}   // namespace f4m_1419ef790
