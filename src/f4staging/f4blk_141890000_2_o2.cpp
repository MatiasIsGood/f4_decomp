// src/f4staging/f4blk_141890000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141892040
namespace f4m_141892040 {
float FUN_141891cc0(void* generator);

struct Vector4_141892040
{
    float x;
    float y;
    float z;
    float w;
};

void FUN_141892040(void* generator, Vector4_141892040* out)
{
    out->x = FUN_141891cc0(generator);
    out->y = FUN_141891cc0(generator);
    out->z = FUN_141891cc0(generator);
    out->w = FUN_141891cc0(generator);
}
}   // namespace f4m_141892040

// @f4 0x1418920a0
namespace f4m_1418920a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f
{
public:
    __m128 unknown000;
};

class hkPseudoRandomGenerator
{
public:
    void getRandomVector01(hkVector4f &result);
    void FUN_1418920a0(const hkVector4f &minimum, const hkVector4f &maximum, hkVector4f &result);
};

void hkPseudoRandomGenerator::FUN_1418920a0(const hkVector4f &minimum, const hkVector4f &maximum, hkVector4f &result)
{
    hkVector4f random;
    getRandomVector01(random);
    result.unknown000 = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(maximum.unknown000, minimum.unknown000), random.unknown000), minimum.unknown000);
}
}   // namespace f4m_1418920a0

// @f4 0x1418920f0
namespace f4m_1418920f0 {
extern const __m128 DAT_143828480;

struct hkVector4f
{
    __m128 m_quad;
};

class hkPseudoRandomGenerator
{
public:
    float getRandReal01();
    void getRandomPointInTriangle(hkVector4f const& A, hkVector4f const& B, hkVector4f const& C, hkVector4f& vecOut);
};

// src: PC_PDB_2019 0x1418920f0
void hkPseudoRandomGenerator::getRandomPointInTriangle(hkVector4f const& A, hkVector4f const& B, hkVector4f const& C, hkVector4f& vecOut)
{
    float first = getRandReal01();
    __m128 u = _mm_shuffle_ps(_mm_load_ss(&first), _mm_load_ss(&first), 0);
    float second = getRandReal01();
    __m128 v = _mm_shuffle_ps(_mm_load_ss(&second), _mm_load_ss(&second), 0);
    __m128 one = DAT_143828480;
    __m128 mask = _mm_cmplt_ps(one, _mm_add_ps(v, u));
    u = _mm_or_ps(_mm_and_ps(_mm_sub_ps(one, u), mask), _mm_andnot_ps(mask, u));
    v = _mm_or_ps(_mm_and_ps(_mm_sub_ps(one, v), mask), _mm_andnot_ps(mask, v));
    __m128 w = _mm_sub_ps(_mm_sub_ps(one, u), v);
    __m128 result = _mm_mul_ps(A.m_quad, w);
    result = _mm_add_ps(result, _mm_mul_ps(B.m_quad, u));
    result = _mm_add_ps(result, _mm_mul_ps(C.m_quad, v));
    vecOut.m_quad = result;
}
}   // namespace f4m_1418920f0

// @f4 0x141892240
namespace f4m_141892240 {
extern const float DAT_142c49180;   // 2.0f
extern const float DAT_142c48d60;   // 1.0f
class hkPseudoRandomGenerator {
public:
    float getRandReal01();
    float getRandReal11();
    unsigned m_seed;
    unsigned m_current;
};

// src: PC_PDB_2019 0x141892240
float hkPseudoRandomGenerator::getRandReal11() {
    return getRandReal01() * DAT_142c49180 - DAT_142c48d60;
}
}   // namespace f4m_141892240

// @f4 0x141892670
namespace f4m_141892670 {
class hkPlaneEquationUtil
{
public:
    struct IntersectionPoint
    {
        hkVector4f m_location;
        int m_planeA;
        int m_planeB;
        int m_planeC;
    };
    static hkResult findTriPlaneIntersectionPoint(
        const hkArray<hkVector4f, hkContainerHeapAllocator>& planeEquations,
        int planeAIndex, int planeBIndex, int planeCIndex,
        IntersectionPoint& intersectionPointOut);
};

// src: PC_PDB_2019 0x141892670
hkResult hkPlaneEquationUtil::findTriPlaneIntersectionPoint(
    const hkArray<hkVector4f, hkContainerHeapAllocator>& planeEquations,
    int planeAIndex, int planeBIndex, int planeCIndex,
    IntersectionPoint& intersectionPointOut)
{
    hkMatrix3f cofactors;
    cofactors.getColumn<0>().setCross(planeEquations[planeBIndex], planeEquations[planeCIndex]);
    cofactors.getColumn<1>().setCross(planeEquations[planeCIndex], planeEquations[planeAIndex]);
    cofactors.getColumn<2>().setCross(planeEquations[planeAIndex], planeEquations[planeBIndex]);

    const hkSimdFloat32 determinant = planeEquations[planeAIndex].dot<3>(cofactors.getColumn<0>());
    hkSimdFloat32 magnitude;
    magnitude.setAbs(determinant);
    const hkSimdFloat32 epsilon = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    if (!magnitude.isGreaterEqual(epsilon))
        return hkResult(HK_FAILURE);

    hkVector4f weights;
    weights.set(planeEquations[planeAIndex].getW(),
                planeEquations[planeBIndex].getW(),
                planeEquations[planeCIndex].getW(),
                hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    weights.setNeg<3>(weights);
    cofactors.multiplyVector(weights, intersectionPointOut.m_location);
    intersectionPointOut.m_location.mul(determinant.reciprocal());

    intersectionPointOut.m_planeA = planeAIndex;
    intersectionPointOut.m_planeB = planeBIndex;
    intersectionPointOut.m_planeC = planeCIndex;
    if (planeAIndex > planeBIndex) {
        intersectionPointOut.m_planeA = planeBIndex;
        intersectionPointOut.m_planeB = planeAIndex;
    }
    return hkResult(HK_SUCCESS);
}
}   // namespace f4m_141892670

// @f4 0x141892800
#pragma push_macro("g_vectorfConstants")
namespace f4m_141892800 {
#define g_vectorfConstants DAT_143828450

class hkPlaneEquationUtil {
  public:
    struct IntersectionPoint {
        hkVector4f m_location;
        int m_planeA, m_planeB, m_planeC;
    };
    static hkResult findTriPlaneIntersectionPoint(const hkArray<hkVector4f> &, int, int, int, IntersectionPoint &);
    static hkResult findPlanarIntersections(const hkVector4f &, const hkArray<hkVector4f> &, int, int,
                                            IntersectionPoint &, IntersectionPoint &);
};

// src: PC_PDB_2019 0x141892800
hkResult hkPlaneEquationUtil::findPlanarIntersections(const hkVector4f &intersectionLineDir,
        const hkArray<hkVector4f> &planeEquations, int planeAIndex, int planeBIndex,
        IntersectionPoint &upperPointOut, IntersectionPoint &lowerPointOut) {
    upperPointOut.m_planeC = upperPointOut.m_planeB = upperPointOut.m_planeA = -1;
    lowerPointOut.m_planeC = lowerPointOut.m_planeB = lowerPointOut.m_planeA = -1;
    bool initialized = false;
    for (int i = 0; i < planeEquations.getSize(); ++i) {
        if (i == planeAIndex || i == planeBIndex) continue;
        IntersectionPoint newPoint;
        if (findTriPlaneIntersectionPoint(planeEquations, planeAIndex, planeBIndex, i, newPoint) != HK_SUCCESS) continue;
        if (!initialized) {
            lowerPointOut.m_location.setAddMul(newPoint.m_location, intersectionLineDir, hkSimdFloat32::fromFloat(-100000.0f));
            upperPointOut.m_location.setNeg<4>(lowerPointOut.m_location);
            initialized = true;
        }
        hkVector4f delta;
        delta.setSub(lowerPointOut.m_location, newPoint.m_location);
        if (delta.dot<3>(planeEquations[i]) > -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())
            lowerPointOut = newPoint;
        delta.setSub(upperPointOut.m_location, newPoint.m_location);
        if (delta.dot<3>(planeEquations[i]) > -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())
            upperPointOut = newPoint;
    }
    if (upperPointOut.m_planeA == -1) {
        if (lowerPointOut.m_planeA != -1) {
            upperPointOut.m_planeA = lowerPointOut.m_planeA;
            upperPointOut.m_planeB = lowerPointOut.m_planeB;
            upperPointOut.m_planeC = lowerPointOut.m_planeC;
        } else {
            return HK_FAILURE;
        }
    }
    if (lowerPointOut.m_planeA == -1) {
        if (upperPointOut.m_planeA == -1) return HK_FAILURE;
        lowerPointOut.m_planeA = upperPointOut.m_planeA;
        lowerPointOut.m_planeB = upperPointOut.m_planeB;
        lowerPointOut.m_planeC = upperPointOut.m_planeC;
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141892800
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141892a40
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141892a40 {
#define hkSse_floatTwo DAT_142db9e90
#define g_vectorfConstants DAT_143828450

class hkPlaneEquationUtil {
public:
  struct IntersectionPoint {
    hkVector4f m_location;
    int m_planeA, m_planeB, m_planeC;
    IntersectionPoint() {}
    IntersectionPoint(const IntersectionPoint &p) {
      const float *src = reinterpret_cast<const float *>(&p);
      float *dst = reinterpret_cast<float *>(this);
      const hkQuadFloat32 location = _mm_load_ps(src);
      const hkQuadFloat32 indices = _mm_load_ps(src + 4);
      _mm_store_ps(dst, location);
      _mm_store_ps(dst + 4, indices);
    }
  };
  static hkResult findTriPlaneIntersectionPoint(const hkArray<hkVector4f> &,
                                                int, int, int,
                                                IntersectionPoint &);
  static hkBool isNextIntersectionPoint(const hkVector4f &,
                                        const hkArray<hkVector4f> &, int, int,
                                        hkVector4f &,
                                        hkArray<IntersectionPoint> &);
};

// src: PC_PDB_2019 0x141892a40
hkBool hkPlaneEquationUtil::isNextIntersectionPoint(
    const hkVector4f &intersectionLineDir,
    const hkArray<hkVector4f> &planeEquations, int planeAIndex, int planeBIndex,
    hkVector4f &vertex, hkArray<IntersectionPoint> &pointsOut) {
  bool found = false;
  hkSimdFloat32 closest = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  for (int i = 0; i < planeEquations.getSize(); ++i) {
    if (i == planeAIndex || i == planeBIndex)
      continue;
    hkSimdFloat32 dot = intersectionLineDir.dot<3>(planeEquations[i]);
    if (dot.isGreater(hkSimdFloat32::fromFloat(1e-8f))) {
      vertex.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
      hkSimdFloat32 absDot;
      absDot.setAbs(dot);
      hkSimdFloat32 t = planeEquations[i].dot<4>(vertex);
      t = -t;
      t.div(absDot);
      hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(0.0001f);
      if (t.isLess(closest + tolerance)) {
        IntersectionPoint p;
        if (findTriPlaneIntersectionPoint(planeEquations, planeAIndex,
                                          planeBIndex, i, p) == HK_SUCCESS) {
          found = true;
          hkSimdFloat32 difference;
          difference.setAbs(t - closest);
          if (difference.isLess(tolerance)) {
            pointsOut.pushBack(p);
          } else {
            pointsOut.clear();
            pointsOut.pushBack(p);
            closest = t;
          }
        }
      }
    }
  }
  return found;
}
}   // namespace f4m_141892a40
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141892cd0
namespace f4m_141892cd0 {
class hkVector4fComparison {
public:
    __m128 m_mask;
};

class hkSimdFloat32 {
public:
    hkVector4fComparison greaterZero() const
    {
        hkVector4fComparison c;
        c.m_mask = _mm_cmpgt_ps(m_real, _mm_setzero_ps());
        return c;
    }

    __m128 m_real;
};

class hkVector4f {
public:
    void setCross(const hkVector4f& v1, const hkVector4f& v2)
    {
        const __m128 cross0 = _mm_mul_ps(v1.m_quad, _mm_shuffle_ps(v2.m_quad, v2.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 cross1 = _mm_mul_ps(v2.m_quad, _mm_shuffle_ps(v1.m_quad, v1.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        m_quad = _mm_shuffle_ps(diff, diff, _MM_SHUFFLE(3, 0, 2, 1));
    }

    hkSimdFloat32 dot3(const hkVector4f& a) const
    {
        const __m128 x2 = _mm_mul_ps(m_quad, a.m_quad);
        hkSimdFloat32 r;
        r.m_real = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(0, 0, 0, 0)), _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 1, 1, 1))), _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(2, 2, 2, 2)));
        return r;
    }

    void setFlipSign(const hkVector4f& v, const hkVector4fComparison& mask)
    {
        const __m128i maskS = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(mask.m_mask), 31), 31);
        m_quad = _mm_xor_ps(v.m_quad, _mm_castsi128_ps(maskS));
    }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template <typename T>
class hkArrayBase {
public:
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
};

class hkPlaneEquationUtil {
public:
    static void calculateIntersectionLine(const hkArray<hkVector4f, hkContainerHeapAllocator>& planeEquations, int planeAIndex, int planeBIndex, int planeCIndex, hkVector4f& intersectionLineDir);
};

// src: PC_PDB_2019 0x141892cd0
void hkPlaneEquationUtil::calculateIntersectionLine(const hkArray<hkVector4f, hkContainerHeapAllocator>& planeEquations, int planeAIndex, int planeBIndex, int planeCIndex, hkVector4f& intersectionLineDir)
{
    intersectionLineDir.setCross(planeEquations[planeAIndex], planeEquations[planeBIndex]);
    const hkSimdFloat32 d = intersectionLineDir.dot3(planeEquations[planeCIndex]);
    intersectionLineDir.setFlipSign(intersectionLineDir, d.greaterZero());
}
}   // namespace f4m_141892cd0

// @f4 0x141892fd0
namespace f4m_141892fd0 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

// src: PC_PDB_2019 0x141892fd0
class hkPlaneEquationUtil
{
private:
    static void weldXsortedVertices(float weldTolerance,
        hkArray<hkVector4f, hkContainerHeapAllocator>& verts, int& numVertices);
};

static inline __m128 DistanceSum_141892fd0(__m128 a, __m128 b)
{
    __m128 diff = _mm_sub_ps(a, b);
    __m128 squared = _mm_mul_ps(diff, diff);
    __m128 lane1 = _mm_shuffle_ps(squared, squared, 0x55);
    __m128 lane0 = _mm_shuffle_ps(squared, squared, 0x00);
    squared = _mm_shuffle_ps(squared, squared, 0xaa);
    __m128 sum = _mm_add_ps(lane1, lane0);
    return _mm_add_ps(sum, squared);
}

// src: PC_PDB_2019 0x141892fd0
void hkPlaneEquationUtil::weldXsortedVertices(float weldTolerance,
    hkArray<hkVector4f, hkContainerHeapAllocator>& verts, int& numVertices)
{
    hkVector4f* cur;
    hkVector4f* dest;
    hkVector4f* prev;
    hkVector4f* scan;
    hkVector4f* target;
    int remaining;
    int inner;
    __m128 tol;
    __m128 xTolPacked;
    __m128 currVec;
    __m128 scanVec;
    __m128 refVec;
    __m128 minX;
    __m128 scanX;
    __m128 dist;
    __m128 copiedValue;
    int newCount;
    int capacity;
    int doubled;
    int needed;
    float scratchForTolerance;


    remaining = verts.getSize() - 1;
    cur = verts.begin();
    tol = _mm_load_ss(&weldTolerance);
    tol = _mm_shuffle_ps(tol, tol, 0);
    dest = cur;
    if (remaining < 0)
        goto finish;

    prev = cur - 1;

loopTop:
    scan = prev;
    if (prev < verts.begin())
        goto copyVertex;
    currVec = cur->m_quad;
    scratchForTolerance = 0.01f;
    xTolPacked = _mm_load_ss(&scratchForTolerance);
    minX = _mm_sub_ps(_mm_shuffle_ps(currVec, currVec, 0),
                      _mm_shuffle_ps(xTolPacked, xTolPacked, 0));

checkScan:
    scanVec = scan->m_quad;
    scanX = _mm_shuffle_ps(scanVec, scanVec, 0);
    if (_mm_ucomilt_ss(scanX, minX))
        goto copyVertex;
    dist = DistanceSum_141892fd0(scanVec, currVec);
    if (_mm_ucomilt_ss(dist, tol))
        goto secondLoop;
    scan = scan - 1;
    if (scan >= verts.begin())
        goto checkScan;

copyVertex:
    copiedValue = cur->m_quad;
    target = dest;
    dest = dest + 1;
    target->m_quad = copiedValue;
    prev = prev + 1;
    cur = cur + 1;
    remaining = remaining - 1;
    if (remaining >= 0)
        goto loopTop;
    goto finish;

secondLoop:
    inner = remaining - 1;
    if (inner < 0)
        goto skipVertex;
    refVec = scan->m_quad;

scanLoop:
    dist = DistanceSum_141892fd0(refVec, (cur + 1)->m_quad);
    if (!_mm_ucomilt_ss(dist, tol))
        goto skipVertex;
    cur = cur + 1;
    remaining = remaining - 1;
    inner = inner - 1;
    if (inner >= 0)
        goto scanLoop;

skipVertex:
    cur = cur + 1;
    remaining = remaining - 1;
    if (remaining >= 0)
        goto loopTop;

finish:
    newCount = static_cast<int>(dest - verts.begin());
    numVertices = newCount;
    capacity = verts.getCapacity();
    if (capacity < newCount)
    {
        doubled = capacity + capacity;
        needed = newCount;
        if (newCount < doubled)
            needed = doubled;
        hkArrayUtil::_reserve(DAT_14382a4d0, &verts, needed, 16);
    }
    verts.setSizeUnchecked(newCount);
}
}   // namespace f4m_141892fd0
