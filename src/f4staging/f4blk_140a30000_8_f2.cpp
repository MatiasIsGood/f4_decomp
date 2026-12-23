// src/f4staging/f4blk_140a30000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x140a38a20
namespace f4m_140a38a20 {
class BSFixedStringCS {
public:
    BSFixedStringCS(const char*) throw();

private:
    void* entry;
};

class PowerArmorGeometry {
public:
    bool GetPowerArmorShouldBeVisible() const;
};

namespace nsHUDMarkerData {
const BSFixedStringCS& QCSTargeted();
const BSFixedStringCS& QCSDiscovered();
const BSFixedStringCS& QCSUndiscovered();
const BSFixedStringCS& QCSAbovePlayer();
const BSFixedStringCS& QCSBelowPlayer();
const BSFixedStringCS& QCSLevelWithPlayer();
}

extern unsigned DAT_1458d0688;
extern BSFixedStringCS DAT_1458d0680;
extern const char DAT_142c4bb83[];
extern const float DAT_142c4b7a8;
extern PowerArmorGeometry* DAT_145a601b0;
extern void FUN_142b543f0();
extern "C" int atexit(void (*)());

class HUDMarkerData {
public:
    const BSFixedStringCS& GetMinorFrame() const;

private:
    uint32_t hMarkerTarget;
    float tMarkerLocation[3];
    float MovieCoords[2];
    float fHeading;
    float fDistanceToPlayerSqr;
    float fMarkerDisplayDistance;
    int eMarkerIconType;
    int eRelativeMarkerHeight;
    int eMapMarkerSubCategories;
};

// src: PC_PDB_2019 0x140a38a20
const BSFixedStringCS& HUDMarkerData::GetMinorFrame() const
{
    using namespace nsHUDMarkerData;
    const int icon = eMarkerIconType;
    switch (icon) {
    default:
    empty:
        if ((DAT_1458d0688 & 1) == 0) {
            DAT_1458d0688 |= 1;
            new (&DAT_1458d0680) BSFixedStringCS(DAT_142c4bb83);
            atexit(FUN_142b543f0);
        }
        return DAT_1458d0680;
    case 5:
        switch (eMapMarkerSubCategories) {
        case 1: return QCSUndiscovered();
        case 2: return QCSDiscovered();
        case 3: return QCSTargeted();
        default: goto empty;
        }
    case 1: case 2: case 3: case 4:
    case 6: case 7: case 8: case 9: case 10:
        if (static_cast<unsigned>(icon - 1) <= 1 && DAT_142c4b7a8 <= fMarkerDisplayDistance)
            return QCSLevelWithPlayer();
        if (DAT_145a601b0->GetPowerArmorShouldBeVisible())
            return QCSLevelWithPlayer();
        switch (eRelativeMarkerHeight) {
        case 1: return QCSBelowPlayer();
        case 2: return QCSLevelWithPlayer();
        case 3: return QCSAbovePlayer();
        default: goto empty;
        }
    }
}
}   // namespace f4m_140a38a20
