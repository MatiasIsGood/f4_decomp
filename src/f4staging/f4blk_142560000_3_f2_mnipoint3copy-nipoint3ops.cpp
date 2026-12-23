// src/f4staging/f4blk_142560000_3_f2_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"

// @f4 0x142563bc0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_142563bc0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSNavmeshMath: navmesh geometry helpers)
class BSNavmeshMath
{
public:
    // The number of points where the ray from the start along the direction meets the sphere, with the entry and exit
    // times.
    static unsigned int RaySphereIntersection(const NiPoint3& arStart, const NiPoint3& arDirection, const NiPoint3& arCenter, float afRadius, float& arfEnter, float& arfExit);
};

// The least squared length of a vector worth testing against the sphere (0.01; read-only data with no name in the
// symbol map).
extern const float DAT_142c8951c;

namespace VelocityObstacle
{
    // src: PC_PDB_2019 (MovingSphere, 0x1C bytes: a sphere (centre and radius) moving at a velocity)
    struct MovingSphere
    {
        NiPoint3 kCenter;    // 0x00
        float fRadius;       // 0x0C
        NiPoint3 kVelocity;  // 0x10
    };

    // src: PC_PDB_2019 (ObstacleMovingSphere: the moving sphere to keep clear of)
    class ObstacleMovingSphere
    {
    public:
        bool CheckVelocity(const NiPoint3& arActorPos, const NiPoint3& arVector, float& arfRetFirstIntersection, float& arfRetLastIntersection) const;

        MovingSphere SphereData;   // 0x00
    };
}

// Whether moving from the actor's position along the vector (relative to the sphere's velocity) stays clear of the
// sphere; otherwise the first and last intersection times are returned (the first clamped to 0..last). For a vector
// too short to test, the times say only whether the actor overlaps the sphere now (in the plane) and false is returned.
// src: PC_PDB_2019 0x142563bc0
bool VelocityObstacle::ObstacleMovingSphere::CheckVelocity(const NiPoint3& arActorPos, const NiPoint3& arVector, float& arfRetFirstIntersection, float& arfRetLastIntersection) const
{
    bool bClear = false;
    if (arVector.x * arVector.x + arVector.y * arVector.y + arVector.z * arVector.z > DAT_142c8951c)
    {
        const NiPoint3 kRelative = arActorPos + arVector - SphereData.kVelocity - arActorPos;
        bClear = BSNavmeshMath::RaySphereIntersection(arActorPos, kRelative, SphereData.kCenter, SphereData.fRadius, arfRetFirstIntersection, arfRetLastIntersection) == 0;
        if (!bClear)
        {
            bClear = arfRetLastIntersection < 0.0f;
            if (!bClear)
            {
                if (arfRetFirstIntersection > arfRetLastIntersection)
                    arfRetFirstIntersection = arfRetLastIntersection;
                else if (arfRetFirstIntersection < 0.0f)
                    arfRetFirstIntersection = 0.0f;
            }
        }
    }
    else
    {
        const float fDeltaX = arActorPos.x - SphereData.kCenter.x;
        const float fDeltaY = arActorPos.y - SphereData.kCenter.y;
        if (fDeltaX * fDeltaX + fDeltaY * fDeltaY > SphereData.fRadius * SphereData.fRadius)
            arfRetFirstIntersection = FLT_MAX;
        else
            arfRetFirstIntersection = 0.0f;
        arfRetLastIntersection = FLT_MAX;
    }
    return bClear;
}
}   // namespace f4m_142563bc0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
