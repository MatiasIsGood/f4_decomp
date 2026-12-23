// src/f4staging/f4blk_141810000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>

// @f4 0x141812af0
namespace f4m_141812af0 {
struct hkStridedVertices
{
    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHull
{
public:
    struct BuildConfig;

    int buildPlanar(const hkStridedVertices& vertices, const hkVector4f& plane, const BuildConfig& config);
    int buildFromPlanes(const hkVector4f* planes, int numPlanes, const hkVector4f& plane, const BuildConfig& config);
};

extern const hkQuadFloat32 DAT_143828680; // Replicated float epsilon for plane tests.

// src: PC_PDB_2019 0x141812af0
int hkgpConvexHull::buildFromPlanes(const hkVector4f* planes, int numPlanes, const hkVector4f& plane,
                                   const BuildConfig& config)
{
    hkSimdFloat32 zero;
    zero.setZero();
    hkVector4f offsets;
    offsets.setZero();
    hkArray<hkVector4f> vertices;
    vertices.reserve(3 * numPlanes);

    for (int first = 0; first < numPlanes; ++first) {
        offsets.setComponent<0>(zero - planes[first].getComponent<3>());
        for (int second = first + 1; second < numPlanes; ++second) {
            offsets.setComponent<1>(zero - planes[second].getComponent<3>());
            hkMatrix3f normals;
            normals.setRows(planes[first], planes[second], plane);
            offsets.setComponent<2>(zero - plane.getComponent<3>());
            if (normals.invert(FLT_EPSILON) != HK_SUCCESS)
                continue;

            const hkSimdFloat32 tolerance = hkSimdFloat32::convert(DAT_143828680);
            hkVector4f intersection;
            intersection.setMul3(normals, offsets);
            bool inside = true;
            for (int test = 0; test < numPlanes; ++test) {
                if (test == first || test == second)
                    continue;
                if (planes[test].dot4xyz1(intersection).isGreater(tolerance)) {
                    inside = false;
                    break;
                }
            }
            if (inside)
                vertices.pushBack(intersection);
        }
    }

    int dimension;
    if (vertices.getSize() >= 3) {
        hkStridedVertices strided;
        strided.m_vertices = reinterpret_cast<const hkReal*>(vertices.begin());
        strided.m_numVertices = vertices.getSize();
        strided.m_striding = sizeof(hkVector4f);
        dimension = buildPlanar(strided, plane, config);
    } else {
        dimension = -1;
    }
    return dimension;
}
}   // namespace f4m_141812af0
