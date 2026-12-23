// src/f4staging/f4blk_1410b0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1410b3290
namespace f4m_1410b3290 {
// src: PC_PDB_2019 0x1410b3290
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    ~BSPathingLocation();

    char data[48];  // src: reasoned (size only)
};

// src: PC_PDB_2019 0x1410b3290
class CombatUtilities {
public:
    static bool CheckNavmeshLocation(BSPathingLocation& arLocation, float afRadius, unsigned char aucTraversalFlags);
    static bool CheckNavmeshLocation(const BSPathingLocation& arLocation, float afRadius, unsigned char aucTraversalFlags);
};

bool CombatUtilities::CheckNavmeshLocation(const BSPathingLocation& arLocation, float afRadius,
                                           unsigned char aucTraversalFlags)
{
    BSPathingLocation location(arLocation);
    return CheckNavmeshLocation(location, afRadius, aucTraversalFlags);
}
}   // namespace f4m_1410b3290
