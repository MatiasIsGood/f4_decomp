// src/f4staging/f4blk_141810000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14181c0a0
namespace f4m_14181c0a0 {
class hkgpConvexHull {
public:
    struct Triangle {
        char pad[0x28];
        hkUlong m_links[3];
    };
    int getPlaneIndex(const Triangle* t) const;
    const hkVector4f& getPlane(int i) const;
};

struct VertRef {
    hkUint16 m_idx;
    hkUint16 m_pad;
};

struct PairMetric {
    hkSimdFloat32 m_maxDist;
    hkSimdFloat32 m_minDist;

    __forceinline PairMetric() {
        m_maxDist.setZero();
        m_minDist = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

void FUN_14181c0a0(
    const hkgpConvexHull* hull,
    const hkgpConvexHull::Triangle* tri,
    const hkVector4f* verts,
    const VertRef* vertRefs,
    const int* planeOffsets,
    hkArray<hkUint32>& pairs,
    hkArray<PairMetric, hkContainerTempAllocator>& metrics)
{
    const hkgpConvexHull::Triangle* adj = (const hkgpConvexHull::Triangle*)(tri->m_links[0] & ~((hkUlong)3));
    if (hull->getPlaneIndex(tri) != hull->getPlaneIndex(adj)) {
        hkUint32 p0 = (hkUint32)hull->getPlaneIndex(tri);
        hkUint32 p1 = (hkUint32)hull->getPlaneIndex(adj);
        hkUint32 key = (p0 << 16) | (hkUint16)p1;
        if (pairs.indexOf(key) == -1) {
            pairs.pushBackUnchecked(key);
            PairMetric& m = metrics.expandOne();
            for (int i = planeOffsets[p0]; i < planeOffsets[p0 + 1]; ++i) {
                hkSimdFloat32 d = hull->getPlane(p1).dot4xyz1(verts[vertRefs[i].m_idx]);
                hkSimdFloat32 negD;
                negD.setZero();
                negD.sub(d);
                m.m_maxDist.setMax(m.m_maxDist, negD);
            }
        }
    }
}
}   // namespace f4m_14181c0a0

// @f4 0x14181c260
namespace f4m_14181c260 {
class hkgpConvexHull {
public:
    struct Triangle {
        char pad[0x28];
        hkUlong m_links[3];
    };
    int getPlaneIndex(const Triangle* t) const;
    const hkVector4f& getPlane(int i) const;
};

struct VertRef {
    hkUint16 m_idx;
    hkUint16 m_pad;
};

struct PairMetric {
    hkSimdFloat32 m_maxDist;
    hkSimdFloat32 m_minDist;

    __forceinline PairMetric() {
        m_maxDist.setZero();
        m_minDist = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

void FUN_14181c260(
    const hkgpConvexHull* hull,
    const hkgpConvexHull::Triangle* tri,
    const hkVector4f* verts,
    const VertRef* vertRefs,
    const int* planeOffsets,
    hkArray<hkUint32>& pairs,
    hkArray<PairMetric, hkContainerTempAllocator>& metrics)
{
    const hkgpConvexHull::Triangle* adj = (const hkgpConvexHull::Triangle*)(tri->m_links[1] & ~((hkUlong)3));
    if (hull->getPlaneIndex(tri) != hull->getPlaneIndex(adj)) {
        hkUint32 p0 = (hkUint32)hull->getPlaneIndex(tri);
        hkUint32 p1 = (hkUint32)hull->getPlaneIndex(adj);
        hkUint32 key = (p0 << 16) | (hkUint16)p1;
        if (pairs.indexOf(key) == -1) {
            pairs.pushBackUnchecked(key);
            PairMetric& m = metrics.expandOne();
            for (int i = planeOffsets[p0]; i < planeOffsets[p0 + 1]; ++i) {
                hkSimdFloat32 d = hull->getPlane(p1).dot4xyz1(verts[vertRefs[i].m_idx]);
                hkSimdFloat32 negD;
                negD.setZero();
                negD.sub(d);
                m.m_maxDist.setMax(m.m_maxDist, negD);
            }
        }
    }
}
}   // namespace f4m_14181c260

// @f4 0x14181c420
namespace f4m_14181c420 {
class hkgpConvexHull {
public:
    struct Triangle {
        char pad[0x28];
        hkUlong m_links[3];
    };
    int getPlaneIndex(const Triangle* t) const;
    const hkVector4f& getPlane(int i) const;
};

struct VertRef {
    hkUint16 m_idx;
    hkUint16 m_pad;
};

struct PairMetric {
    hkSimdFloat32 m_maxDist;
    hkSimdFloat32 m_minDist;

    __forceinline PairMetric() {
        m_maxDist.setZero();
        m_minDist = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

void FUN_14181c420(
    const hkgpConvexHull* hull,
    const hkgpConvexHull::Triangle* tri,
    const hkVector4f* verts,
    const VertRef* vertRefs,
    const int* planeOffsets,
    hkArray<hkUint32>& pairs,
    hkArray<PairMetric, hkContainerTempAllocator>& metrics)
{
    const hkgpConvexHull::Triangle* adj = (const hkgpConvexHull::Triangle*)(tri->m_links[2] & ~((hkUlong)3));
    if (hull->getPlaneIndex(tri) != hull->getPlaneIndex(adj)) {
        hkUint32 p0 = (hkUint32)hull->getPlaneIndex(tri);
        hkUint32 p1 = (hkUint32)hull->getPlaneIndex(adj);
        hkUint32 key = (p0 << 16) | (hkUint16)p1;
        if (pairs.indexOf(key) == -1) {
            pairs.pushBackUnchecked(key);
            PairMetric& m = metrics.expandOne();
            for (int i = planeOffsets[p0]; i < planeOffsets[p0 + 1]; ++i) {
                hkSimdFloat32 d = hull->getPlane(p1).dot4xyz1(verts[vertRefs[i].m_idx]);
                hkSimdFloat32 negD;
                negD.setZero();
                negD.sub(d);
                m.m_maxDist.setMax(m.m_maxDist, negD);
            }
        }
    }
}
}   // namespace f4m_14181c420
