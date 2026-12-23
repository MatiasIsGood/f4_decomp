// src/f4staging/f4blk_141820000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141820270
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141820270 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141820270, hkgpConvexHullImpl::generateIndexedFaces<unsigned char,unsigned short>, hkgpConvexHullInternals.h:2065-2143);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:423.
// Edge shape after Havok 2014.1 SDK Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:66-104 (null() local static at :79, next() at :86, link() at :104).
// hkAlgorithm::quickSort: SDK Common/Base/Algorithm/Sort/hkSort.h:180, hkSort.inl:142.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

namespace hkAlgorithm
{
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template<typename T, typename L>
    __forceinline void quickSort(T* pArr, int iSize, L cmpLess)   // SDK hkSort.h:180 HK_FORCE_INLINE
    {
        if (iSize > 1)
        {
            int low = 0;
            int high = iSize - 1;
            quickSortRecursive(pArr, low, high, cmpLess);
        }
    }
}

struct hkgpConvexHullImpl
{
    struct Item
    {
        Item* m_next;
        Item* m_prev;
    };
    struct Vertex : public Item
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    struct Plane
    {
        int m_c[3];
        __int64 m_d;
        int m_index;           // 0x18
    };
    struct Triangle : public Item
    {
        struct SortByPlaneId
        {
            bool operator()(const Triangle* a, const Triangle* b) const { return a->m_plane.m_index < b->m_plane.m_index; }
        };
        Vertex* vertex(int i) const { return m_vertices[i]; }     // hkgpAbstractMesh.h:101
        Vertex*& vertex(int i) { return m_vertices[i]; }          // hkgpAbstractMesh.h:102
        hkUlong link(int i) const { return m_links[i]; }          // hkgpAbstractMesh.h:103
        Vertex* m_vertices[3];            // 0x10
        hkUlong m_links[3];               // 0x28
        Plane m_plane;                    // 0x40
        int m_pid;                        // 0x60
        int m_index;                      // 0x64
    };
    // hkgpTopology.h:66-215 (null/next/link/nextCcw/start/operators)
    struct Edge
    {
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline const Edge& null();   // hkgpTopology.h:79, defined below
        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(hkUlong id) { m_index = (hkUint32)(id & 3); id = hkClearBits(id, 3); m_triangle = *(Triangle**)&id; }
        __forceinline Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
        __forceinline Edge nextCcw() const { return link().next(); }
        __forceinline Vertex*& start() const { return m_triangle->vertex(m_index); }
        __forceinline bool isValid() const { return m_triangle != 0; }
        Triangle* m_triangle;
        hkUint32 m_index;
    };
    struct List
    {
        void* m_allocator;   // 0x0
        Item* m_used;        // 0x8
        int m_numUsed;       // 0x10
        unsigned m_uid;      // 0x14
    };

    char m_pad0[0x28];       // 0x0
    List m_vertices;         // 0x28
    List m_triangles;        // 0x40
    char m_pad1[0x68 - 0x58];
    hkArray<hkVector4f> m_planes;   // 0x68
    char m_pad2[0x1e0 - 0x78];
    int m_dimensions;        // 0x1e0
    int m_pid;               // 0x1e4
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;           // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee

    template<class T0, class T1> int generateIndexedFaces(hkArray<T0>& vpf, hkArray<T1>& vi, bool useSourceIndex, bool maximizeArea) throw();
};

extern unsigned int DAT_145b070f8;
extern hkgpConvexHullImpl::Edge DAT_145b070e8;

// hkgpTopology.h:79 null(): a function-local static, spelled out against the game's data.
__forceinline const hkgpConvexHullImpl::Edge& hkgpConvexHullImpl::Edge::null()
{
    if (!(DAT_145b070f8 & 1))
    {
        DAT_145b070f8 |= 1;
        DAT_145b070e8.m_triangle = 0;
        DAT_145b070e8.m_index = 0;
    }
    return DAT_145b070e8;
}

template<class T0, class T1>
int hkgpConvexHullImpl::generateIndexedFaces(hkArray<T0>& vpf, hkArray<T1>& vi, bool useSourceIndex, bool maximizeArea) throw()
{
    int numFaces = 0;
    if (!m_hasIndexing)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "No index available (" << m_uid << ") hkgpConvexHull::buildIndices need to be called before this operation.";
        if (hkError::messageError(0x79f9d886, assertBuf, "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHullInternals.h", 358))
        {
            __debugbreak();
        }
    }

    vpf.clear();
    vpf.reserve(m_planes.getSize());
    vi.clear();
    vi.reserve(m_vertices.m_numUsed * 3);

    if (m_dimensions == 3)
    {
        hkArray<Triangle*> triangles;
        triangles.reserve(m_triangles.m_numUsed);
        for (Triangle* t = static_cast<Triangle*>(m_triangles.m_used); t; t = static_cast<Triangle*>(t->m_next))
        {
            triangles.pushBackUnchecked(t);
        }
        hkAlgorithm::quickSort(triangles.begin(), triangles.getSize(), Triangle::SortByPlaneId());

        const int numTriangles = triangles.getSize();
        for (int i = 0; i < numTriangles; ++i)
        {
            Triangle* t = triangles[i];
            if (t->m_plane.m_index == numFaces)
            {
                Edge e = Edge::null();
                for (int k = 0; k < 3; ++k)
                {
                    if (Edge(t, k).link().m_triangle->m_plane.m_index != numFaces)
                    {
                        e = Edge(t, k);
                        break;
                    }
                }
                if (e.isValid())
                {
                    int count = 0;
                    const Vertex* start = e.start();
                    do
                    {
                        ++count;
                        if (useSourceIndex)
                        {
                            vi.pushBack(e.start()->m_source.getInt24W());
                        }
                        else
                        {
                            vi.pushBack(e.start()->m_index);
                        }
                        e = e.next();
                        while (e.link().m_triangle->m_plane.m_index == numFaces)
                        {
                            e = e.nextCcw();
                        }
                    } while (e.start() != start);
                    vpf.pushBack((T0)count);
                    ++numFaces;
                }
            }
        }
    }
    else if (m_dimensions == 2)
    {
        numFaces = 1;
        const T0 numVerts = (T0)m_vertices.m_numUsed;
        vpf.pushBack(numVerts);
        if (useSourceIndex)
        {
            for (const Vertex* v = static_cast<const Vertex*>(m_vertices.m_used); v; v = static_cast<const Vertex*>(v->m_next))
            {
                vi.pushBack((T1)v->m_source.getInt24W());
            }
        }
        else
        {
            for (int i = 0; i < m_vertices.m_numUsed; ++i)
            {
                vi.pushBack((T1)i);
            }
        }
    }

    if (maximizeArea && numFaces)
    {
        hkArray<Vertex*> vtx;
        T1* indices = vi.begin();
        vtx.reserve(m_vertices.m_numUsed);
        for (Vertex* v = static_cast<Vertex*>(m_vertices.m_used); v; v = static_cast<Vertex*>(v->m_next))
        {
            vtx.pushBack(v);
        }
        for (int f = 0; f < vpf.getSize(); ++f)
        {
            const int n = vpf[f];
            if (n >= 3)
            {
                __int64 maxArea = -1;
                int best = -1;
                for (int i = 0; i < n; ++i)
                {
                    const Vertex* p2 = vtx[indices[(i + 2) % n]];
                    const Vertex* p1 = vtx[indices[(i + 1) % n]];
                    const Vertex* p0 = vtx[indices[i]];
                    const int d1x = p1->m_x[0] - p0->m_x[0];
                    const int d1y = p1->m_x[1] - p0->m_x[1];
                    const int d1z = p1->m_x[2] - p0->m_x[2];
                    const int d2x = p2->m_x[0] - p0->m_x[0];
                    const int d2y = p2->m_x[1] - p0->m_x[1];
                    const int d2z = p2->m_x[2] - p0->m_x[2];
                    const int cx = d1y * d2z - d1z * d2y;
                    const int cy = d1z * d2x - d1x * d2z;
                    const int cz = d1x * d2y - d1y * d2x;
                    const __int64 area = (__int64)cx * cx + (__int64)cy * cy + (__int64)cz * cz;
                    if (area > maxArea)
                    {
                        maxArea = area;
                        best = i;
                    }
                }
                if (best > 0)
                {
                    hkInplaceArray<T1, 32> span;
                    T1* dst = indices;
                    span.setSize(best);
                    for (int j = 0; j < best; ++j) span[j] = indices[j];
                    for (int j = best; j < n; ++j) *dst++ = indices[j];
                    for (int j = 0; j < best; ++j) *dst++ = span[j];
                }
            }
            indices += n;
        }
    }
    return numFaces;
}

template int hkgpConvexHullImpl::generateIndexedFaces<unsigned char, unsigned short>(hkArray<unsigned char>& vpf, hkArray<unsigned short>& vi, bool useSourceIndex, bool maximizeArea) throw();
}   // namespace f4m_141820270
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141820b20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141820b20 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141820b20, hkgpConvexHullImpl::generateIndexedFaces<int,int>, hkgpConvexHullInternals.h:2065-2143);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:423.
// Edge shape after Havok 2014.1 SDK Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:66-104 (null() local static at :79, next() at :86, link() at :104).
// hkAlgorithm::quickSort: SDK Common/Base/Algorithm/Sort/hkSort.h:180, hkSort.inl:142.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

namespace hkAlgorithm
{
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template<typename T, typename L>
    __forceinline void quickSort(T* pArr, int iSize, L cmpLess)   // SDK hkSort.h:180 HK_FORCE_INLINE
    {
        if (iSize > 1)
        {
            int low = 0;
            int high = iSize - 1;
            quickSortRecursive(pArr, low, high, cmpLess);
        }
    }
}

struct hkgpConvexHullImpl
{
    struct Item
    {
        Item* m_next;
        Item* m_prev;
    };
    struct Vertex : public Item
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    struct Plane
    {
        int m_c[3];
        __int64 m_d;
        int m_index;           // 0x18
    };
    struct Triangle : public Item
    {
        struct SortByPlaneId
        {
            bool operator()(const Triangle* a, const Triangle* b) const { return a->m_plane.m_index < b->m_plane.m_index; }
        };
        Vertex* vertex(int i) const { return m_vertices[i]; }     // hkgpAbstractMesh.h:101
        Vertex*& vertex(int i) { return m_vertices[i]; }          // hkgpAbstractMesh.h:102
        hkUlong link(int i) const { return m_links[i]; }          // hkgpAbstractMesh.h:103
        Vertex* m_vertices[3];            // 0x10
        hkUlong m_links[3];               // 0x28
        Plane m_plane;                    // 0x40
        int m_pid;                        // 0x60
        int m_index;                      // 0x64
    };
    // hkgpTopology.h:66-215 (null/next/link/nextCcw/start/operators)
    struct Edge
    {
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline const Edge& null();   // hkgpTopology.h:79, defined below
        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(hkUlong id) { m_index = (hkUint32)(id & 3); id = hkClearBits(id, 3); m_triangle = *(Triangle**)&id; }
        __forceinline Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
        __forceinline Edge nextCcw() const { return link().next(); }
        __forceinline Vertex*& start() const { return m_triangle->vertex(m_index); }
        __forceinline bool isValid() const { return m_triangle != 0; }
        Triangle* m_triangle;
        hkUint32 m_index;
    };
    struct List
    {
        void* m_allocator;   // 0x0
        Item* m_used;        // 0x8
        int m_numUsed;       // 0x10
        unsigned m_uid;      // 0x14
    };

    char m_pad0[0x28];       // 0x0
    List m_vertices;         // 0x28
    List m_triangles;        // 0x40
    char m_pad1[0x68 - 0x58];
    hkArray<hkVector4f> m_planes;   // 0x68
    char m_pad2[0x1e0 - 0x78];
    int m_dimensions;        // 0x1e0
    int m_pid;               // 0x1e4
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;           // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee

    template<class T0, class T1> int generateIndexedFaces(hkArray<T0>& vpf, hkArray<T1>& vi, bool useSourceIndex, bool maximizeArea) throw();
};

extern unsigned int DAT_145b070f8;
extern hkgpConvexHullImpl::Edge DAT_145b070e8;

// hkgpTopology.h:79 null(): a function-local static, spelled out against the game's data.
__forceinline const hkgpConvexHullImpl::Edge& hkgpConvexHullImpl::Edge::null()
{
    if (!(DAT_145b070f8 & 1))
    {
        DAT_145b070f8 |= 1;
        DAT_145b070e8.m_triangle = 0;
        DAT_145b070e8.m_index = 0;
    }
    return DAT_145b070e8;
}

template<class T0, class T1>
int hkgpConvexHullImpl::generateIndexedFaces(hkArray<T0>& vpf, hkArray<T1>& vi, bool useSourceIndex, bool maximizeArea) throw()
{
    int numFaces = 0;
    if (!m_hasIndexing)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "No index available (" << m_uid << ") hkgpConvexHull::buildIndices need to be called before this operation.";
        if (hkError::messageError(0x79f9d886, assertBuf, "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHullInternals.h", 358))
        {
            __debugbreak();
        }
    }

    vpf.clear();
    vpf.reserve(m_planes.getSize());
    vi.clear();
    vi.reserve(m_vertices.m_numUsed * 3);

    if (m_dimensions == 3)
    {
        hkArray<Triangle*> triangles;
        triangles.reserve(m_triangles.m_numUsed);
        for (Triangle* t = static_cast<Triangle*>(m_triangles.m_used); t; t = static_cast<Triangle*>(t->m_next))
        {
            triangles.pushBackUnchecked(t);
        }
        hkAlgorithm::quickSort(triangles.begin(), triangles.getSize(), Triangle::SortByPlaneId());

        const int numTriangles = triangles.getSize();
        for (int i = 0; i < numTriangles; ++i)
        {
            Triangle* t = triangles[i];
            if (t->m_plane.m_index == numFaces)
            {
                Edge e = Edge::null();
                for (int k = 0; k < 3; ++k)
                {
                    if (Edge(t, k).link().m_triangle->m_plane.m_index != numFaces)
                    {
                        e = Edge(t, k);
                        break;
                    }
                }
                if (e.isValid())
                {
                    int count = 0;
                    const Vertex* start = e.start();
                    do
                    {
                        ++count;
                        if (useSourceIndex)
                        {
                            vi.pushBack(e.start()->m_source.getInt24W());
                        }
                        else
                        {
                            vi.pushBack(e.start()->m_index);
                        }
                        e = e.next();
                        while (e.link().m_triangle->m_plane.m_index == numFaces)
                        {
                            e = e.nextCcw();
                        }
                    } while (e.start() != start);
                    vpf.pushBack((T0)count);
                    ++numFaces;
                }
            }
        }
    }
    else if (m_dimensions == 2)
    {
        numFaces = 1;
        const T0 numVerts = (T0)m_vertices.m_numUsed;
        vpf.pushBack(numVerts);
        if (useSourceIndex)
        {
            for (const Vertex* v = static_cast<const Vertex*>(m_vertices.m_used); v; v = static_cast<const Vertex*>(v->m_next))
            {
                vi.pushBack((T1)v->m_source.getInt24W());
            }
        }
        else
        {
            for (int i = 0; i < m_vertices.m_numUsed; ++i)
            {
                vi.pushBack((T1)i);
            }
        }
    }

    if (maximizeArea && numFaces)
    {
        hkArray<Vertex*> vtx;
        T1* indices = vi.begin();
        vtx.reserve(m_vertices.m_numUsed);
        for (Vertex* v = static_cast<Vertex*>(m_vertices.m_used); v; v = static_cast<Vertex*>(v->m_next))
        {
            vtx.pushBack(v);
        }
        for (int f = 0; f < vpf.getSize(); ++f)
        {
            const int n = vpf[f];
            if (n >= 3)
            {
                __int64 maxArea = -1;
                int best = -1;
                for (int i = 0; i < n; ++i)
                {
                    const Vertex* p2 = vtx[indices[(i + 2) % n]];
                    const Vertex* p1 = vtx[indices[(i + 1) % n]];
                    const Vertex* p0 = vtx[indices[i]];
                    const int d1x = p1->m_x[0] - p0->m_x[0];
                    const int d1y = p1->m_x[1] - p0->m_x[1];
                    const int d1z = p1->m_x[2] - p0->m_x[2];
                    const int d2x = p2->m_x[0] - p0->m_x[0];
                    const int d2y = p2->m_x[1] - p0->m_x[1];
                    const int d2z = p2->m_x[2] - p0->m_x[2];
                    const int cx = d1y * d2z - d1z * d2y;
                    const int cy = d1z * d2x - d1x * d2z;
                    const int cz = d1x * d2y - d1y * d2x;
                    const __int64 area = (__int64)cx * cx + (__int64)cy * cy + (__int64)cz * cz;
                    if (area > maxArea)
                    {
                        maxArea = area;
                        best = i;
                    }
                }
                if (best > 0)
                {
                    hkInplaceArray<T1, 32> span;
                    T1* dst = indices;
                    span.setSize(best);
                    for (int j = 0; j < best; ++j) span[j] = indices[j];
                    for (int j = best; j < n; ++j) *dst++ = indices[j];
                    for (int j = 0; j < best; ++j) *dst++ = span[j];
                }
            }
            indices += n;
        }
    }
    return numFaces;
}

template int hkgpConvexHullImpl::generateIndexedFaces<int, int>(hkArray<int>& vpf, hkArray<int>& vi, bool useSourceIndex, bool maximizeArea) throw();
}   // namespace f4m_141820b20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
