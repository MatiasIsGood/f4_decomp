// src/f4staging/f4blk_141f90000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f9cc80
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f9cc80 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450
struct hkStridedVertices {
    const float *m_vertices;
    int m_numVertices, m_striding;
    hkStridedVertices(const hkArray<hkVector4f> &v) : m_vertices(reinterpret_cast<const float *>(v.begin())), m_numVertices(v.getSize()), m_striding(sizeof(hkVector4f)) {}
};
class hknpConvexShape {
public:
    struct BuildConfig {
        float m_simplificationTolerance;
        hkBool m_shrinkByRadius;
        float m_featurePreservationFactor;
        hkBool m_buildFaces, m_buildMassProperties;
        char m_massConfig[16];
        hkTransformf *m_extraTransform;
        unsigned m_sizeOfBaseClass, m_maxNumVertices;
        hkBool m_checkForDegenerateFaces, m_verbose;
        BuildConfig();
    };
    static hknpConvexShape *createFromVertices(const hkStridedVertices &, float, const BuildConfig &);
};
// src: PC_PDB_2019 0x141f9cc80
hknpConvexShape *createCylinderShape(float height, float radius, int numSegments, const hkVector4f &up) {
    hkArray<hkVector4f> vertices(numSegments * 2);
    hkVector4f top, bottom, axis, radial;
    top.setMul(hkSimdFloat32::fromFloat(height * 0.5f), up);
    bottom.setMul(hkSimdFloat32::fromFloat(height * -0.5f), up);
    axis.setSub(bottom, top);
    axis.normalize<3>();
    hkVector4UtilImpl<float>::calculatePerpendicularVector(axis, radial);
    radial.normalize<3>();
    radial.mul(hkSimdFloat32::fromFloat(radius));
    const hkSimdFloat32 step = hkSimdFloat32::getConstant<HK_QUADREAL_2>()
                              * hkSimdFloat32::getConstant<HK_QUADREAL_PI>()
                              * hkSimdFloat32::fromFloat(1.0f / numSegments);
    for (int i = 0; i < numSegments; ++i) {
        hkSimdFloat32 angle; angle.setFromFloat(double(i)); angle.mul(step);
        hkQuaternionf q;
        q.setAxisAngle_Approximate(axis, angle);
        hkVector4f offset;
        offset._setRotatedDir(q, radial);
        vertices[i].setAdd(top, offset);
        vertices[i + numSegments].setAdd(bottom, offset);
    }
    return hknpConvexShape::createFromVertices(vertices, 0.01f, hknpConvexShape::BuildConfig());
}
}   // namespace f4m_141f9cc80
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
