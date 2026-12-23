// src/f4staging/f4blk_140270000_b_f2_mnipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14027bba0
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14027bba0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiPoint4: four floats, one padded matrix row)
class NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

// src: PC_PDB_2019 (NiMatrix3, 48 bytes: three padded rows)
class NiMatrix3
{
public:
    // Makes the rotation by the angle about the axis.
    void MakeRotation(float afAngle, float afX, float afY, float afZ);

    NiPoint4 m_pEntry[3];
};

namespace BSRandom
{
    float FloatNeg1To1();
    float FloatTwoPi();
}

namespace NVFlex
{
    // A rotation by a random angle about a random axis.
    // src: PC_PDB_2019 0x14027bba0
    NiMatrix3 RandomRotation()
    {
        NiPoint3 kAxis(BSRandom::FloatNeg1To1(), BSRandom::FloatNeg1To1(), BSRandom::FloatNeg1To1());
        kAxis *= 1.0f / kAxis.Length();
        NiMatrix3 kRotation;
        kRotation.MakeRotation(BSRandom::FloatTwoPi(), kAxis.x, kAxis.y, kAxis.z);
        return kRotation;
    }
}
}   // namespace f4m_14027bba0
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
