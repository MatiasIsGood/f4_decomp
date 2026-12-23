// src/f4staging/f4blk_1405c0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405cfe90
namespace f4m_1405cfe90 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    bool operator==(const NiPoint3& other) const
    {
        return x == other.x && y == other.y && z == other.z;
    }
};

extern "C" const NiPoint3 DAT_145c08da0; // NiPoint3::ZERO

namespace BGSCharacterMorph {
struct Transform {
    bool GetIsIdentity() const;

    NiPoint3 translation;
    NiPoint3 rotation;
    NiPoint3 scale;
};

// src: PC_PDB_2019 0x1405cfe90
bool Transform::GetIsIdentity() const
{
    return DAT_145c08da0 == translation && DAT_145c08da0 == rotation && DAT_145c08da0 == scale;
}
}
}   // namespace f4m_1405cfe90
