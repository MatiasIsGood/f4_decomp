// src/f4staging/f4blk_1411f0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1411fabc0
namespace f4m_1411fabc0 {

struct NiPoint3
{
    float x, y, z;

    NiPoint3 operator-(const NiPoint3& other) const
    {
        NiPoint3 difference = {x - other.x, y - other.y, z - other.z};
        return difference;
    }

    float Dot(const NiPoint3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    float SqrLength() const { return Dot(*this); }
};

class BSFastNavmeshTriLocation
{
public:
    unsigned char unk00[0x10];
    NiPoint3 location;
};
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {};
class CombatPathingGoalPolicyRetreat
{
public:
    unsigned char unk00[8];
    NiPoint3 Location;
    float fMinDistance;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);
};

// src: PC_PDB_2019 0x1411fabc0
float CombatPathingGoalPolicyRetreat::GetHeuristic(const CombatNavmeshSearchNode& arNode)
{
    const float minimum = fMinDistance;
    const float minSquared = minimum * minimum;
    const float distanceSquared = (arNode.location - Location).SqrLength();
    float heuristic = 0.0f;
    if (distanceSquared < minSquared)
        heuristic = minimum - sqrtf(distanceSquared);
    return heuristic;
}

}   // namespace f4m_1411fabc0
