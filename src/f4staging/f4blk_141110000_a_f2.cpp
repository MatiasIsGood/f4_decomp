// src/f4staging/f4blk_141110000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x14111a9d0
namespace f4m_14111a9d0 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& point) const
    {
        return NiPoint3(x - point.x, y - point.y, z - point.z);
    }

    float GetZAngleFromVector() const;
    float GetZAngle() const
    {
        return (x == 0.0f && y == 0.0f) ? 0.0f : GetZAngleFromVector();
    }
    float UnitizeGetLength();
};

class CombatFlankingSearchData {
public:
    void Setup(const NiPoint3& position, const NiPoint3& targetPosition);

private:
    unsigned char referenceObjectPrefix[0x10];
    NiPoint3 position;
    NiPoint3 targetPosition;
    NiPoint3 direction;
    NiPoint3 goal;
    float heading;
    float goalAngle;
    float bestScore;
    float distance;
    float maxDistance;
    float minDistance;
};

extern SettingT<GameSettingCollection> fCombatFlankingGoalAngleNear;
extern SettingT<GameSettingCollection> fCombatFlankingNearDistance;
extern SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMinDistance;
extern SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMaxDistance;
extern SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMin;
extern SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMax;
float MapRangeClamped(float value, float fromLow, float fromHigh, float toLow, float toHigh);

// src: PC_PDB_2019 0x14111a9d0
void CombatFlankingSearchData::Setup(const NiPoint3& position, const NiPoint3& targetPosition)
{
    this->position = position;
    this->targetPosition = targetPosition;
    direction = this->position - this->targetPosition;
    heading = direction.GetZAngle();
    distance = direction.UnitizeGetLength();
    goalAngle = fCombatFlankingGoalAngleNear.uValue.f;
    bestScore = 0.0f;
    if (distance > fCombatFlankingNearDistance.uValue.f + minDistance) {
        maxDistance = maxDistance >= distance ? distance : maxDistance;
        goalAngle = MapRangeClamped(distance, fCombatFlankingGoalAngleFarMinDistance.uValue.f,
            fCombatFlankingGoalAngleFarMaxDistance.uValue.f, fCombatFlankingGoalAngleFarMin.uValue.f,
            fCombatFlankingGoalAngleFarMax.uValue.f);
    }
}
}   // namespace f4m_14111a9d0
