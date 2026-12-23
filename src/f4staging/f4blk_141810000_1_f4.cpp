// src/f4staging/f4blk_141810000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <float.h>

// @f4 0x141811d50
namespace f4m_141811d50 {
struct hkStridedVertices {
    const float* m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHull {
public:
    struct BuildConfig;
    int buildPlanar(const hkVector4f*, int, const hkVector4f&, const BuildConfig&);
    int buildPlanar(const hkStridedVertices&, const hkVector4f&, const BuildConfig&);
};

// src: PC_PDB_2019 0x141811d50
int hkgpConvexHull::buildPlanar(const hkStridedVertices& vertices, const hkVector4f& plane, const BuildConfig& config) {
    if (vertices.m_striding == sizeof(hkVector4f)) {
        return buildPlanar(reinterpret_cast<const hkVector4f*>(vertices.m_vertices), vertices.m_numVertices, plane, config);
    }

    const char* vertex = reinterpret_cast<const char*>(vertices.m_vertices);
    hkArray<hkVector4f> aligned;
    aligned.setSize(vertices.m_numVertices);
    for (int i = 0; i < vertices.m_numVertices; ++i) {
        aligned[i].load<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const float*>(vertex));
        aligned[i].zeroComponent<3>();
        vertex += vertices.m_striding;
    }
    return buildPlanar(aligned.getSize() ? aligned.begin() : 0, aligned.getSize(), plane, config);
}
}   // namespace f4m_141811d50

// @f4 0x141811ec0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141811ec0 {
#define g_vectorfConstants DAT_143828450


class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig;

    int buildFromPlanes(const hkVector4f* planes, int numPlanes, const BuildConfig& config);
    int build(const hkVector4f* vertices, int numVertices, const BuildConfig& config);

private:
    hkgpConvexHullImpl* m_impl;
};

// src: Havok symbol map
int hkgpConvexHull::buildFromPlanes(const hkVector4f* planes, int numPlanes, const BuildConfig& config)
{
    const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(1.0e-5f);
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkArray<hkVector4f> vertices;
    vertices.reserve(3 * numPlanes);

    for (int i = 0; i < numPlanes; ++i)
    {
        const hkSimdFloat32 firstOffset = -planes[i].getComponent<3>();
        for (int j = i + 1; j < numPlanes; ++j)
        {
            const hkSimdFloat32 secondOffset = -planes[j].getComponent<3>();
            for (int k = j + 1; k < numPlanes; ++k)
            {
                const hkSimdFloat32 thirdOffset = -planes[k].getComponent<3>();
                hkVector4f offsets;
                offsets.set(firstOffset, secondOffset, thirdOffset, one);

                hkMatrix3f normals;
                normals.setCols(planes[i], planes[j], planes[k]);
                normals.transpose();
                if (normals.invert(FLT_EPSILON) != HK_SUCCESS)
                    continue;

                hkVector4f intersection;
                intersection.setMul3(normals, offsets);
                bool inside = true;
                // The defining planes need not be tested against their own intersection.
                int p = 0;
                for (; p < i && inside; ++p)
                {
                    if (planes[p].dot4xyz1(intersection).isGreater(tolerance))
                        inside = false;
                }
                for (++p; p < j && inside; ++p)
                {
                    if (planes[p].dot4xyz1(intersection).isGreater(tolerance))
                        inside = false;
                }
                for (++p; p < k && inside; ++p)
                {
                    if (planes[p].dot4xyz1(intersection).isGreater(tolerance))
                        inside = false;
                }
                for (++p; p < numPlanes && inside; ++p)
                {
                    if (planes[p].dot4xyz1(intersection).isGreater(tolerance))
                        inside = false;
                }
                if (inside)
                    vertices.pushBack(intersection);
            }
        }
    }

    return vertices.getSize() > 3 ? build(vertices.begin(), vertices.getSize(), config) : -1;
}
}   // namespace f4m_141811ec0
#pragma pop_macro("g_vectorfConstants")
