// src/f4staging/f4blk_141cf0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"

// @f4 0x141cfe910
namespace f4m_141cfe910 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct PhysicsCloneContext;
struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() const
    {
        DAT_146a8c9c0 = previous;
    }
};
struct PhysicsConstraintState
{
    uint8_t constraintData[0x28];
    float previousLimit;
    uint8_t solverData[0x1c];
    float orientation[4];
    float pivot[3];
    float lowerLimit;
    float upperLimit;
    float limitStrength;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
void FUN_141ba6410(PhysicsConstraintState* source, PhysicsConstraintState* clone,
                   PhysicsCloneContext* context);

void FUN_141cfe910(PhysicsConstraintState* source, PhysicsConstraintState* clone,
                   PhysicsCloneContext* context)
{
    AllocationContext allocationContext;
    allocationContext.Enter(0x74);
    FUN_141ba6410(source, clone, context);

    clone->lowerLimit = source->lowerLimit;
    float upperLimit = source->upperLimit;
    if (!(upperLimit < 1.57f))
    {
        upperLimit = 1.57f;
    }
    clone->upperLimit = upperLimit;
    clone->limitStrength = source->limitStrength;
    clone->pivot[0] = source->pivot[0];
    clone->pivot[1] = source->pivot[1];
    clone->pivot[2] = source->pivot[2];
    clone->orientation[0] = source->orientation[0];
    clone->orientation[1] = source->orientation[1];
    clone->orientation[2] = source->orientation[2];
    clone->orientation[3] = source->orientation[3];
    source->previousLimit = -FLT_MAX;

    allocationContext.Leave();
}
}   // namespace f4m_141cfe910

// @f4 0x141cfeba0
namespace f4m_141cfeba0 {
// src: PC_PDB_2019 0x141cfeba0

class NiObject
{
public:
    virtual bool IsEqual(NiObject* apObject);
};

class NiTimeController : public NiObject
{
public:
    virtual bool IsEqual(NiObject* apObject);

    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
};

struct NiQuaternion
{
    float x;
    float y;
    float z;
    float w;
};

class BSLagBoneController : public NiTimeController
{
public:
    virtual bool IsEqual(NiObject* apObject);

    NiQuaternion LocalRotation;   // 48
    NiPoint3 LocalPosition;       // 58
    float fLinVelocity;           // 64
    float fRotVelocity;           // 68
    float fMaxDistance;           // 6C
};

bool BSLagBoneController::IsEqual(NiObject* apObject)
{
    BSLagBoneController* pObject = (BSLagBoneController*)apObject;

    bool bEqual = NiTimeController::IsEqual(apObject);
    if (bEqual)
        bEqual = fLinVelocity == pObject->fLinVelocity && fRotVelocity == pObject->fRotVelocity &&
                 fMaxDistance == pObject->fMaxDistance;
    return bEqual;
}
}   // namespace f4m_141cfeba0
