// src/f4staging/f4blk_1424f0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <float.h>

// @f4 0x1424f9d90
namespace f4m_1424f9d90 {
extern float DAT_1465947c4;
extern uint8_t DAT_1465947bc;
extern uint32_t DAT_1438a55d0;

class BSNavmeshCoverEdgeBase {
public:
    uint16_t usVertexArray[4];
    uint32_t uiData;
};

class BSNavmeshCoverEdge : public BSNavmeshCoverEdgeBase {
public:
    static unsigned char GetCoverHeight(float afHeight, bool abRoundUp, bool abRoundDown);
};

// src: PC_PDB_2019 0x1424f9d90
unsigned char BSNavmeshCoverEdge::GetCoverHeight(float afHeight, bool abRoundUp, bool abRoundDown)
{
    unsigned char ucResult = 0xff;
    if (afHeight >= 0.0f && afHeight < FLT_MAX)
    {
        float fHeight = DAT_1465947c4 * afHeight;
        float fFloor = floorf(fHeight);
        long long llHeight;
        if (abRoundUp)
        {
            if (fHeight - fFloor >= 0.25f)
                llHeight = (long long)ceilf(fHeight); // Q14: 64-bit truncation, the game converts with a 64-bit cvttss2si
            else
                llHeight = (long long)fFloor;
        }
        else if (abRoundDown)
        {
            if (fHeight - fFloor >= 0.75f)
                llHeight = (long long)ceilf(fHeight);
            else
                llHeight = (long long)fFloor;
        }
        else
        {
            llHeight = (long long)fFloor;
        }

        unsigned char ucLimit = DAT_1465947bc;
        unsigned int uiHeight = (unsigned int)llHeight << DAT_1438a55d0;
        ucResult = uiHeight < ucLimit ? (unsigned char)uiHeight : ucLimit;
    }
    return ucResult;
}
}   // namespace f4m_1424f9d90
