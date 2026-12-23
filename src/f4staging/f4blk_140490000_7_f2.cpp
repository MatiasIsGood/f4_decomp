// src/f4staging/f4blk_140490000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>

// @f4 0x140497320
namespace f4m_140497320 {
class TESObjectCELL {
public:
    bool GetMaxHeightAtPoint(const NiPoint3& aPoint, float& afOutMaxHeight) const;
};

extern const float DAT_142c8692c;
extern int DAT_1436eb140;

static inline short GetCellCoord(float afCoord) {
    float fwhole = float(int(afCoord));
    return short(int(afCoord - fwhole >= 0 ? fwhole : fwhole - 1.0f) >> 12);
}

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
    bool GetMaxHeightAtPoint(const NiPoint3& aPoint, float& afOutMaxHeight) const;

    char pad[0x2c8];
    unsigned char* pMaxHeightData;
};

// src: PC_PDB_2019 0x140497320
bool TESWorldSpace::GetMaxHeightAtPoint(const NiPoint3& aPoint, float& afOutMaxHeight) const {
    short x = GetCellCoord(aPoint.x);
    short y = GetCellCoord(aPoint.y);
    TESObjectCELL* pcell = GetCellFromKey((unsigned(x) << 16) | static_cast<unsigned short>(y));
    if (pcell && pcell->GetMaxHeightAtPoint(aPoint, afOutMaxHeight))
        return true;
    const short* pheader = reinterpret_cast<const short*>(pMaxHeightData);
    const unsigned int* pdata = pMaxHeightData ? reinterpret_cast<const unsigned int*>(pMaxHeightData + 8) : 0;
    if (!pheader || !pdata)
        return false;
    if (x >= pheader[0] && x <= pheader[2] && y >= pheader[1] && y <= pheader[3]) {
        unsigned int uilowresdata = pdata[(x - pheader[0]) * (pheader[3] - pheader[1] + 1) + y - pheader[1]];
        float fscale = 1.0f / DAT_142c8692c;
        int iy = int(fmodf(fabsf(aPoint.y), 4096.0f) * fscale);
        int ix = int(fmodf(fabsf(aPoint.x), 4096.0f) * fscale);
        afOutMaxHeight = float((reinterpret_cast<const char*>(&uilowresdata)[iy * 2 + ix] << 8) + DAT_1436eb140);
    }
    return true;
}
}   // namespace f4m_140497320

// @f4 0x140497b20
namespace f4m_140497b20 {
class TESObjectREFR;
class TESObjectCELL {
public:
    bool EnumReferencesCloseToPoint(const NiPoint3& arPoint1, float afRadius1, const NiPoint3& arPoint2, float afRadius2,
                                    bool (*apfnEnumFunc)(TESObjectREFR*, __int64), __int64 aiEnumData);
    float GetDistanceFromPoint(const NiPoint3& arPoint);
};

inline int GetCellCoordinate(float afCoordinate)
{
    float fFloor = (float)(int)afCoordinate;
    return (int)(afCoordinate - fFloor >= 0.0f ? fFloor : fFloor - 1.0f) >> 12;

}

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
    void EnumReferencesCloseToPoint(const NiPoint3& aPoint1, float afRadius1, const NiPoint3& aPoint2, float afRadius2,
                                    bool (*apfnEnumFunc)(TESObjectREFR*, __int64), __int64 aiEnumData);

    static unsigned int GetCellKey(int aiX, int aiY) { return ((int)(short)aiX << 16) | (unsigned short)aiY; }

    unsigned char Data[0x70];
    TESObjectCELL* pPersistentCell;
};

// src: PC_PDB_2019 0x140497b20
void TESWorldSpace::EnumReferencesCloseToPoint(const NiPoint3& aPoint1, float afRadius1, const NiPoint3& aPoint2, float afRadius2,
                                               bool (*apfnEnumFunc)(TESObjectREFR*, __int64), __int64 aiEnumData)
{
    if (!apfnEnumFunc)
        return;

    int iSize = 0;
    int iX = GetCellCoordinate(aPoint1.x);
    int iY = GetCellCoordinate(aPoint1.y);
    TESObjectCELL* pCell = GetCellFromKey(GetCellKey(iX, iY));
    if (pCell && !pCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
        return;

    int iFound;
    do {
        iSize += 2;
        --iX;
        --iY;
        iFound = 0;
        for (int i = 0; i < iSize; ++i, ++iX) {
            pCell = GetCellFromKey(GetCellKey(iX, iY));
            if (pCell
                && (afRadius1 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint1) < afRadius1)
                && (afRadius2 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint2) < afRadius2)) {
                ++iFound;
                if (!pCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
                    return;
            }
        }
        for (int i = 0; i < iSize; ++i, ++iY) {
            pCell = GetCellFromKey(GetCellKey(iX, iY));
            if (pCell
                && (afRadius1 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint1) < afRadius1)
                && (afRadius2 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint2) < afRadius2)) {
                ++iFound;
                if (!pCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
                    return;
            }
        }
        for (int i = 0; i < iSize; ++i, --iX) {
            pCell = GetCellFromKey(GetCellKey(iX, iY));
            if (pCell
                && (afRadius1 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint1) < afRadius1)
                && (afRadius2 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint2) < afRadius2)) {
                ++iFound;
                if (!pCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
                    return;
            }
        }
        for (int i = 0; i < iSize; ++i, --iY) {
            pCell = GetCellFromKey(GetCellKey(iX, iY));
            if (pCell
                && (afRadius1 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint1) < afRadius1)
                && (afRadius2 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint2) < afRadius2)) {
                ++iFound;
                if (!pCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
                    return;
            }
        }
    } while (iFound);

    if (pPersistentCell)
        pPersistentCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData);
}
}   // namespace f4m_140497b20
