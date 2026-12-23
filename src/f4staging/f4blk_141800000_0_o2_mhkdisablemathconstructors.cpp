// src/f4staging/f4blk_141800000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418005e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418005e0 {
// src: hkcdConvexPenetrationUtil::case0To1 rebuilt from the listing, PDB layouts and PDB inline records (no SDK source for this function)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdConvexPenetrationUtil::case0To1 (0x1418005e0, 461 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?case0To1@hkcdConvexPenetrationUtil@@IEAA?AVhkBool@@AEAUGetClosestPointOutput@hkcdGsk@@@Z
// signature:  protected: class hkBool __cdecl hkcdConvexPenetrationUtil::case0To1(struct hkcdGsk::GetClosestPointOutput &)
// params:     hkcdGsk::GetClosestPointOutput & output
// locals:     goodInitialDirection, p, dist  (names only: the PDB facts carry no local types)
// inlined:    setNeg, lengthSquared, operator<=, addPointToSimplex, setConstant, isLessEqual, {ctor}, operator=, normalize, length
// callee:     0x141946f00 hkcdConvexPenetrationUtil::getPointForSimplex
// lines:      32 statement groups from the dev PDB line table (1.10.155 rva 0x18005d0, relocations only)
//   +0x00..+0x0c hkcdconvexpenetrationutil.h:129  3 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x0d..+0x13 hkcdconvexpenetrationutil.h:131  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x14..+0x18 hkcdconvexpenetrationutil.h:132  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x19..+0x23 hkcdconvexpenetrationutil.h:131  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x24..+0x26 hkcdconvexpenetrationutil.h:129  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x27..+0x2b hkcdconvexpenetrationutil.h:132  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x2c..+0x31 hkcdconvexpenetrationutil.h:129  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x32..+0x34 hkcdconvexpenetrationutil.h:131  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x35..+0x3c hkcdconvexpenetrationutil.h:132  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x3d..+0x43 hkcdconvexpenetrationutil.h:131  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x44..+0x48 hkcdconvexpenetrationutil.h:132  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x49..+0x59 hkcdconvexpenetrationutil.h:131  5 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x5a..+0x5f hkcdconvexpenetrationutil.h:136  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x60..+0x6b hkcdconvexpenetrationutil.h:140  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x6c..+0x7a hkcdconvexpenetrationutil.h:146  3 ins  calls ?getPointForSimplex@hkcdConvexPenetrationUtil@@QEAAXAEBVhkVe  INLINED from hkcdconvexpenetrationutil.h
//   +0x7b..+0xa7 hkcdconvexpenetrationutil.h:147  9 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0xa8..+0xae hkcdconvexpenetrationutil.h:152  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0xaf..+0xb8 hkcdconvexpenetrationutil.h:147  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0xb9..+0xe8 hkcdconvexpenetrationutil.h:152  12 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0xe9..+0xeb hkcdconvexpenetrationutil.h:155  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0xec..+0xfb hkcdconvexpenetrationutil.h:157  3 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0xfc..+0xfe hkcdconvexpenetrationutil.h:160  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0xff..+0x142 hkcdconvexpenetrationutil.h:155  18 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x143..+0x14b hkcdconvexpenetrationutil.h:156  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x14c..+0x154 hkcdconvexpenetrationutil.h:155  3 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x155..+0x19b hkcdconvexpenetrationutil.h:157  18 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x19c..+0x1a3 hkcdconvexpenetrationutil.h:159  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x1a4..+0x1af hkcdconvexpenetrationutil.h:157  4 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x1b0..+0x1b3 hkcdconvexpenetrationutil.h:158  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x1b4..+0x1b5 hkcdconvexpenetrationutil.h:160  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x1b6..+0x1bb hkcdconvexpenetrationutil.h:164  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x1bc..+0x1cc hkcdconvexpenetrationutil.h:167  4 ins  INLINED from hkcdconvexpenetrationutil.h
//   statement order: 129 131 132 131 129 132 129 131 132 131 132 131 136 140 146 147 152 147 152 155 157 160 155 156 155 157 159 157 158 160 164 167
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdGskImpl.obj  (module hkcdGskImpl.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/Algorithms/Gsk/hkcdGskImpl.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/gsk/hkcdconvexpenetrationutil.h:32
// types:      9 defined here, 0 forward-declared, 1 enums
// enums:      hkcdWingedEdge::Triangle::TriangleState (no class record: taken as enums, 4 bytes; enumerators not in the facts)

// Every field below is at its PDB offset; the checks at the end generate no code.

#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkcdConvexPenetrationUtil;
namespace hkcdGsk {
    struct GetClosestPointOutput;
}
class hkcdGskBase;
class hkcdVertex;
class hkcdWingedEdge;
// havok/source/geometry/internal/types/hkcdvertex.h:14  (size 0x10)
class hkcdVertex : public hkVector4f
{
public:
};
// Havok/geometry/internal/algorithms/gsk/hkcdgskimpl.h:35  (size 0xc0)
class hkcdGskBase
{
public:
    class ShapeInterface;
    // Havok/geometry/internal/algorithms/gsk/hkcdgskimpl.h:82  (size 0x8)
    class ShapeInterface
    {
    public:
        virtual ~ShapeInterface();   // the vptr at 0 (declared only)
    };
    hkVector4f m_checkTriangleDots;   // 0x0
    hkPadSpu<int> m_lastDimB;   // 0x10
    hkcdVertex m_verticesA[4];   // 0x20
    hkcdVertex m_verticesBinA[4];   // 0x60
    hkVector4f m_support;   // 0xa0
    hkVector4f m_closestPointOnEdgeA;   // 0xb0
};
// Havok/geometry/internal/types/hkcdwingededge.h:29  (size 0x4300)
class hkcdWingedEdge
{
public:
    struct Edge;
    struct Triangle;
    struct Vertex;
    // Havok/geometry/internal/types/hkcdwingededge.h:67  (size 0x40)
    struct Vertex
    {
        hkVector4f m_position;   // 0x0
        hkcdVertex m_pointAinA;   // 0x10
        hkcdVertex m_pointBinX;   // 0x20
        hkPadSpu<hkcdWingedEdge::Edge *> m_referee;   // 0x30
    };
    // Havok/geometry/internal/types/hkcdwingededge.h:77  (size 0x20)
    struct Edge
    {
        hkcdWingedEdge::Vertex* m_vertex;   // 0x0
        hkcdWingedEdge::Edge* m_next;   // 0x8
        hkcdWingedEdge::Edge* m_neighbour;   // 0x10
        hkcdWingedEdge::Triangle* m_triangle;   // 0x18
    };
    // Havok/geometry/internal/types/hkcdwingededge.h:89  (size 0x80)
    struct Triangle
    {
        enum TriangleState {};   // enumerators are not in the PDB facts
        hkVector4f m_normal;   // 0x0
        hkcdWingedEdge::Edge m_edge[3];   // 0x10
        float m_distanceToOrigin;   // 0x70
        hkcdWingedEdge::Triangle::TriangleState m_state;   // 0x74
    };
    hkPadSpu<float> m_toleranceBorder;   // 0x0
    hkPadSpu<float> m_previousMinimumDistance;   // 0x4
    hkPadSpu<int> m_numVertices;   // 0x8
    hkPadSpu<int> m_numFreeTriangle;   // 0xc
    hkPadSpu<int> m_numTriangles;   // 0x10
    hkcdWingedEdge::Vertex m_vertex[55];   // 0x20
    hkcdWingedEdge::Triangle* m_freeTriangle[100];   // 0xde0
    hkcdWingedEdge::Triangle m_triangles[100];   // 0x1100
};
// Havok/geometry/internal/algorithms/gsk/hkcdconvexpenetrationutil.h:32  (size 0xb0)
class hkcdConvexPenetrationUtil
{
public:
protected:
    hkBool case0To1(hkcdGsk::GetClosestPointOutput & output);   // the target
public:
    void getPointForSimplex(hkVector4f const & direction, hkcdWingedEdge::Vertex * __restrict result);   // callee 0x141946f00
    hkTransformf m_aTb;   // 0x0
    hkVector4f m_epsTol;   // 0x40
    hkPadSpu<hkcdGskBase::ShapeInterface const *> m_shapeInterface;   // 0x50
    hkSimdFloat32 m_epsTolSqrd;   // 0x60
    hkPadSpu<void const *> m_shapeA;   // 0x70
    hkPadSpu<void const *> m_shapeB;   // 0x78
    hkPadSpu<int> m_backupTries;   // 0x80
    hkPadSpu<hkcdVertex *> m_pointsAinA;   // 0x88
    hkPadSpu<hkcdVertex *> m_pointsBinA;   // 0x90
    hkPadSpu<hkVector4f *> m_simplex;   // 0x98
    hkPadSpu<int> m_simplexSize;   // 0xa0
};
namespace hkcdGsk {
    // havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h:74  (size 0x30)
    struct GetClosestPointOutput
    {
        hkSimdFloat32 m_distance;   // 0x0
        hkVector4f m_normalInA;   // 0x10
        hkVector4f m_pointAinA;   // 0x20
    };
}

// src: rebuilt from the listing and PDB layouts
hkBool hkcdConvexPenetrationUtil::case0To1(hkcdGsk::GetClosestPointOutput& output)
{
    const hkSimdFloat32 tl2 = m_aTb.getTranslation().lengthSquared<3>();
    hkVector4f goodInitialDirection; goodInitialDirection.setNeg<4>(m_aTb.getTranslation());
    if (tl2 <= m_epsTolSqrd)
    {
        goodInitialDirection.setConstant<HK_QUADREAL_0100>();
    }
    hkcdWingedEdge::Vertex p;
    getPointForSimplex(goodInitialDirection, &p);
    m_simplex[0] = p.m_position;
    m_pointsAinA[0] = p.m_pointAinA;
    m_pointsBinA[0] = p.m_pointBinX;
    m_simplexSize = 1;
    if (m_simplex[0].lengthSquared<3>() <= m_epsTolSqrd)
    {
        hkSimdFloat32 dist = m_simplex[0].length<3>();
        output.m_pointAinA = p.m_pointAinA;
        goodInitialDirection.normalize<3>();
        output.m_normalInA = goodInitialDirection;
        output.m_distance = dist;
        return hkBool(true);
    }
    return hkBool(false);
}
// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
}   // namespace f4m_1418005e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141800bc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141800bc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdVertex : public hkVector4f {};

class hkcdWingedEdge {
public:
  struct Vertex;
  struct Triangle;
  struct Edge {
    Vertex *m_vertex;
    Edge *m_next;
    Edge *m_neighbour;
    Triangle *m_triangle;
  };
  struct Vertex {
    hkVector4f m_position;
    hkcdVertex m_pointAinA, m_pointBinX;
    hkPadSpu<Edge *> m_referee;
  };
  struct Triangle {
    hkVector4f m_normal;
    Edge m_edge[3];
    float m_distanceToOrigin;
    int m_state;
  };
  hkPadSpu<float> m_toleranceBorder, m_previousMinimumDistance;
  hkPadSpu<int> m_numVertices, m_numFreeTriangle, m_numTriangles;
  Vertex m_vertex[55];
  Triangle *m_freeTriangle[100];
  Triangle m_triangles[100];
};
namespace hkcdGsk {
struct GetClosestPointOutput {
  hkSimdFloat32 m_distance;
  hkVector4f m_normalInA, m_pointAinA;
};
} // namespace hkcdGsk
namespace hkcdGskBase {
struct ShapeInterface;
}
class hkcdConvexPenetrationUtil {
  hkTransformf m_aTb;
  hkVector4f m_epsTol;
  hkPadSpu<const hkcdGskBase::ShapeInterface *> m_shapeInterface;
  hkSimdFloat32 m_epsTolSqrd;
  hkPadSpu<const void *> m_shapeA, m_shapeB;
  hkPadSpu<int> m_backupTries;
  hkPadSpu<hkcdVertex *> m_pointsAinA, m_pointsBinA;
  hkPadSpu<hkVector4f *> m_simplex;
  hkPadSpu<int> m_simplexSize;
  // The point result is independent of the interleaved simplex writes.
  void
  convertResultToFeature(hkcdWingedEdge &, hkcdWingedEdge::Triangle *,
                         hkcdGsk::GetClosestPointOutput *__restrict output);
};

static __forceinline void calcBarycentricCoordinatesNonDegenerate(
    const hkVector4f &a, const hkVector4f &b, const hkVector4f &c,
    const hkVector4f &point, hkVector4f &lambda) {
  hkVector4f ab, ac, n, pa, pb, pc, na, nb, nc;
  ac.setSub(c, a);
  ab.setSub(b, a);
  n.setCross(ab, ac);
  pa.setSub(a, point);
  pb.setSub(b, point);
  pc.setSub(c, point);
  hkVector4Util::cross_3vs1(pb, pc, pa, n, nb, nc, na);
  hkVector4f dots;
  hkVector4Util::dot3_3vs3(pb, nc, pc, na, pa, nb, dots);
  hkSimdFloat32 total =
      dots.getComponent<0>() + dots.getComponent<1>() + dots.getComponent<2>();
  hkSimdFloat32 inv;
  inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(total);
  lambda.setMul(dots, inv);
}

// src: PC_PDB_2019 0x141800bc0
void hkcdConvexPenetrationUtil::convertResultToFeature(
    hkcdWingedEdge &polytope, hkcdWingedEdge::Triangle *nearestTriangle,
    hkcdGsk::GetClosestPointOutput *__restrict output) {
  const hkVector4f pos2 = nearestTriangle->m_edge[2].m_vertex->m_position;
  const hkcdWingedEdge::Vertex *v1 = nearestTriangle->m_edge[1].m_vertex;
  const hkcdWingedEdge::Vertex *v2 = nearestTriangle->m_edge[2].m_vertex;
  const hkcdWingedEdge::Vertex *v0 = nearestTriangle->m_edge[0].m_vertex;

  hkVector4f lambda;
  calcBarycentricCoordinatesNonDegenerate(
      v0->m_position, v1->m_position, pos2,
      hkVector4f::getConstant<HK_QUADREAL_0>(), lambda);

  if (lambda.lessZero().anyIsSet<hkVector4ComparisonMask::MASK_XYZ>()) {
    hkSimdFloat32 bestDistance =
        hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
    hkcdWingedEdge::Triangle *face = polytope.m_triangles;
    for (int i = polytope.m_numTriangles; --i >= 0; ++face) {
      hkcdWingedEdge::Triangle &t = *face;
      const hkVector4f &v0 = t.m_edge[0].m_vertex->m_position;
      const hkVector4f &v1 = t.m_edge[1].m_vertex->m_position;
      const hkVector4f &v2 = t.m_edge[2].m_vertex->m_position;
      hkSimdFloat32 distance = hkSimdFloat32::fromFloat(t.m_distanceToOrigin);
      hkVector4f edge0, edge1, edge2, vN, nPAB, nPBC, nPCA;
      edge0.setSub(v1, v0);
      edge1.setSub(v2, v1);
      edge2.setSub(v0, v2);
      vN.setCross(edge0, edge1);
      hkVector4Util::cross_3vs1(edge0, edge1, edge2, vN, nPAB, nPBC, nPCA);
      nPAB.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
      nPBC.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
      nPCA.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();

      hkVector4f projAB;
      projAB.setMul(nPAB, v0);
      hkVector4f projBC;
      projBC.setMul(nPBC, v1);
      hkSimdFloat32 mind, md2;
      mind.setMin(projAB.horizontalAdd<3>(), projBC.horizontalAdd<3>());
      md2.setMin(nPCA.dot<3>(v2), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
      mind.setMin(mind, md2);
      hkSimdFloat32 newDistance = mind - distance;
      if (newDistance > bestDistance) {
        nearestTriangle = &t;
        bestDistance = newDistance;
      }
    }
    v1 = nearestTriangle->m_edge[1].m_vertex;
    v2 = nearestTriangle->m_edge[2].m_vertex;
    v0 = nearestTriangle->m_edge[0].m_vertex;
    calcBarycentricCoordinatesNonDegenerate(
        v0->m_position, v1->m_position, v2->m_position,
        hkVector4f::getConstant<HK_QUADREAL_0>(), lambda);
  }

  // The first vertex stays live across the simplex size update.
  hkcdConvexPenetrationUtil *__restrict solver = this;
  hkcdVertex *pointsA = solver->m_pointsAinA;
  hkcdVertex *pointsB = solver->m_pointsBinA;

  solver->m_simplexSize = 3;
  hkVector4f sum;
  sum.setMul(v0->m_pointAinA, lambda.getComponent<0>());
  sum.addMul(lambda.getComponent<1>(), v1->m_pointAinA);
  sum.addMul(lambda.getComponent<2>(), v2->m_pointAinA);
  output->m_pointAinA = sum;

  pointsA[0] = v0->m_pointAinA;
  pointsB[0] = v0->m_pointBinX;
  pointsA[1] = v1->m_pointAinA;
  pointsB[1] = v1->m_pointBinX;
  pointsA[2] = v2->m_pointAinA;
  pointsB[2] = v2->m_pointBinX;

  output->m_normalInA.setNeg<4>(nearestTriangle->m_normal);
  hkSimdFloat32 negDistance;
  negDistance.load<1>(&nearestTriangle->m_distanceToOrigin);
  output->m_distance = -negDistance;
}
}   // namespace f4m_141800bc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
