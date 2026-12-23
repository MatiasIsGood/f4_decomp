// src/f4staging/f4blk_1409b0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1409bf0e0
namespace f4m_1409bf0e0 {
struct NiPoint2 {
    float x;
    float y;
};

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3 operator+(const NiPoint3& arPoint) const { return NiPoint3(x + arPoint.x, y + arPoint.y, z + arPoint.z); }
    NiPoint3& operator=(const NiPoint3& arPoint) {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

// Multiplies a row vector by the matrix.
inline NiPoint3 operator*(const NiPoint3& arPoint, const NiMatrix3& arMatrix) {
    return NiPoint3(arPoint.x * arMatrix.m_pEntry[0][0] + arPoint.y * arMatrix.m_pEntry[1][0] +
                        arPoint.z * arMatrix.m_pEntry[2][0],
                    arPoint.x * arMatrix.m_pEntry[0][1] + arPoint.y * arMatrix.m_pEntry[1][1] +
                        arPoint.z * arMatrix.m_pEntry[2][1],
                    arPoint.x * arMatrix.m_pEntry[0][2] + arPoint.y * arMatrix.m_pEntry[1][2] +
                        arPoint.z * arMatrix.m_pEntry[2][2]);
}

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// The per-face UV data of a head part.
class EyeUVData {
public:
    uint8_t pad00[0xC];
    NiPoint2 kUVA[1];
};

class EyeGeometry {
public:
    uint8_t pad00[0x58];
    EyeUVData* pUVData;
};

class NiAVObject {
public:
    uint8_t pad00[0x70];
    NiTransform m_kWorld;
    uint8_t padB0[0x88];
    EyeGeometry* pGeometry;
};

// The eye controller of one tracked actor.
class EyeTrackingTarget {
public:
    uint8_t pad000[0x2A8];
    int32_t iLockCount;
    float fLockTime;
};

namespace BSRandom {
uint32_t UnsignedInt();
}

void ComputeEyeSaccadeCoord(const NiPoint2& arTarget, NiPoint2& arSaccade);

// The saccade targets in eye space and in world space.
extern NiPoint2 DAT_145a5d840[];
extern NiPoint3 DAT_145a5d930[];
// The eye and head nodes of the tracked actors.
extern NiAVObject* DAT_145a5d750[];
extern NiAVObject* DAT_145a5d660[];
extern EyeTrackingTarget* DAT_145a5daa0[];
// The current UV set.
extern uint32_t DAT_146721cc4;
// Random state durations.
extern float DAT_145a5d2a0[32];
extern float DAT_145a5d220[32];
// NiPoint3::ZERO
extern const NiPoint3 DAT_145c08da0;
// Eye-tracking tuning constants.
extern const float DAT_143733320;
extern const float DAT_1437332f0;
extern const float DAT_143733308;
extern const float DAT_1437330c8;

// src: PC_PDB_2019 0x1409bf0e0
// Steps the eye-saccade state machine of every tracked actor.
void FUN_1409bf0e0(float afTime, const bool* apHitTargetA, const NiPoint2* apCurrentTargetsA, uint16_t* apCurrentStateA,
                   float* apTransitionTimesA, NiPoint2* apSaccadeTargetsA, NiPoint3* apWorldSaccadeTargetsA,
                   uint32_t auiNumToUpdate) {
    uint8_t transitionsFromReachedSaccade[4] = {0x80, 0x20, 0x80, 0x80};
    uint16_t pnewStatesA[30];
    memcpy_s(pnewStatesA, sizeof(pnewStatesA), apCurrentStateA, sizeof(pnewStatesA));
    for (uint32_t i = 0; i < auiNumToUpdate; ++i) {
        if (apCurrentStateA[i] & 0x400) {
            continue;
        }
        switch (apCurrentStateA[i] & 0xF0) {
        case 0x10: {
            DAT_145a5d930[i] = DAT_145c08da0;
            EyeTrackingTarget* pTarget = DAT_145a5daa0[i];
            if (pTarget->iLockCount == 0 && pTarget->fLockTime <= DAT_1437332f0) {
                NiPoint2 uvPos = DAT_145a5d660[i]->pGeometry->pUVData->kUVA[DAT_146721cc4];
                if (fabsf(apCurrentTargetsA[i].x - uvPos.x) >= DAT_143733308 ||
                    fabsf(DAT_1437330c8 + apCurrentTargetsA[i].y - uvPos.y) >= DAT_143733308) {
                    pTarget->fLockTime = 0.0f;
                }
            }
            if (apHitTargetA[i]) {
                if (!(apTransitionTimesA[i] >= 0.0f)) {
                    pnewStatesA[i] = (apCurrentStateA[i] & 0xFF00) | 0x20;
                    apTransitionTimesA[i] = DAT_145a5d220[BSRandom::UnsignedInt() & 0x1F];
                } else {
                    apTransitionTimesA[i] -= afTime;
                }
            }
            break;
        }
        case 0x20:
            if (!(apTransitionTimesA[i] >= afTime)) {
                uint16_t usSub = apCurrentStateA[i] & 0xF;
                if (usSub <= 1) {
                    usSub = 2;
                }
                pnewStatesA[i] = (apCurrentStateA[i] & 0xFF00) | usSub | 0x40;
                ComputeEyeSaccadeCoord(apCurrentTargetsA[i], apSaccadeTargetsA[i]);
                NiPoint3 kLocal(DAT_143733320 * DAT_145a5d840[i].x, DAT_143733320, DAT_143733320 * DAT_145a5d840[i].y);
                apWorldSaccadeTargetsA[i] =
                    kLocal * DAT_145a5d750[i]->m_kWorld.m_Rotate + DAT_145a5d660[i]->m_kWorld.m_Translate;
            } else {
                apTransitionTimesA[i] -= afTime;
            }
            break;
        case 0x40:
            if (apHitTargetA[i]) {
                apTransitionTimesA[i] = DAT_145a5d2a0[BSRandom::UnsignedInt() & 0x1F];
                uint8_t ucSub = apCurrentStateA[i] & 0xF;
                if (ucSub <= 4) {
                    uint32_t uiTransition = BSRandom::UnsignedInt() & (ucSub - 1);
                    pnewStatesA[i] =
                        transitionsFromReachedSaccade[uiTransition] | (ucSub << 1) | (apCurrentStateA[i] & 0xFF00);
                } else {
                    pnewStatesA[i] = (apCurrentStateA[i] & 0xFF00) | 0x80;
                }
            }
            break;
        case 0x80:
            if (!(apTransitionTimesA[i] >= afTime)) {
                pnewStatesA[i] = (apCurrentStateA[i] & 0xFF00) | 0x10;
                apTransitionTimesA[i] = -1.0f;
            } else {
                apTransitionTimesA[i] -= afTime;
            }
            break;
        }
    }
    memcpy_s(apCurrentStateA, 30, pnewStatesA, 30);
}
}   // namespace f4m_1409bf0e0
