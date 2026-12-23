// src/f4staging/f4blk_1408c0000_c_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1408cc960
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408cc960 {
// CombatMathUtilities::UpdateClosestPoint: closest point of a 2-, 3- or 4-point simplex to the origin.
// For a tetrahedron it builds the four face planes, keeps the face closest to the origin, writes that
// closest point out and removes the opposite vertex from the simplex; it reports true when the origin
// lies inside (no face found). The triangle and segment cases write the closest point and report false.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;
};

template <unsigned int N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *data() { return ExtendedBuffer.allocator.uiUsingInternalBuffer ? reinterpret_cast<T *>(ExtendedBuffer.allocator.Buffer.local) : reinterpret_cast<T *>(ExtendedBuffer.allocator.Buffer.heap); }
  T &operator[](const unsigned int &i) { return data()[i]; } // Q14: stand-in accessor, index by const reference
  // Q14: stand-in remove of one element (the engine's inline body is not in the shared headers)
  void RemoveAt(unsigned int auiIndex) {
    if (size == 1) {
      if (data())
        size = 0;
    } else {
      unsigned int uiCount = size - auiIndex - 1;
      MoveItems(data(), auiIndex, auiIndex + 1, uiCount, sizeof(T));
      --size;
    }
  }
};

template <class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
// Plane, Triangle and LineSegment member names are this stand-in's, inferred from use (offsets only
// are the game's); the types, the constructor signatures and the function names are the PDB's.
class Plane {
public:
  // Q14: body written to the behaviour of the kept copy of this constructor (copy, Unitize, then the plane constant)
  Plane(const NiPoint3 &arPoint, const NiPoint3 &arNormal) : Normal(arNormal) {
    Normal.Unitize();
    fConstant = arPoint.Dot(Normal);
  }
  NiPoint3 Normal;
  float fConstant;
};
class Triangle {
public:
  // Q14: stand-in constructor (no kept copy in the map), copies the three corners
  Triangle(const NiPoint3 &arA, const NiPoint3 &arB, const NiPoint3 &arC) {
    Points[0] = arA;
    Points[1] = arB;
    Points[2] = arC;
  }
  NiPoint3 Points[3];
};
class LineSegment {
public:
  // Q14: stand-in constructor (no kept copy in the map): start, direction and squared length
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd) : Start(arStart), Direction(arEnd - arStart) {
    fLengthSquared = Direction.Dot(Direction);
  }
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};

// Q14: sibling body from the same TU (CombatMathUtilities.cpp); gives MSVC the intra-TU mod/ref summary used when compiling UpdateClosestPoint
// @f4-second-body 0x1408c85f0
void CalculateClosestPoint(const Triangle &arTriangle, const NiPoint3 &arPoint, NiPoint3 &arClosestPoint) {
  NiPoint3 ab = arTriangle.Points[1] - arTriangle.Points[0];
  NiPoint3 ac = arTriangle.Points[2] - arTriangle.Points[0];
  NiPoint3 ap = arPoint - arTriangle.Points[0];
  float d1 = ab.Dot(ap);
  float d2 = ac.Dot(ap);
  if (d1 <= 0.0f && d2 <= 0.0f) { arClosestPoint = arTriangle.Points[0]; return; }
  NiPoint3 bp = arPoint - arTriangle.Points[1];
  float d3 = ab.Dot(bp);
  float d4 = ac.Dot(bp);
  if (d3 >= 0.0f && d4 <= d3) { arClosestPoint = arTriangle.Points[1]; return; }
  float vc = d1 * d4 - d3 * d2;
  if (vc <= 0.0f && d1 >= 0.0f && d3 <= 0.0f) { float v = d1 / (d1 - d3); arClosestPoint = arTriangle.Points[0] + ab * v; return; }
  NiPoint3 cp = arPoint - arTriangle.Points[2];
  float d5 = ab.Dot(cp);
  float d6 = ac.Dot(cp);
  if (d6 >= 0.0f && d5 <= d6) { arClosestPoint = arTriangle.Points[2]; return; }
  float vb = d5 * d2 - d1 * d6;
  if (vb <= 0.0f && d2 >= 0.0f && d6 <= 0.0f) { float w = d2 / (d2 - d6); arClosestPoint = arTriangle.Points[0] + ac * w; return; }
  float va = d3 * d6 - d5 * d4;
  if (va <= 0.0f && (d4 - d3) >= 0.0f && (d5 - d6) >= 0.0f) { float w = (d4 - d3) / ((d4 - d3) + (d5 - d6)); arClosestPoint = arTriangle.Points[1] + (arTriangle.Points[2] - arTriangle.Points[1]) * w; return; }
  float denom = 1.0f / (va + vb + vc);
  float v = vb * denom;
  float w = vc * denom;
  arClosestPoint = arTriangle.Points[0] + ab * v + ac * w;
}
// Q14: sibling body from the same TU (CombatMathUtilities.cpp); gives MSVC the intra-TU mod/ref summary used when compiling UpdateClosestPoint
// @f4-second-body 0x1408c84e0
void CalculateClosestPoint(const LineSegment &arSegment, const NiPoint3 &arPoint, NiPoint3 &arClosestPoint) {
  float fT = arSegment.Direction.Dot(arPoint - arSegment.Start);
  if (fT <= 0.0f) {
    arClosestPoint = arSegment.Start;
  } else if (fT < arSegment.fLengthSquared) {
    arClosestPoint = arSegment.Start + arSegment.Direction * (fT / arSegment.fLengthSquared);
  } else {
    arClosestPoint = arSegment.Start + arSegment.Direction;
  }
}

// src: PC_PDB_2019 0x1408cc960
bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arClosestPoint) {
  if (arSimplex.size == 4) {
    // Q14: the five tetrahedron edges and the orientation sign, kept for the bytes (the PDB lists no such locals)
    NiPoint3 kEdge01 = arSimplex[1] - arSimplex[0];
    NiPoint3 kEdge02 = arSimplex[2] - arSimplex[0];
    NiPoint3 kEdge03 = arSimplex[3] - arSimplex[0];
    NiPoint3 kEdge12 = arSimplex[2] - arSimplex[1];
    NiPoint3 kEdge13 = arSimplex[3] - arSimplex[1];
    float fSign = kEdge01.Dot(kEdge12.Cross(kEdge13)) >= 0.0f ? 1.0f : (-1.0f);

    Plane planeArray[4] = {
        Plane(arSimplex[0], kEdge02.Cross(kEdge01 * fSign)),
        Plane(arSimplex[1], kEdge01.Cross(kEdge03 * fSign)),
        Plane(arSimplex[2], kEdge03.Cross(kEdge02 * fSign)),
        Plane(arSimplex[3], kEdge12.Cross(kEdge13 * fSign)),
    };
    NiPoint3 closestPoint;
    unsigned int uivertexArray[4][4] = {{0, 2, 1, 3}, {0, 1, 3, 2}, {0, 3, 2, 1}, {1, 2, 3, 0}};

    // Q14: squared distance of the best face found so far, its index, and static const FLT_MAX (matches the reload after MoveItems)
    unsigned int uiBestFace = 0;
    static const float fMax = 3.402823466e+38f;
    float fBestDistance = fMax;
    for (unsigned int i = 0; i < 4; ++i) {
      if (NiPoint3::ZERO.Dot(planeArray[i].Normal) >= planeArray[i].fConstant) {
        CalculateClosestPoint(Triangle(arSimplex[uivertexArray[i][0]], arSimplex[uivertexArray[i][1]], arSimplex[uivertexArray[i][2]]), NiPoint3::ZERO, closestPoint);
        float fDistance = closestPoint.Dot(closestPoint); // Q14: squared distance of this face's closest point
        if (fDistance < fBestDistance) {
          arClosestPoint = closestPoint;
          uiBestFace = i;
          fBestDistance = fDistance;
        }
      }
    }

    arSimplex.RemoveAt(uivertexArray[uiBestFace][3]);
    if (fBestDistance >= fMax)
      return true;
    return false;
  } else if (arSimplex.size == 3) {
    CalculateClosestPoint(Triangle(arSimplex[0], arSimplex[1], arSimplex[2]), NiPoint3::ZERO, arClosestPoint);
    return false;
  } else {
    CalculateClosestPoint(LineSegment(arSimplex[0], arSimplex[1]), NiPoint3::ZERO, arClosestPoint);
    return false;
  }
}
} // namespace CombatMathUtilities
}   // namespace f4m_1408cc960
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
