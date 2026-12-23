// src/f4staging/f4blk_1410b0000_8_o2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1410b8840
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1410b8840 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class CombatUtilities
{
public:
    static bool CheckLocationSide(NiPoint3 const& arStartLocation, NiPoint3 const& arVector, NiPoint3 const& arLocation);
};

extern NiPoint3 DAT_1438487c0;

// src: PC_PDB_2019 0x1410b8840
bool CombatUtilities::CheckLocationSide(NiPoint3 const& arStartLocation, NiPoint3 const& arVector, NiPoint3 const& arLocation)
{
    NiPoint3 diff = arLocation - arStartLocation;
    NiPoint3 side = NiPoint3(
        arVector.y * DAT_1438487c0.z - arVector.z * DAT_1438487c0.y,
        arVector.z * DAT_1438487c0.x - arVector.x * DAT_1438487c0.z,
        arVector.x * DAT_1438487c0.y - arVector.y * DAT_1438487c0.x
    );
    return (diff.x * side.x + diff.y * side.y + diff.z * side.z) > 0.0f;
}
}   // namespace f4m_1410b8840
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
