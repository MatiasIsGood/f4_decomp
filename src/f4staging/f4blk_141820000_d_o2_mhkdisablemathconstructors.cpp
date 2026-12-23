// src/f4staging/f4blk_141820000_d_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14182d590
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14182d590 {
// Layout copy of the PDB types (PC_PDB_2019 via Geiger-1 hklayout, hkgpconvexhullinternals.h) reduced to the members used.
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
    virtual void reset();   // hkgpAbstractMesh::reset, first virtual after hkReferencedObject (vtable +0x20)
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

    void reset(bool keepPlane);
    template<class T0> void getFarthestVertex(hkVector4f const & point, hkVector4f & vertexOut) const;
    template<class T0> void getNearestVertex(hkVector4f const & point, hkVector4f & vertexOut) const;
};
typedef char hkl_size0[sizeof(hkgpConvexHullImpl) == 496 ? 1 : -1];
typedef char hkl_o1[offsetof(hkgpConvexHullImpl, m_origin) == 0x110 ? 1 : -1];
typedef char hkl_o2[offsetof(hkgpConvexHullImpl, m_scaleInv) == 0x130 ? 1 : -1];
typedef char hkl_o3[offsetof(hkgpConvexHullImpl, m_mesh) + 0x10 + 8 == 0x30 ? 1 : -1];

// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x14182d590, hkgpConvexHullImpl::reset(bool))
void hkgpConvexHullImpl::reset(bool keepPlane)
{
    this->m_mesh.reset();
    this->m_planes.clear();
    this->m_pendings.clear();
    this->m_supportCache.clear();
    this->m_centroids[0].setZero();
    this->m_centroids[0].setW(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
    this->m_centroids[1].setZero();
    this->m_centroids[1].setW(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
    hkAabb& b0 = m_boundingBoxes[0];
    hkAabb& b1 = m_boundingBoxes[1];
    b0.m_min.setConstant<HK_QUADREAL_MAX>();
    b0.m_max.setNeg<4>(b0.m_min);
    hkVector4f t; t.setConstant<HK_QUADREAL_MAX>();
    b1.m_min = t;
    b1.m_max.setNeg<4>(t);
    this->m_hasMassProperties = false;
    this->m_degeneratedMassProperties = false;
    this->m_hasIndexing = false;
    this->m_pid = 0;
    this->m_localTransform.setIdentity();
    this->m_inertia.setZero();
    this->m_inertiaMatrix.setIdentity();
    this->m_projectionAxis.setZero();
    this->m_volume.setZero();
    this->m_surface.setZero();
    this->m_dimensions = -1;
    this->m_scale.setZero();
    this->m_scaleInv.setZero();
    this->m_origin.setZero();
    if (!keepPlane)
    {
        this->m_projectionPlane.setZero();
    }
}
}   // namespace f4m_14182d590
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14182d8f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14182d8f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkgpConvexHull
{
public:
    hkBool isPointInside(const hkVector4f& point, hkBool usePlanes, hkReal tolerance) const;
};

namespace {
struct EdgeCollapseData
{
    hkVector4f m_position;
    hkVector4f m_error;

    // Q14: error evaluation written at the end of each path
    void setErrorFromMetric(const hkMxVector<4>& m)
    {
        // Q14: copy of the metric scaled in place
        hkMxVector<4> t = m;
        hkMxSingle<4> pos; pos.setVector(m_position);
        t.mul(pos);
        hkVector4f adds;
        t.horizontalAdd<4>(adds);
        hkVector4f error; error.setAll(adds.dot<4>(m_position));
        m_error.setMax(hkVector4f::getZero(), error);
    }

    void setFromErrorMetrics(hkgpConvexHull* hull, unsigned int edge, const hkVector4f* verts, hkMxVector<4>* qems, const hkSimdFloat32& tol, const hkSimdFloat32& eps);
};
}

// src: PC_PDB_2019 0x14182d8f0
void EdgeCollapseData::setFromErrorMetrics(hkgpConvexHull* hull, unsigned int edge, const hkVector4f* verts, hkMxVector<4>* qems, const hkSimdFloat32& tol, const hkSimdFloat32& eps)
{
    // Q14: high index decoded and its vertex read first
    const unsigned int i1 = edge >> 16;
    const unsigned int i0 = edge & 0xffff;
    const hkVector4f v1 = verts[i1];
    const hkVector4f v0 = verts[i0];

    hkMxVector<4> m;
    m.setAdd(qems[i1], qems[i0]);

    hkVector4f lastRow;
    lastRow.setXYZ_W(hkVector4f::getZero(), hkSimdFloat32::getConstant<HK_QUADREAL_1>());

    // Q14: copy of the summed metric with its last row replaced, transposed into the matrix
    hkMxVector<4> rows = m;
    rows.setVector<3>(lastRow);
    hkMatrix4f mat;
    rows.storeTransposed4(mat);

    hkMatrix4f mInv;
    hkResult inversionResult = mInv.setInverse(mat, eps);

    if (inversionResult == HK_SUCCESS)
    {
        hkMatrix4f a; a.setMul(mat, mInv);
        hkMatrix4f b; b.setMul(mInv, mat);
        hkMatrix4f identity; identity.setIdentity();
        a.sub(identity);
        b.sub(identity);

        // Q14: both residual matrices loaded before taking absolute values
        hkMxVector<4> errors; errors.load<4>(&a(0, 0));
        hkMxVector<4> errorsInv; errorsInv.load<4>(&b(0, 0));
        errors.setAbs(errors);
        errorsInv.setAbs(errorsInv);
        errors.setMax(errors, errorsInv);

        hkVector4f maxs;
        errors.horizontalMax<4>(maxs);
        if (maxs.horizontalMax<4>().isLess(eps))
        {
            m_position.setXYZ_W(mInv.getColumn<3>(), hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            if (hull->isPointInside(m_position, true, tol.getReal()))
            {
                setErrorFromMetric(m);
                return;
            }
        }
    }

    m_position.setAdd(v0, v1);
    m_position.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    setErrorFromMetric(m);
}
}   // namespace f4m_14182d8f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
