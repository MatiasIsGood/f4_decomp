// src/f4staging/f4blk_141810000_2_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141812380
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141812380 {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS

static __forceinline bool chord(const hkVector4f &sphere, const hkVector4f &origin,
                                const hkVector4f &direction, hkSimdFloat32 &low, hkSimdFloat32 &high) {
    hkVector4f offset;
    offset.setSub(origin, sphere);
    const hkSimdFloat32 t = -offset.dot<3>(direction);
    hkVector4f radial;
    radial.setAddMul(offset, direction, t);
    const hkSimdFloat32 radius = sphere.getComponent<3>();
    hkSimdFloat32 disc;
    disc.setSub(radius * radius, radial.lengthSquared<3>());
    if (disc.isLess(hkSimdFloat32::convert(_mm_setzero_ps())))
        return false;
    const hkSimdFloat32 half = disc.sqrt();
    low = t - half;
    high = t + half;
    return true;
}

class hkSphere {
  public:
    hkVector4f m_pos;
};

// @f4-second-body 0x14181b900
static bool FUN_14181b900(const hkSphere &sphereA, const hkVector4f &normalA, const hkSphere &sphereB,
                          const hkVector4f &normalB) {
    const hkSimdFloat32 zero = hkSimdFloat32::convert(_mm_setzero_ps());
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    const hkSimdFloat32 cosAngle = zero - normalA.dot<3>(normalB);
    const hkSimdFloat32 det = one - cosAngle * cosAngle;
    if (!det.isGreater(zero))
        return false;

    hkSimdFloat32 invDet;
    invDet.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(det);
    const hkSimdFloat32 planeA = sphereA.m_pos.dot<3>(normalA);
    const hkSimdFloat32 planeB = sphereB.m_pos.dot<3>(normalB);
    hkVector4f origin;
    origin.setMul(normalA, planeA + cosAngle * planeB);
    origin.addMul(normalB, planeB + cosAngle * planeA);

    hkVector4f direction;
    direction.setCross(normalA, normalB);
    direction.mul(invDet.sqrt());
    origin.mul(invDet);

    hkSimdFloat32 loA, hiA, loB, hiB;
    if (chord(sphereA.m_pos, origin, direction, loA, hiA) &&
        chord(sphereB.m_pos, origin, direction, loB, hiB))
        return !(loA > hiB || loB > hiA);
    return false;
}

class hkgpConvexHull : public hkReferencedObject {
  public:
    struct BuildConfig;
    int build(const hkVector4f *points, int numPoints, const BuildConfig &config);
    int buildFromDiscs(const hkVector4f *planes, hkSphere *boundingSpheres, int numPlanes,
                       const BuildConfig &config);
};

static __forceinline bool insideHull(const hkVector4f *planes, int numPlanes, int i, int j, int k,
                                     const hkVector4f &point, hkSimdFloat32 tolerance) {
    int p = 0;
    for (; p < i; ++p)
        if (planes[p].dot4xyz1(point).isGreater(tolerance))
            return false;
    for (++p; p < j; ++p)
        if (planes[p].dot4xyz1(point).isGreater(tolerance))
            return false;
    for (++p; p < k; ++p)
        if (planes[p].dot4xyz1(point).isGreater(tolerance))
            return false;
    for (++p; p < numPlanes; ++p)
        if (planes[p].dot4xyz1(point).isGreater(tolerance))
            return false;
    return true;
}

static __forceinline bool intersect(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c,
                                    const hkVector4f &bc, const hkVector4f &ca, const hkVector4f &ab,
                                    hkVector4f &point) {
    const hkSimdFloat32 det = ab.dot<3>(c);
    hkSimdFloat32 magnitude;
    magnitude.setAbs(det);
    if (magnitude.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        const hkSimdFloat32 inv = -det.reciprocal();
        point.setMul(a.getComponent<3>(), bc);
        point.addMul(b.getComponent<3>(), ca);
        point.addMul(c.getComponent<3>(), ab);
        point.mul(inv);

        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x141812380
int hkgpConvexHull::buildFromDiscs(const hkVector4f *planes, hkSphere *boundingSpheres, int numPlanes,
                                   const BuildConfig &config) {
    const int numPairs = numPlanes * (numPlanes - 1) / 2;
    hkArray<int, hkContainerTempAllocator> indices(numPairs);
    hkArray<hkVector4f, hkContainerTempAllocator> crossProducts;
    crossProducts.reserve(numPairs);
    int pair = 0;
    for (int i = 0; i < numPlanes; ++i) {
        for (int j = i + 1; j < numPlanes; ++pair, ++j) {
            if (FUN_14181b900(boundingSpheres[i], planes[i], boundingSpheres[j], planes[j])) {
                indices[pair] = crossProducts.getSize();
                crossProducts.expandOne().setCross(planes[i], planes[j]);
            } else {
                indices[pair] = -1;
            }
        }
    }

    hkArray<hkVector4f, hkContainerTempAllocator> points;
    points.reserve(3 * crossProducts.getSize());
    const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(1e-5f);
    // Store one entry per unordered pair in the upper triangle.
    const int width = 2 * numPlanes - 3;
    for (int i = 0; i < numPlanes; ++i) {
        const int rowI = i * (width - i) / 2 - 1;
        for (int j = i + 1; j < numPlanes; ++j) {
            const int ij = indices[rowI + j];
            if (ij < 0)
                continue;
            const int rowJ = j * (width - j) / 2 - 1;
            for (int k = j + 1; k < numPlanes; ++k) {
                const int jk = indices[rowJ + k];
                const int ik = indices[rowI + k];
                if (jk < 0 || ik < 0)
                    continue;

                hkVector4f ki;
                ki.setNeg<3>(crossProducts[ik]);
                hkVector4f point;
                if (intersect(planes[i], planes[j], planes[k], crossProducts[jk], ki, crossProducts[ij],
                              point)) {
                    if (insideHull(planes, numPlanes, i, j, k, point, tolerance))
                        points.pushBack(point);
                }
            }
        }
    }
    return points.getSize() > 3 ? build(points.begin(), points.getSize(), config) : -1;
}
}   // namespace f4m_141812380
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
