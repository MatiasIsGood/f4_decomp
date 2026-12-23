// src/f4staging/f4blk_140d50000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x140d56cd0
namespace f4m_140d56cd0 {
extern unsigned int DAT_143790558;
extern int DAT_143790568;
extern float DAT_145ac6488;
extern float DAT_1436e9b28;

class SeenData {
public:
    virtual ~SeenData();
    unsigned int pSeenBits[8];

    bool IsSeenBitTrue(unsigned int aiPos) {
        unsigned int uiWord = aiPos >> 5;
        unsigned int uiBit = aiPos - (uiWord << 5);
        return (pSeenBits[uiWord] & (1u << uiBit)) != 0;
    }

    bool SetSeenBit(unsigned int aiPos, bool abVal) {
        unsigned int uiWord = aiPos >> 5;
        unsigned int uiBit = aiPos - (uiWord << 5);
        if (abVal)
            pSeenBits[uiWord] |= (1u << uiBit);
        else
            pSeenBits[uiWord] &= ~(1u << uiBit);
        return true;
    }

    static NiPoint3 GetCellPoint(unsigned int auiIndex) {
        NiPoint3 kPoint;
        if (auiIndex < DAT_143790558) {
            kPoint.x = (auiIndex & 0xf) * DAT_145ac6488;
            kPoint.y = (auiIndex >> 4) * DAT_145ac6488;
            kPoint.z = 0.0f;
        } else {
            kPoint.x = 3.402823466e+38f;
            kPoint.y = 3.402823466e+38f;
            kPoint.z = 3.402823466e+38f;
        }
        return kPoint;
    }

    bool UpdateSeenData(const NiPoint3& aCoord, const NiPoint3& aSeenStart);
};

// src: PC_PDB_2019 0x140d56cd0
bool SeenData::UpdateSeenData(const NiPoint3& aCoord, const NiPoint3& aSeenStart) {
    int iSeenCount = 0;
    for (unsigned int i = 0; i < DAT_143790558; ++i) {
        if (IsSeenBitTrue(i)) {
            ++iSeenCount;
        } else {
            NiPoint3 kPoint = GetCellPoint(i);
            float fX = kPoint.x + aSeenStart.x - aCoord.x;
            float fY = kPoint.y + aSeenStart.y - aCoord.y;
            float fZ = kPoint.z + aSeenStart.z - aCoord.z;
            if (sqrtf(fY * fY + fX * fX + fZ * fZ) < DAT_1436e9b28) {
                SetSeenBit(i, true);
                ++iSeenCount;
            }
        }
    }
    return iSeenCount >= DAT_143790568;
}
}   // namespace f4m_140d56cd0

// @f4 0x140d56e80
namespace f4m_140d56e80 {
// The side of one seen-data sample in game units. Its real name is not in the published symbols, so it keeps its
// placeholder.
extern float DAT_145ac6488;

// The largest whole number not above afValue.
inline int Floor(float afValue)
{
    float fWhole = static_cast<float>(static_cast<int>(afValue));
    if (afValue - fWhole >= 0.0f)
        return static_cast<int>(fWhole);
    return static_cast<int>(fWhole - 1.0f);
}

// src: PC_PDB_2019 (SeenData; only the static helper is declared here)
class SeenData
{
public:
    static void ShiftCoordToSeenPos(NiPoint3& aCoord);
};

// Snaps a coordinate to the corner of its seen-data sample inside its 4096-unit cell and clears its height.
// src: PC_PDB_2019 0x140d56e80
void SeenData::ShiftCoordToSeenPos(NiPoint3& aCoord)
{
    int iCellX = Floor(aCoord.x);
    int iCellY = Floor(aCoord.y);
    iCellY &= ~0xfff;
    iCellX &= ~0xfff;
    int iLocalY = static_cast<int>(aCoord.y - static_cast<float>(iCellY));
    int iLocalX = static_cast<int>(aCoord.x - static_cast<float>(iCellX));
    int iSampleY = static_cast<int>(static_cast<float>(iLocalY) / DAT_145ac6488);
    int iSampleX = static_cast<int>(static_cast<float>(iLocalX) / DAT_145ac6488);
    aCoord.x = static_cast<float>(iSampleX) * DAT_145ac6488 + static_cast<float>(iCellX);
    aCoord.y = static_cast<float>(iSampleY) * DAT_145ac6488 + static_cast<float>(iCellY);
    aCoord.z = 0.0f;
}
}   // namespace f4m_140d56e80
