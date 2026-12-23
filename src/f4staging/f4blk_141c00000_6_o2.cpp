// src/f4staging/f4blk_141c00000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c060f0
namespace f4m_141c060f0 {
// src: PC_PDB_2019 0x141c060f0 (function name)
// src: PDB 1.10.155 (class, method and parameter names, layouts)

// src: PDB 1.10.155 (members, constructors, the difference, operator-=, the dot product)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3 operator-(const NiPoint3& pt) const
    {
        NiPoint3 difference(*this);
        difference -= pt;
        return difference;
    }

    NiPoint3& operator-=(const NiPoint3& pt)
    {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
        return *this;
    }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (ComputeBarycenter and its parameters)
class NiOBBLeaf
{
public:
    static void ComputeBarycenter(const NiPoint3& v0, const NiPoint3& v1, const NiPoint3& v2, const NiPoint3& p,
                                  float* pCenter);
};

// The barycentric coordinates of p, a point in the plane of the triangle v0 v1 v2: the least-squares solution over the
// two edges from v2, with the third weight completing the sum to one.
void NiOBBLeaf::ComputeBarycenter(const NiPoint3& v0, const NiPoint3& v1, const NiPoint3& v2, const NiPoint3& p,
                                  float* pCenter)
{
    NiPoint3 firstEdge = v0 - v2;
    NiPoint3 secondEdge = v1 - v2;
    NiPoint3 toPoint = p - v2;

    float firstSquared = firstEdge * firstEdge;
    float edgeProduct = firstEdge * secondEdge;
    float secondSquared = secondEdge * secondEdge;
    float alongFirst = toPoint * firstEdge;
    float alongSecond = toPoint * secondEdge;
    float inverseDeterminant = 1.0f / (firstSquared * secondSquared - edgeProduct * edgeProduct);

    pCenter[0] = inverseDeterminant * (secondSquared * alongFirst - edgeProduct * alongSecond);
    pCenter[1] = inverseDeterminant * (firstSquared * alongSecond - edgeProduct * alongFirst);
    pCenter[2] = 1.0f - pCenter[0] - pCenter[1];
}
}   // namespace f4m_141c060f0
