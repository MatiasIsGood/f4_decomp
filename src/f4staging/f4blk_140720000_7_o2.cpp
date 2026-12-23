// src/f4staging/f4blk_140720000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1407270d0
namespace f4m_1407270d0 {
class TESObjectCELL {
public:
    enum { kInterior = 1 };

    char unknown00[0x40];
    unsigned char cellFlags;
};

class Actor {
public:
    TESObjectCELL* GetEditorLocationInteriorCell();
};

enum PACK_LOC_TYPE : signed char {
    kInCell = 1,
    kEditorLocation = 13
};

class PackageLocation {
public:
    TESObjectCELL* GetAsInteriorCell(Actor& actor) const;

private:
    char unknown00[0x08];
    PACK_LOC_TYPE locationType;
    char unknown09[0x0F];
    TESObjectCELL* cell;
};

// src: PC_PDB_2019 0x1407270d0
TESObjectCELL* PackageLocation::GetAsInteriorCell(Actor& actor) const {
    TESObjectCELL* result = 0;
    switch (locationType) {
    case kInCell:
        if (cell) {
            result = (cell->cellFlags & TESObjectCELL::kInterior) != 0 ? cell : 0;
        }
        break;
    case kEditorLocation:
        return actor.GetEditorLocationInteriorCell();
    }
    return result;
}
}   // namespace f4m_1407270d0
