// src/f4staging/f4blk_1419f0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419f3d20
namespace f4m_1419f3d20 {
struct CgoFace {
    char geometry[64];
    int m_index;
};
struct CgoVertex {
    hkArray<int> m_planes;
    hkArray<CgoFace*> m_ring;
    char topology[32];
};
struct CgoTriangle {
    hkVector4f m_plane;
    hkVector4f geometry[3];
};
extern void FUN_1419f4660(const hkArray<CgoFace*>&, const hkArray<CgoFace*>&, hkArray<CgoFace*>&);
extern void FUN_1419f46f0(const hkArray<int>&, const hkArray<int>&, hkArray<int>&);
class hkgpCgoInternal {
    char configAndTopology[240];
    hkArray<CgoVertex> m_vertices;
    hkArray<CgoTriangle> m_triangles;
public:
    void getPlanes(int v0, int v1, hkArray<hkVector4f>& planes) const;
};

// src: PC_PDB_2019 0x1419f3d20
void hkgpCgoInternal::getPlanes(int v0, int v1, hkArray<hkVector4f>& planes) const {
    hkArray<CgoFace*> ring;
    FUN_1419f4660(m_vertices[v0].m_ring, m_vertices[v1].m_ring, ring);
    hkArray<int> pidx;
    FUN_1419f46f0(m_vertices[v0].m_planes, m_vertices[v1].m_planes, pidx);
    planes.clear();
    planes.reserve(ring.getSize() + pidx.getSize());
    for (int i = 0; i < ring.getSize(); ++i)
        planes.pushBack(m_triangles[ring[i]->m_index].m_plane);
    for (int i = 0; i < pidx.getSize(); ++i)
        planes.pushBack(m_triangles[pidx[i]].m_plane);
}
}   // namespace f4m_1419f3d20

// @f4 0x1419f3f40
namespace f4m_1419f3f40 {
extern const char DAT_142df1520[];

struct CgoVertex {
    CgoVertex *m_next, *m_prev;
    hkUlong m_index;
};
struct CgoTriangle {
    CgoTriangle *m_next, *m_prev;
    CgoVertex *m_vertices[3];
    bool degenerate() const {
        return m_vertices[0] == m_vertices[1] ||
               m_vertices[0] == m_vertices[2] ||
               m_vertices[1] == m_vertices[2];
    }
    hkUlong m_links[3];
    hkUlong m_index;
};
struct CgoIterator {
    CgoTriangle *m_current;
    operator const void*() const { return m_current ? this : 0; }
};
struct CgoEdge {
    CgoTriangle *m_triangle;
    unsigned m_index;
    static CgoEdge fromLink(hkUlong link) {
        CgoEdge edge;
        edge.m_index = static_cast<unsigned>(link & 3);
        edge.m_triangle = reinterpret_cast<CgoTriangle*>(link & ~hkUlong(3));
        return edge;
    }
    hkUlong encoded() const { return reinterpret_cast<hkUlong>(m_triangle) + m_index; }
};
struct hkgpCgoInternal {
    struct EdgeInfo { CgoEdge m_edge; };
    struct TriangleInfo {
        hkVector4f m_plane;
        EdgeInfo *m_edges[3];
        int m_planes[3], m_cid;
        bool m_removed;
    };
    struct HTriangle {
        CgoTriangle *m_triangle;
        HTriangle(CgoTriangle *triangle) : m_triangle(triangle) {}
        bool operator==(const HTriangle& other) const { return m_triangle == other.m_triangle; }
    };
    struct VertexInfo {
        hkArray<int> m_planes;
        hkArray<HTriangle> m_ring;
        hkArray<int> m_cluster;
        float m_error;
        bool m_isFixed, m_isNaked;
        int m_material;
    };
    struct TriangleList {
        void *m_allocator;
        CgoTriangle *m_first;
        int m_size;
    };
    struct Topology : hkReferencedObject {
        char m_vertices[24];
        TriangleList m_triangles;
        char m_vertexAndEdgeMaps[80];
    };
    char m_config[80];
    void *m_cstMetric, *m_geometry;
    Topology m_topology;
    hkArray<VertexInfo> m_vertices;
    hkArray<TriangleInfo> m_triangles;
    bool checkIntegrity() const;
};

// src: PC_PDB_2019 0x1419f3f40
bool hkgpCgoInternal::checkIntegrity() const
{
    bool valid = true;
    CgoIterator iterator = { m_topology.m_triangles.m_first };
    for (; iterator; iterator.m_current = iterator.m_current->m_next) {
        CgoTriangle *triangle = iterator.m_current;
        if (triangle->degenerate()) {
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Invalid triangle vertices";
                if (hkError::messageError(0x1fd03a80, assertBuf, DAT_142df1520, 1243))
                    __debugbreak();
            }
            valid = false;
        }
        const TriangleInfo* info = m_triangles.begin() + static_cast<int>(triangle->m_index);
        for (int i = 0; i < 3; ++i) {
            CgoVertex* const& vertexSlot = triangle->m_vertices[i];
            EdgeInfo *edge = info->m_edges[i];
            CgoEdge current = {triangle, static_cast<unsigned>(i)};
            hkUlong link = current.m_triangle->m_links[static_cast<int>(current.m_index)];
            const CgoEdge linked = CgoEdge::fromLink(link);
            EdgeInfo *opposite = linked.m_triangle
                ? m_triangles[static_cast<int>(linked.m_triangle->m_index)].m_edges[static_cast<int>(linked.m_index)]
                : 0;
            if (edge) {
                if (edge->m_edge.encoded() != current.encoded()) {
                    {
                        char assertBuf[512];
                        hkErrStream ostr(assertBuf, sizeof(assertBuf));
                        ostr << "Invalid edge reference";
                        if (hkError::messageError(0x166bbc3c, assertBuf, DAT_142df1520, 1258))
                            __debugbreak();
                    }
                    valid = false;
                }
                if ((current.m_triangle->m_links[static_cast<int>(current.m_index)] & ~hkUlong(3)) && opposite) {
                    {
                        char assertBuf[512];
                        hkErrStream ostr(assertBuf, sizeof(assertBuf));
                        ostr << "Non-null edge info";
                        if (hkError::messageError(0x6029180d, assertBuf, DAT_142df1520, 1263))
                            __debugbreak();
                    }
                    valid = false;
                }
            } else if ((current.m_triangle->m_links[static_cast<int>(current.m_index)] & ~hkUlong(3)) && !opposite) {
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << "Null edge info";
                    if (hkError::messageError(0x6c583399, assertBuf, DAT_142df1520, 1271))
                        __debugbreak();
                }
                valid = false;
            }
            const VertexInfo& vertex = m_vertices[static_cast<int>(vertexSlot->m_index)];
            if (vertex.m_ring.indexOf(triangle) == -1) {
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << "Cannot find triangle reference in vertex ring";
                    if (hkError::messageError(0x109ee5be, assertBuf, DAT_142df1520, 1278))
                        __debugbreak();
                }
                valid = false;
            }
        }
    }
    return valid;
}
}   // namespace f4m_1419f3f40
