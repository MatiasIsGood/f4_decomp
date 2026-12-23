// src/f4staging/f4blk_141810000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141819cc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141819cc0 {
// Layout copy of the PDB types (PC_PDB_2019 via hklayout, hkgpconvexhullinternals.h) reduced to the members used.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkgpListItem
{
    hkgpListItem* m_next;   // 0x0
    hkgpListItem* m_prev;   // 0x8
};
struct hkgpList
{
    void* m_allocator;       // 0x0
    hkgpListItem* m_used;    // 0x8
    int m_numUsed;           // 0x10
    int m_uid;               // 0x14
};
class hkgpMeshBase : public hkReferencedObject
{
public:
    hkgpList m_vertices;   // 0x10
    hkgpList m_triangles;  // 0x28
};
struct hkgpBuildConfig
{
    hkBool m_allowLowerDimensions;
    hkBool m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices;
    hkBool m_buildIndices;
    hkBool m_buildMassProperties;
    hkBool m_sortInputs;
    hkBool m_internalInputs;
    hkBool m_checkForDegeneratedMassProperties;
    hkBool m_ensurePlaneEnclosing;
};
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
};
class hkgpConvexHull;
class hkgpConvexHullImpl
{
public:
    struct hkgpConvexHullImpl_Vertex : public hkgpListItem
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    struct PositionAsSource
    {
        static inline void get(const hkgpConvexHullImpl*, const hkgpConvexHullImpl_Vertex* v, hkVector4f& out)
        {
            out = v->m_source;
        }
    };
    struct PositionAsTransform
    {
        static inline void get(const hkgpConvexHullImpl* hull, const hkgpConvexHullImpl_Vertex* v, hkVector4f& out)
        {
            hkIntVector iv;
            iv.loadNotAligned<3>(reinterpret_cast<const hkUint32*>(v->m_x));
            hkVector4f tmp;
            iv.convertS32ToF32(tmp);
            tmp.zeroComponent<3>();
            tmp.mul(hull->m_scaleInv);
            tmp.add(hull->m_origin);
            out = tmp;
        }
    };
    template <typename POSITION>
    __forceinline void getNearestVertex(const hkVector4f& point, hkVector4f& vertexOut, hkSimdFloat32& best) const
    {
        best = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        vertexOut = point;
        for (const hkgpListItem* it = m_mesh.m_vertices.m_used; it; it = it->m_next)
        {
            const hkgpConvexHullImpl_Vertex* v = static_cast<const hkgpConvexHullImpl_Vertex*>(it);
            hkVector4f p;
            POSITION::get(this, v, p);
            const hkSimdFloat32 dist = point.distanceToSquared(p);
            if (dist < best)
            {
                best = dist;
                POSITION::get(this, v, vertexOut);
            }
        }
    }
    hkgpBuildConfig m_config;   // 0x0
    hkgpConvexHull* m_hull;     // 0x10
    hkgpMeshBase m_mesh;        // 0x18
    hkArray<hkgpConvexHullImpl_Vertex,hkContainerHeapAllocator> m_pendings;   // 0x58
    hkArray<hkVector4f,hkContainerHeapAllocator> m_planes;   // 0x68
    hkArray<hkFourTransposedPointsf,hkContainerHeapAllocator> m_supportCache;   // 0x78
    hkVector4f m_centroids[2];   // 0x90
    hkAabb m_boundingBoxes[2];   // 0xb0
    hkVector4f m_projectionAxis;   // 0xf0
    hkVector4f m_projectionPlane;  // 0x100
    hkVector4f m_origin;     // 0x110
    hkVector4f m_scale;      // 0x120
    hkVector4f m_scaleInv;   // 0x130
    hkTransformf m_localTransform;   // 0x140
    hkVector4f m_inertia;    // 0x180
    hkMatrix3f m_inertiaMatrix;   // 0x190
    hkSimdFloat32 m_volume;  // 0x1c0
    hkSimdFloat32 m_surface; // 0x1d0
    int m_dimensions;        // 0x1e0
    int m_pid;               // 0x1e4
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;   // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee
};
typedef char hkl_size0[sizeof(hkgpConvexHullImpl) == 496 ? 1 : -1];
typedef char hkl_o1[offsetof(hkgpConvexHullImpl, m_origin) == 0x110 ? 1 : -1];
typedef char hkl_o2[offsetof(hkgpConvexHullImpl, m_scaleInv) == 0x130 ? 1 : -1];
typedef char hkl_o3[offsetof(hkgpConvexHullImpl, m_mesh) + 0x10 + 8 == 0x30 ? 1 : -1];

class hkgpConvexHull : public hkReferencedObject
{
public:
    enum Inputs
    {
        SOURCE_VERTICES,
        INTERNAL_VERTICES
    };
    void getNearestVertex(Inputs inputs, const hkVector4f& point, hkVector4f& vertexOut) const;
    hkgpConvexHullImpl* m_data;   // 0x10
};

// src: PC_PDB_2019 0x141819cc0 (hkgpConvexHull::getNearestVertex, hkgpconvexhull.cpp:2210-2215 per the PDB line map);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:371
void hkgpConvexHull::getNearestVertex(Inputs inputs, const hkVector4f& point, hkVector4f& vertexOut) const
{
    hkSimdFloat32 best;
    if (inputs == SOURCE_VERTICES)
    {
        m_data->getNearestVertex<hkgpConvexHullImpl::PositionAsSource>(point, vertexOut, best);
    }
    else
    {
        m_data->getNearestVertex<hkgpConvexHullImpl::PositionAsTransform>(point, vertexOut, best);
    }
}
}   // namespace f4m_141819cc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141819df0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141819df0 {
// Layout copy of the PDB types (PC_PDB_2019 via hklayout, hkgpconvexhullinternals.h) reduced to the members used.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkgpListItem
{
    hkgpListItem* m_next;   // 0x0
    hkgpListItem* m_prev;   // 0x8
};
struct hkgpList
{
    void* m_allocator;       // 0x0
    hkgpListItem* m_used;    // 0x8
    int m_numUsed;           // 0x10
    int m_uid;               // 0x14
};
class hkgpMeshBase : public hkReferencedObject
{
public:
    hkgpList m_vertices;   // 0x10
    hkgpList m_triangles;  // 0x28
};
struct hkgpBuildConfig
{
    hkBool m_allowLowerDimensions;
    hkBool m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices;
    hkBool m_buildIndices;
    hkBool m_buildMassProperties;
    hkBool m_sortInputs;
    hkBool m_internalInputs;
    hkBool m_checkForDegeneratedMassProperties;
    hkBool m_ensurePlaneEnclosing;
};
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
};
class hkgpConvexHull;
class hkgpConvexHullImpl
{
public:
    struct hkgpConvexHullImpl_Vertex : public hkgpListItem
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    struct PositionAsSource
    {
        static inline void get(const hkgpConvexHullImpl*, const hkgpConvexHullImpl_Vertex* v, hkVector4f& out)
        {
            out = v->m_source;
        }
    };
    struct PositionAsTransform
    {
        static inline void get(const hkgpConvexHullImpl* hull, const hkgpConvexHullImpl_Vertex* v, hkVector4f& out)
        {
            hkIntVector iv;
            iv.loadNotAligned<3>(reinterpret_cast<const hkUint32*>(v->m_x));
            hkVector4f tmp;
            iv.convertS32ToF32(tmp);
            tmp.zeroComponent<3>();
            tmp.mul(hull->m_scaleInv);
            tmp.add(hull->m_origin);
            out = tmp;
        }
    };
    template <typename POSITION>
    __forceinline void getFarthestVertex(const hkVector4f& point, hkVector4f& vertexOut) const
    {
        vertexOut = point;
        hkSimdFloat32 best;
        best.setZero();
        for (const hkgpListItem* it = m_mesh.m_vertices.m_used; it; it = it->m_next)
        {
            const hkgpConvexHullImpl_Vertex* v = static_cast<const hkgpConvexHullImpl_Vertex*>(it);
            hkVector4f p;
            POSITION::get(this, v, p);
            const hkSimdFloat32 dist = point.distanceToSquared(p);
            if (dist > best)
            {
                best = dist;
                POSITION::get(this, v, vertexOut);
            }
        }
    }
    hkgpBuildConfig m_config;   // 0x0
    hkgpConvexHull* m_hull;     // 0x10
    hkgpMeshBase m_mesh;        // 0x18
    hkArray<hkgpConvexHullImpl_Vertex,hkContainerHeapAllocator> m_pendings;   // 0x58
    hkArray<hkVector4f,hkContainerHeapAllocator> m_planes;   // 0x68
    hkArray<hkFourTransposedPointsf,hkContainerHeapAllocator> m_supportCache;   // 0x78
    hkVector4f m_centroids[2];   // 0x90
    hkAabb m_boundingBoxes[2];   // 0xb0
    hkVector4f m_projectionAxis;   // 0xf0
    hkVector4f m_projectionPlane;  // 0x100
    hkVector4f m_origin;     // 0x110
    hkVector4f m_scale;      // 0x120
    hkVector4f m_scaleInv;   // 0x130
    hkTransformf m_localTransform;   // 0x140
    hkVector4f m_inertia;    // 0x180
    hkMatrix3f m_inertiaMatrix;   // 0x190
    hkSimdFloat32 m_volume;  // 0x1c0
    hkSimdFloat32 m_surface; // 0x1d0
    int m_dimensions;        // 0x1e0
    int m_pid;               // 0x1e4
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;   // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee
};
typedef char hkl_size0[sizeof(hkgpConvexHullImpl) == 496 ? 1 : -1];
typedef char hkl_o1[offsetof(hkgpConvexHullImpl, m_origin) == 0x110 ? 1 : -1];
typedef char hkl_o2[offsetof(hkgpConvexHullImpl, m_scaleInv) == 0x130 ? 1 : -1];
typedef char hkl_o3[offsetof(hkgpConvexHullImpl, m_mesh) + 0x10 + 8 == 0x30 ? 1 : -1];

class hkgpConvexHull : public hkReferencedObject
{
public:
    enum Inputs
    {
        SOURCE_VERTICES,
        INTERNAL_VERTICES
    };
    void getFarthestVertex(Inputs inputs, const hkVector4f& point, hkVector4f& vertexOut) const;
    hkgpConvexHullImpl* m_data;   // 0x10
};

// src: PC_PDB_2019 0x141819df0 (hkgpConvexHull::getFarthestVertex, hkgpconvexhull.cpp:2210-2215 per the PDB line map);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:371
void hkgpConvexHull::getFarthestVertex(Inputs inputs, const hkVector4f& point, hkVector4f& vertexOut) const
{
    if (inputs == SOURCE_VERTICES)
    {
        m_data->getFarthestVertex<hkgpConvexHullImpl::PositionAsSource>(point, vertexOut);
    }
    else
    {
        m_data->getFarthestVertex<hkgpConvexHullImpl::PositionAsTransform>(point, vertexOut);
    }
}
}   // namespace f4m_141819df0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
