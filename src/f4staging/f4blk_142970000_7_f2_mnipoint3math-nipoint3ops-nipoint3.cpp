// src/f4staging/f4blk_142970000_7_f2_mnipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x142977950
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142977950 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// A sphere: its centre and its radius (the radius also readable as an int).
class NiBound {
public:
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// A plane: its normal and the distance of the origin along that normal.
class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiAccumulator;
class NiCamera;

// A pointer to an object (layout only: the data member this function reads).
template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class BSCullingProcess {
public:
    uint8_t unk000[0x1A0];   // layout not known yet; the first field of the derived class is at 0x1A0
};

class BSParabolicCullingProcess : public BSCullingProcess {
public:
    float fCameraRadius;
    NiPointer<NiAccumulator> spBackAccumulator;
    NiPlane kCameraPlane;
    NiBound kCameraBound;
    uint32_t uiAppendState;
    NiPointer<NiCamera> spOwnedCamera;

protected:
    unsigned int TestParabolicCulling(NiBound const& arBound);
};

// Culls a bound against the camera's sphere, split in two by the camera plane. The result tells which accumulators
// append it: bit 0 the main accumulator, bit 1 the back accumulator. A bound outside the sphere, or behind the plane
// when there is no back accumulator, is not appended at all.
// src: PC_PDB_2019 0x142977950
unsigned int BSParabolicCullingProcess::TestParabolicCulling(NiBound const& arBound)
{
    unsigned int uiResult = 0;

    // distance between the surfaces of the bound and of the camera sphere
    NiPoint3 kDiff = arBound.m_kCenter - kCameraBound.m_kCenter;
    float fBoundDist = kDiff.Length() - arBound.m_fRadius - kCameraBound.m_fRadius;
    // signed distance of the bound's centre from the camera plane
    float fPlaneDist = arBound.m_kCenter.x * kCameraPlane.m_kNormal.x + arBound.m_kCenter.y * kCameraPlane.m_kNormal.y + arBound.m_kCenter.z * kCameraPlane.m_kNormal.z - kCameraPlane.m_fConstant;
    if (fBoundDist < 0.0f) {
        if (fPlaneDist - arBound.m_fRadius < 0.0f) {
            // the bound reaches across the plane: both accumulators, or the only one there is
            uiResult = spBackAccumulator.m_pObject ? 3 : 1;
        } else {
            // the bound lies entirely on one side of the plane: 1 in front of it, 0 on it, 2 behind it
            int iSide = (fPlaneDist < 0.0f) ? 2 : ((fPlaneDist > 0.0f) ? 1 : 0);
            // the main accumulator takes what is in front of the plane, the back accumulator what is not
            uiResult = iSide == 1 ? 1 : 2;
            if (!spBackAccumulator.m_pObject && uiResult == 2)
                uiResult = 0;
        }
    }
    return uiResult;
}
}   // namespace f4m_142977950
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
