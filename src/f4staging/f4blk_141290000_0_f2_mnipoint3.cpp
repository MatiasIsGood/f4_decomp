// src/f4staging/f4blk_141290000_0_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1412908f0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1412908f0 {
#define NIPOINT3_SPECIAL_MEMBERS

static inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}

class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3& worldPt, float& screenX, float& screenY, float extentTest) const;
};

extern const float DAT_143807c18;

struct Inventory3DManager {
    char pad[0x30];
    float fOffset30;      // 0x30
};

struct XOffsetEval {
    const NiPoint3& position;
    Inventory3DManager* owner;
    NiCamera* const& camera;
    int operator()(float aDelta) const
    {
        NiPoint3 worldPt = NiPoint3(aDelta - owner->fOffset30, 0.0f, 0.0f) + position;
        float screenX = 0.0f;
        float screenY = 0.0f;
        const float extentTest = 0.00001f;
        camera->WorldPtToScreenPtNoClip(worldPt, screenX, screenY, extentTest);
        if (!(screenX >= DAT_143807c18))
            return -1;
        return screenX > DAT_143807c18;
    }
};

// src: PC_PDB_2019 0x1412908f0
float FUN_1412908f0(float aMin, float aMax, float aGranularity, const XOffsetEval& arEval)
{
    while (aMax - aMin > aGranularity) {
        const float fMid = (aMin + aMax) * 0.5f;
        const int iResult = arEval(fMid);
        if (iResult < 0)
            aMin = fMid;
        else if (iResult > 0)
            aMax = fMid;
        else
            aMin = aMax = fMid;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace f4m_1412908f0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
