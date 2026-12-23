// src/f4staging/f4blk_141dd0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"
#include <math.h>

// @f4 0x141dd9bb0
namespace f4m_141dd9bb0 {
enum hclConstraintSetType
{
};

class hclConstraintSet : public hkReferencedObject
{
 public:
    const char* m_name;     // hkStringPtr
    unsigned int m_type;    // hkEnum<hclConstraintSetType, unsigned int>
};

class hclConstraintStiffnessModelUtil
{
 public:
    enum Type
    {
        TYPE_0 = 0,
        TYPE_1 = 1,
        TYPE_2 = 2
    };

    static float getStiffness(hclConstraintSet const* constraintSet, Type stiffnessModel, int subStepIndex, int numSubSteps, float slowMotionFactor, float worldSteppingFactor);
};

// src: PC_PDB_2019 0x141dd9bb0
float hclConstraintStiffnessModelUtil::getStiffness(hclConstraintSet const* constraintSet, Type stiffnessModel, int subStepIndex, int numSubSteps, float slowMotionFactor, float worldSteppingFactor)
{
    if (stiffnessModel != TYPE_2)
    {
        return 1.0f;
    }

    if (numSubSteps == 1 && slowMotionFactor == 1.0f && worldSteppingFactor == 1.0f)
    {
        return 1.0f;
    }

    const float steps = (float)numSubSteps;
    float stiffness = powf(steps * slowMotionFactor * worldSteppingFactor, -1.725f);

    switch (constraintSet->m_type)
    {
    case 5:
    case 10:
        stiffness = (subStepIndex == numSubSteps - 1) ? 1.0f : 0.0f;
        break;
    case 8:
        stiffness = (float)(subStepIndex + 1) / steps;
        break;
    }
    return stiffness;
}
}   // namespace f4m_141dd9bb0
