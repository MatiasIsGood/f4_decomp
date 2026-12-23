// src/f4staging/f4blk_142560000_4_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1425642a0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1425642a0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

namespace VelocityObstacle
{
    // src: PC_PDB_2019 (VelocityObstacle::MovingSphere, 28 bytes: a sphere and its Velocity)
    struct MovingSphere
    {
        MovingSphere(NiPoint3 aPosition, float afRadius, NiPoint3 aVelocity) : Position(aPosition), fRadius(afRadius), Velocity(aVelocity) {}

        NiPoint3 Position;   // 0x00
        float fRadius;       // 0x0c
        NiPoint3 Velocity;   // 0x10
    };

    // src: PC_PDB_2019 (VelocityObstacle::ObstacleMovingSphere, 28 bytes: its SphereData)
    class ObstacleMovingSphere
    {
    public:
        ObstacleMovingSphere(NiPoint3 aPosition, float afRadius, NiPoint3 aVelocity) : SphereData(aPosition, afRadius, aVelocity) {}

        MovingSphere SphereData;   // 0x00
    };

    namespace Utilities
    {
        bool BuildVOForMovingSphere(const MovingSphere& arMyData, const MovingSphere& arTargetData, ObstacleMovingSphere& arOutObstacle);

        // The velocity obstacle of a moving sphere for an agent: the obstacle grown by the agent's radius.
        // src: PC_PDB_2019 0x1425642a0
        bool BuildVOForMovingSphere(const MovingSphere& arMyData, const MovingSphere& arTargetData, ObstacleMovingSphere& arOutObstacle)
        {
            ObstacleMovingSphere kVO(arTargetData.Position, arTargetData.fRadius, arTargetData.Velocity);
            kVO.SphereData.fRadius += arMyData.fRadius;
            arOutObstacle = kVO;
            return true;
        }
    }
}
}   // namespace f4m_1425642a0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
