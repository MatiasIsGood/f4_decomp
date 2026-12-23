// src/f4staging/f4blk_142500000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14250b590
namespace f4m_14250b590 {
struct BSIntrusiveRefCounted
{
    uint32_t refCount;
    BSIntrusiveRefCounted() : refCount(0) {}
};

struct MovementCorrection
{
    MovementCorrection();
    ~MovementCorrection();
    uint8_t correctionData[156];
};

struct IdleMovementData
{
    IdleMovementData();
    ~IdleMovementData();
    uint8_t movementData[208];
};

struct BSFixedString
{
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

struct IdleResultMovementData : IdleMovementData
{
    BSFixedString idleName;
    uint32_t idleFlags;
    IdleResultMovementData() : idleFlags(0) {}
};

class PathIdleData : public BSIntrusiveRefCounted
{
public:
    PathIdleData();

    MovementCorrection Correction;
    IdleResultMovementData IdleData;
    float StrafingZAngle;
    bool UsingGoalAngle;
    bool StrafingIdle;
};

// src: PC_PDB_2019 0x14250b590
PathIdleData::PathIdleData()
    : StrafingZAngle(0.0f), UsingGoalAngle(false), StrafingIdle(false)
{
}
}   // namespace f4m_14250b590
