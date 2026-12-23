// src/f4staging/f4blk_140090000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x140099ec0
namespace f4m_140099ec0 {
// src: PC_PDB_2019 0x140099ec0
// ExtraDataList::SetWaterCurrentLinearVelocity: stores a water current's linear velocity in the reference's current
// action array, creating the array only for a non-zero velocity, and adding a new action if there is none yet.

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    bool operator==(const NiPoint3& arPt) const { return x == arPt.x && y == arPt.y && z == arPt.z; }

    float x;    // 00
    float y;    // 04
    float z;    // 08
};

// NiPoint3::ZERO (not in the shared symbol map yet)
extern const NiPoint3 DAT_145c08da0;

namespace BSCurrent {

    // src: PC_PDB_2019 (BSCurrent::Velocities)
    class Velocities
    {
    protected:
        static void SetVel(const __m128& arIn, __m128& arOut);

        __m128 vLinear;     // 00
    };

    // src: PC_PDB_2019 (BSCurrent::Action)
    class Action : public Velocities
    {
    public:
        enum TYPE
        {
            LINEAR = 0
        };

        void SetLinearVelocity(const __m128& arVel) { SetVel(arVel, vLinear); }
    };

    // src: PC_PDB_2019 (BSCurrent::ActionArray)
    class ActionArray
    {
    public:
        Action* GetFirstActionOfType(Action::TYPE aeType, Action* apAfter) const;
        Action* Add(const __m128& arLinear, const __m128& arAngular);
    };
}

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSCurrent::ActionArray* GetWaterCurrentActionArray(bool abCreate, unsigned int auiFlags);
    void SetWaterCurrentLinearVelocity(const NiPoint3& arVelocity);
};

void ExtraDataList::SetWaterCurrentLinearVelocity(const NiPoint3& arVelocity)
{
    BSCurrent::ActionArray* pArray = GetWaterCurrentActionArray(!(DAT_145c08da0 == arVelocity), 0x400);
    if (pArray)
    {
        BSCurrent::Action* pAction = pArray->GetFirstActionOfType(BSCurrent::Action::LINEAR, 0);
        __m128 vel;
        vel.m128_f32[0] = arVelocity.x;
        vel.m128_f32[1] = arVelocity.y;
        vel.m128_f32[2] = arVelocity.z;
        vel.m128_f32[3] = 0.0f;
        if (!pAction)
        {
            __m128 zero = _mm_setzero_ps();
            pArray->Add(vel, zero);
        }
        else
        {
            pAction->SetLinearVelocity(vel);
        }
    }
}
}   // namespace f4m_140099ec0
