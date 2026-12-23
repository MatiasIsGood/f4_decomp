// src/f4staging/f4blk_141650000_8_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141658b00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141658b00 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450

struct hkGeometry;
struct hkStridedVertices {
    const float *m_vertices;
    int m_numVertices, m_striding;
    hkStridedVertices(const hkVector4f *p, int n)
        : m_vertices(reinterpret_cast<const float *>(p)), m_numVertices(n), m_striding(sizeof(*p)) {}
};
class hkgpConvexHull : public hkReferencedObject {
public:
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs,
            m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
        BuildConfig();
    };
    enum Inputs { ORIGINAL };
    hkgpConvexHull();
    virtual ~hkgpConvexHull();
    int build(const hkStridedVertices &, const BuildConfig &);
    void generateGeometry(Inputs, hkGeometry &, int, bool) const;
    void *m_data, *m_userData, *m_userObject;
};
class hkGeometryProcessing {
public:
    static void octahedronToNormal(const hkVector4f &, hkVector4f &);
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    void* m_properties;
    struct BuildSurfaceGeometryConfig;
};
struct ShapeRelativeArray { hkUint16 m_size, m_offset; };
class hknpConvexShape : public hknpShape {
public:
    ShapeRelativeArray m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
public:
    char m_faceHeader[8];
    ShapeRelativeArray m_planes, m_faces, m_indices;
};
class hknpCapsuleShape : public hknpConvexPolytopeShape {
public:
    hkVector4f m_a, m_b;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, hkGeometry*) const;
};

static_assert(offsetof(hknpCapsuleShape,m_a) == 0x50, "capsule endpoint layout");

// src: shared symbol map, 0x141658b00
hkResult hknpCapsuleShape::buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, hkGeometry* geometry) const {
    hkVector4f ends[2] = {m_a, m_b};
    hkVector4f axis;
    axis.setSub(m_a, m_b);
    axis.normalize<3>();
    hkQuaternionf rotation;
    hkQuaternionfUtil::_computeShortestRotation(hkVector4f::getConstant<HK_QUADREAL_0010>(), axis, rotation);
    hkSimdFloat32 radius = hkSimdFloat32::fromFloat(m_convexRadius);
    hkArray<hkVector4f> vertices;
    const int resolution = 16;
    vertices.reserve(resolution * resolution);
    const float step = 1.0f / (resolution - 1);
    for (int i = 0; i < resolution; ++i) {
        hkVector4f uv;
        uv.setZero();
        uv(0) = i * step;
        for (int j = 0; j < resolution; ++j) {
            uv(1) = j * step;
            hkVector4f normal;
            hkGeometryProcessing::octahedronToNormal(uv, normal);
            normal._setRotatedDir(rotation, normal);
            normal.mul(radius);
            normal.add(ends[normal.dot<3>(axis).getReal() < 0.0f]);
            vertices.pushBackUnchecked(normal);
        }
    }
    hkgpConvexHull hull;
    if (hull.build(hkStridedVertices(vertices.begin(), vertices.getSize()), hkgpConvexHull::BuildConfig()) == 3) {
        hull.generateGeometry(hkgpConvexHull::ORIGINAL, *geometry, -1, true);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace f4m_141658b00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
